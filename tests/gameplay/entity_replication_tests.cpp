#include "catch2/catch_test_macros.hpp"
#include "baertgame/gameplay/core/entity.hpp"
#include "baertgame/gameplay/core/world.hpp"
#include "baertgame/gameplay/components/transform.hpp"
#include "baertgame/gameplay/network/replicated_component.hpp"
#include "baertgame/network/serialization/serialize.hpp"

using namespace baert;

namespace
{
struct ComponentBase : Component
{
    virtual ~ComponentBase() = default;
};

struct ConcreteComponent : ComponentBase
{
};

struct LifecycleComponent : Component
{
    int beginCount = 0;
    int tickCount = 0;
    int endCount = 0;

    void BeginPlay() override { ++beginCount; }
    void Tick(float) override { ++tickCount; }
    void EndPlay() override { ++endCount; }
};

struct LateLifecycleComponent : Component
{
    int beginCount = 0;
    int endCount = 0;

    void BeginPlay() override { ++beginCount; }
    void EndPlay() override { ++endCount; }
};

struct TestReplicatedComponent : IReplicatedComponent
{
    static constexpr uint32 kNetTypeId = 0x12345678;
    static inline int beginCount = 0;
    static inline int endCount = 0;

    uint32 value = 0;
    uint32 valueAtBegin = 0;
    bool hadOwnerAtBegin = false;

    uint32 NetTypeId() const override { return kNetTypeId; }
    void WriteState(Writer &writer) const override { Serialize(writer, value); }
    void ReadState(Reader &reader) override { Serialize(reader, value); }
    void BeginPlay() override
    {
        ++beginCount;
        valueAtBegin = value;
        hadOwnerAtBegin = owner != nullptr;
    }
    void EndPlay() override { ++endCount; }
};

using ComponentRecord = std::pair<uint32, std::vector<uint8>>;

std::vector<uint8> SerializeValue(uint32 value)
{
    auto writer = Writer();
    Serialize(writer, value);
    return writer.buf;
}

std::vector<uint8> MakeSnapshot(uint32 entityId, const std::vector<ComponentRecord> &components)
{
    auto writer = Writer();
    auto entityCount = uint32(1);
    auto componentCount = static_cast<uint8>(components.size());
    Serialize(writer, entityCount);
    Serialize(writer, entityId);
    Serialize(writer, componentCount);

    for (const auto &[type, payload] : components)
    {
        auto length = static_cast<uint16>(payload.size());
        Serialize(writer, type);
        Serialize(writer, length);
        writer.buf.insert(writer.buf.end(), payload.begin(), payload.end());
    }
    return writer.buf;
}

std::vector<uint8> MakeEmptySnapshot()
{
    auto writer = Writer();
    auto entityCount = uint32(0);
    Serialize(writer, entityCount);
    return writer.buf;
}

ReplicationRegistry MakeRegistry()
{
    auto registry = ReplicationRegistry();
    registry.Register<TestReplicatedComponent>();
    return registry;
}
} // namespace

TEST_CASE("Entity stores polymorphic components by their concrete type", "[gameplay][replication]")
{
    auto entity = Entity();
    std::unique_ptr<ComponentBase> component = std::make_unique<ConcreteComponent>();
    auto *base = entity.Add(std::move(component));

    REQUIRE(base != nullptr);
    REQUIRE(base->owner == &entity);
    REQUIRE(entity.Get<ConcreteComponent>() == dynamic_cast<ConcreteComponent *>(base));
    REQUIRE(entity.Get<ConcreteComponent>() != nullptr);

    std::unique_ptr<ComponentBase> duplicate = std::make_unique<ConcreteComponent>();
    REQUIRE(entity.Add(std::move(duplicate)) == nullptr);

    std::unique_ptr<ComponentBase> empty;
    REQUIRE(entity.Add(std::move(empty)) == nullptr);
}

TEST_CASE("Entity component lifecycle is consistent and idempotent", "[gameplay][replication]")
{
    auto entity = Entity();
    REQUIRE(entity.role == NetRole::Authority);

    auto *component = entity.Emplace<LifecycleComponent>();
    REQUIRE(component != nullptr);
    REQUIRE(component->owner == &entity);
    REQUIRE(component->beginCount == 0);
    entity.Tick(0.1f);
    REQUIRE(component->tickCount == 0);

    entity.BeginPlay();
    entity.BeginPlay();
    REQUIRE(component->beginCount == 1);
    entity.Tick(0.1f);
    REQUIRE(component->tickCount == 1);

    auto *lateComponent = entity.Emplace<LateLifecycleComponent>();
    REQUIRE(lateComponent != nullptr);
    REQUIRE(lateComponent->owner == &entity);
    REQUIRE(lateComponent->beginCount == 1);

    entity.EndPlay();
    entity.EndPlay();
    REQUIRE(component->endCount == 1);
    REQUIRE(lateComponent->endCount == 1);
    entity.Tick(0.1f);
    REQUIRE(component->tickCount == 1);
    REQUIRE(entity.Emplace<ConcreteComponent>() == nullptr);
}

TEST_CASE("Entity recognizes replicated components inserted through a base pointer", "[gameplay][replication]")
{
    auto entity = Entity();
    std::unique_ptr<IReplicatedComponent> component = std::make_unique<TestReplicatedComponent>();
    auto *added = entity.Add(std::move(component));

    REQUIRE(added != nullptr);
    REQUIRE(entity.Replicates());
    REQUIRE(entity.FindReplicated(TestReplicatedComponent::kNetTypeId) == added);
    REQUIRE(entity.Get<TestReplicatedComponent>() != nullptr);
}

