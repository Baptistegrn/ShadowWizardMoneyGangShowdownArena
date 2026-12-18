#pragma once
#include "chunk_grid.hpp"
#include "../gameplay/core/entity.hpp"
#include "baertgame/gameplay/components/transform.hpp"
#include "baertgame/physics/hitbox.hpp"
using namespace baert;

namespace baert
{
    class RigidBody
    {
        Hitbox my_hitbox;
        Transform transform;

        public:
        static RigidBody CreateRectRigidBody(Transform transform, float2 half_size);
        static RigidBody CreateCircleRigidBody(Transform transform, float radius);
        void Move(Transform future_transform,ChunkGrid chunks);
        void CheckInteractions(vector<Hitbox*> hitboxes);
    };


}
