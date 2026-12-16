#include <catch2/catch_test_macros.hpp>

#include <algorithm>

#include "baertgame/physics/collision_matrix.hpp"
#include "baertgame/physics/hitbox.hpp"
#include "baertgame/physics/chunk_grid.hpp"

using namespace baert;
using namespace hlslpp;

namespace
{
bool HasCell(const auto &cells, int x, int y)
{
    return std::any_of(cells.begin(), cells.end(),
                       [&](const int2 &c) { return static_cast<int>(c.x) == x && static_cast<int>(c.y) == y; });
}
} // namespace

TEST_CASE("CollisionMatrix respecte le tableau", "[collision][matrix]")
{
    CollisionMatrix m;
    const bool expected[4][4] = {
        // Walls Players Spells Void
        {false, true, true, false},  // Walls
        {true, true, true, true},    // Players
        {true, true, true, false},   // Spells
        {false, true, false, false}, // Void
    };

    for (int a = 0; a < 4; a++)
    {
        for (int b = 0; b < 4; b++)
        {
            CAPTURE(a, b);
            CHECK(m.interact_with(static_cast<Layer>(a), static_cast<Layer>(b)) == expected[a][b]);
        }
    }
}

TEST_CASE("CircleRect", "[collision][hitbox]")
{
    const float2 center(0.f, 0.f);
    const float2 half(1.f, 1.f);

    CHECK(Hitbox::CircleRect(float2(0.f, 0.f), 0.5f, center, half));       // dedans
    CHECK(Hitbox::CircleRect(float2(2.f, 0.f), 1.f, center, half));        // contact
    CHECK_FALSE(Hitbox::CircleRect(float2(2.5f, 0.f), 1.f, center, half)); // loin
    CHECK_FALSE(Hitbox::CircleRect(float2(2.f, 2.f), 1.f, center, half));  // coin
}

TEST_CASE("CollideWith", "[collision][hitbox]")
{
    CollisionMatrix m;

    SECTION("rect-rect")
    {
        auto a = Hitbox::CreateRect(float2(1.f, 1.f), float2(0.5f, 0.5f));
        auto touche = Hitbox::CreateRect(float2(2.f, 1.f), float2(0.5f, 0.5f));
        auto loin = Hitbox::CreateRect(float2(3.f, 1.f), float2(0.5f, 0.5f));
        CHECK(a.CollideWith(&touche, &m) == &touche);
        CHECK(a.CollideWith(&loin, &m) == nullptr);
    }

    SECTION("cercle-cercle")
    {
        auto a = Hitbox::CreateCircle(float2(1.f, 1.f), 0.5f);
        auto touche = Hitbox::CreateCircle(float2(2.f, 1.f), 0.5f);
        auto diagonale = Hitbox::CreateCircle(float2(2.f, 2.f), 0.5f);
        CHECK(a.CollideWith(&touche, &m) == &touche);
        CHECK(a.CollideWith(&diagonale, &m) == nullptr);
    }

    SECTION("rect-cercle dans les deux sens")
    {
        auto r = Hitbox::CreateRect(float2(1.f, 1.f), float2(0.5f, 0.5f));
        auto c = Hitbox::CreateCircle(float2(1.75f, 1.f), 0.5f);
        CHECK(r.CollideWith(&c, &m) == &c);
        CHECK(c.CollideWith(&r, &m) == &r);
    }
}

TEST_CASE("FutureCells", "[collision][hitbox]")
{
    auto hb = Hitbox::CreateRect(float2(1.f, 1.f), float2(0.25f, 0.25f));

    SECTION("une seule cellule")
    {
        auto cells = hb.FutureCells(float2(5.5f, 5.5f));
        CHECK(cells.size() == 1);
        CHECK(HasCell(cells, 5, 5));
    }

    SECTION("a cheval sur quatre cellules")
    {
        auto cells = hb.FutureCells(float2(2.f, 2.f));
        CHECK(cells.size() == 4);
        CHECK(HasCell(cells, 1, 1));
        CHECK(HasCell(cells, 1, 2));
        CHECK(HasCell(cells, 2, 1));
        CHECK(HasCell(cells, 2, 2));
    }

    SECTION("pas de cellule negative")
    {
        auto cells = hb.FutureCells(float2(0.f, 0.f));
        CHECK(cells.size() == 1);
        CHECK(HasCell(cells, 0, 0));
    }
}

TEST_CASE("TableauChunk::UpdateCells ne duplique pas", "[collision][chunk]")
{
    ChunkGrid chunk(10, 10);
    auto hb = Hitbox::CreateRect(float2(1.5f, 1.5f), float2(0.25f, 0.25f));

    chunk.UpdateCells(&hb);
    chunk.UpdateCells(&hb);

    CHECK(chunk.GetData(1, 1).size() == 1);
}

TEST_CASE("TableauChunk::FutureCollisions", "[collision][chunk]")
{
    ChunkGrid chunk(10, 10);
    auto hb = Hitbox::CreateRect(float2(1.5f, 1.5f), float2(0.5f, 0.5f));
    auto other = Hitbox::CreateRect(float2(5.5f, 1.5f), float2(0.5f, 0.5f));
    chunk.UpdateCells(&hb);
    chunk.UpdateCells(&other);

    SECTION("detecte a la position future, sans doublon")
    {
        auto result = chunk.FutureCollisions(&hb, float2(5.f, 1.5f));
        REQUIRE(result.size() == 1);
        CHECK(result[0] == &other);
    }

    SECTION("rien si la destination est libre")
    {
        CHECK(chunk.FutureCollisions(&hb, float2(3.f, 1.5f)).empty());
    }
}
