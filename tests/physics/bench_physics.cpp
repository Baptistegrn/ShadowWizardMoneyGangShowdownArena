#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <deque>
#include <random>
#include <vector>

#include "baertgame/physics/collision_matrix.hpp"
#include "baertgame/physics/hitbox.hpp"
#include "baertgame/physics/chunk_grid.hpp"

using namespace baert;
using namespace hlslpp;

namespace
{
constexpr int MapSize = 76; // positions de 0 a 75 inclus
constexpr int NbPlayers = 8;
constexpr int NbSpells = 16;

struct Mover
{
    Hitbox *hb;
    float x, y;   // position actuelle
    float dx, dy; // deplacement sur un tick
};

struct World
{
    ChunkGrid chunk{MapSize, MapSize};
    std::deque<Hitbox> hitboxes; // les pointeurs restent valides
    std::vector<Mover> movers;

    Hitbox *Add(const Hitbox &h, Layer layer)
    {
        hitboxes.push_back(h);
        Hitbox *hb = &hitboxes.back();
        hb->layer = layer;
        chunk.UpdateCells(hb);
        return hb;
    }

    // crowded = false : entites reparties sur la map
    // crowded = true  : les 24 entites entassees au meme endroit
    explicit World(bool crowded)
    {
        std::mt19937 rng(42); // graine fixe : meme map a chaque lancement
        std::uniform_int_distribution<int> percent(0, 99);
        std::uniform_real_distribution<float> spread(2.f, 72.f);
        std::uniform_real_distribution<float> packed(37.f, 39.f);
        std::uniform_real_distribution<float> speed(-0.5f, 0.5f);

        // bordure de murs, puis 20 % de murs et 15 % de vide
        for (int x = 0; x < MapSize - 1; x++)
        {
            for (int y = 0; y < MapSize - 1; y++)
            {
                const bool border = x == 0 || y == 0 || x == MapSize - 2 || y == MapSize - 2;
                const int roll = percent(rng);
                if (!border && roll >= 35)
                    continue;

                const Layer layer = (border || roll < 20) ? Layer::Walls : Layer::Void;
                Add(Hitbox::CreateRect(float2(x + 0.5f, y + 0.5f), float2(0.49f, 0.49f)), layer);
            }
        }

        for (int i = 0; i < NbPlayers + NbSpells; i++)
        {
            const bool player = i < NbPlayers;
            auto &dist = crowded ? packed : spread;
            const float x = dist(rng);
            const float y = dist(rng);
            const float radius = player ? 0.45f : 0.3f;
            Hitbox *hb = Add(Hitbox::CreateCircle(float2(x, y), radius), player ? Layer::Players : Layer::Spells);
            movers.push_back({hb, x, y, speed(rng), speed(rng)});
        }
    }

    // Un tick : test a la position future, puis mise a jour de la grille
    std::size_t Tick()
    {
        std::size_t total = 0;
        for (const Mover &m : movers)
        {
            total += chunk.FutureCollisions(m.hb, float2(m.x + m.dx, m.y + m.dy)).size();
            chunk.UpdateCells(m.hb);
        }
        return total;
    }
};

void Measure(World &world)
{
    using Clock = std::chrono::steady_clock;
    constexpr int NbTicks = 10000;

    std::vector<double> times;
    times.reserve(NbTicks);
    std::size_t collisions = 0;

    for (int i = 0; i < NbTicks; i++)
    {
        const auto start = Clock::now();
        collisions += world.Tick();
        times.push_back(std::chrono::duration<double, std::micro>(Clock::now() - start).count());
    }

    std::sort(times.begin(), times.end());
    WARN("collisions par tick : " << collisions / NbTicks << " | mediane : " << times[NbTicks / 2] << " us"
                                  << " | 99e centile : " << times[NbTicks * 99 / 100] << " us"
                                  << " | max : " << times.back() << " us");
}

// Verifie que la grille ne grossit pas d'un tick a l'autre
std::size_t GridEntries(const World &world)
{
    std::size_t n = 0;
    for (const auto &cell : world.chunk.data)
        n += cell.size();
    return n;
}
} // namespace

TEST_CASE("Tick physique - map normale", "[benchmark][physics]")
{
    World world(false);
    const std::size_t before = GridEntries(world);
    world.Tick();
    REQUIRE(GridEntries(world) == before);

    Measure(world);
    BENCHMARK("tick normal")
    {
        return world.Tick();
    };
}

TEST_CASE("Tick physique - pire cas", "[benchmark][physics]")
{
    World world(true);
    const std::size_t before = GridEntries(world);
    world.Tick();
    REQUIRE(GridEntries(world) == before);

    Measure(world);
    BENCHMARK("tick pire cas")
    {
        return world.Tick();
    };
}