TEST_CASE("World initializes snapshot components before starting proxies and safely removes missing proxies",
          "[gameplay][replication]")
{
    TestReplicatedComponent::beginCount = 0;
    TestReplicatedComponent::endCount = 0;

    auto world = World(1);
    auto *localEntity = world.Create();
    auto registry = MakeRegistry();
    auto bytes = MakeSnapshot(77, {{TestReplicatedComponent::kNetTypeId, SerializeValue(42)}});
    auto reader = Reader{.data = bytes};
    world.ApplySnapshot(reader, registry);

    REQUIRE(reader.ok);
    auto *proxy = world.GetOrCreateByNetId(77);
    REQUIRE(proxy->role == NetRole::Proxy);
    auto *component = proxy->Get<TestReplicatedComponent>();
    REQUIRE(component != nullptr);
    REQUIRE(component->owner == proxy);
    REQUIRE(component->value == 42);
    REQUIRE(component->valueAtBegin == 42);
    REQUIRE(component->hadOwnerAtBegin);
    REQUIRE(TestReplicatedComponent::beginCount == 1);

    auto emptySnapshot = MakeEmptySnapshot();
    auto emptyReader = Reader{.data = emptySnapshot};
    world.ApplySnapshot(emptyReader, registry);

    REQUIRE(emptyReader.ok);
    REQUIRE(TestReplicatedComponent::endCount == 1);
    REQUIRE(world.GetOrCreateByNetId(localEntity->net_id) == localEntity);
    auto *replacement = world.GetOrCreateByNetId(77);
    REQUIRE(replacement->role == NetRole::Proxy);
    REQUIRE(replacement->Get<TestReplicatedComponent>() == nullptr);
}

TEST_CASE("World skips unknown component payloads and does not delete proxies on invalid snapshots",
          "[gameplay][replication]")
{
    TestReplicatedComponent::beginCount = 0;
    TestReplicatedComponent::endCount = 0;

    auto world = World(1);
    auto registry = MakeRegistry();
    auto bytes = MakeSnapshot(77, {{0xFFFFFFFF, {0xAA, 0xBB}},
                                   {TestReplicatedComponent::kNetTypeId, SerializeValue(42)}});
    auto reader = Reader{.data = bytes};
    world.ApplySnapshot(reader, registry);

    REQUIRE(reader.ok);
    REQUIRE(world.GetOrCreateByNetId(77)->Get<TestReplicatedComponent>()->value == 42);
    REQUIRE(TestReplicatedComponent::beginCount == 1);

    auto malformedWriter = Writer();
    auto entityCount = uint32(1);
    auto malformedEntityId = uint32(88);
    auto componentCount = uint8(1);
    auto componentType = TestReplicatedComponent::kNetTypeId;
    auto shortLength = uint16(2);
    Serialize(malformedWriter, entityCount);
    Serialize(malformedWriter, malformedEntityId);
    Serialize(malformedWriter, componentCount);
    Serialize(malformedWriter, componentType);
    Serialize(malformedWriter, shortLength);
    malformedWriter.buf.insert(malformedWriter.buf.end(), {0x01, 0x02});

    auto malformedReader = Reader{.data = malformedWriter.buf};
    world.ApplySnapshot(malformedReader, registry);

    REQUIRE_FALSE(malformedReader.ok);
    REQUIRE(TestReplicatedComponent::endCount == 0);
    REQUIRE(TestReplicatedComponent::beginCount == 1);
    REQUIRE(world.GetOrCreateByNetId(77)->Get<TestReplicatedComponent>()->value == 42);
    REQUIRE(world.GetOrCreateByNetId(88)->Get<TestReplicatedComponent>() == nullptr);
}

TEST_CASE("World Create does not reuse an existing network id", "[gameplay][replication]")
{
    auto world = World(1);
    auto *proxy = world.GetOrCreateByNetId(1);
    auto *authority = world.Create();

    REQUIRE(proxy->net_id == 1);
    REQUIRE(authority->net_id != proxy->net_id);
    REQUIRE(authority->role == NetRole::Authority);
}

TEST_CASE("World snapshots round-trip Transform state", "[gameplay][replication]")
{
    auto source = World(1);
    auto *entity = source.Create();
    auto *transform = entity->Emplace<Transform>();
    REQUIRE(transform != nullptr);
    transform->position = {12.5f, -8.0f};
    transform->rotation = 1.25f;

    auto writer = Writer();
    source.WriteSnapshot(writer);

    auto destination = World(2);
    auto registry = ReplicationRegistry();
    registry.Register<Transform>();
    auto reader = Reader{.data = writer.buf};
    destination.ApplySnapshot(reader, registry);

    REQUIRE(reader.ok);
    auto *proxy = destination.GetOrCreateByNetId(entity->net_id);
    auto *replicatedTransform = proxy->Get<Transform>();
    REQUIRE(replicatedTransform != nullptr);
    CHECK(replicatedTransform->position.x == 12.5f);
    CHECK(replicatedTransform->position.y == -8.0f);
    CHECK(replicatedTransform->rotation == 1.25f);
}
