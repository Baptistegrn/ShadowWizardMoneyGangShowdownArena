#include "rigid_body.hpp"
#include <cmath>
#include "chunk_grid.hpp"
namespace baert
{

    RigidBody RigidBody::CreateRectRigidBody(Transform transform, float2 halfsize)
    {
        float2 pos = transform.position;
        Hitbox hitbox = Hitbox::CreateRect(pos, halfsize);
        RigidBody Body;
        Body.my_hitbox = hitbox;
        Body.transform = transform;
        return Body;
    }

    RigidBody RigidBody::CreateCircleRigidBody(Transform transform, float radius)
    {
        float2 pos = transform.position;
        Hitbox hitbox = Hitbox::CreateCircle(pos, radius);
        RigidBody Body;
        Body.my_hitbox = hitbox;
        Body.transform = transform;
        return Body;
    }

    void RigidBody::Move(Transform future_transform,ChunkGrid chunks)
    {
        vector<Hitbox*> hitboxes = chunks.FutureCollisions(&my_hitbox, future_transform.position);
        for (Hitbox* hb : hitboxes) {
            if (hb->layer != Layer::Walls || hb->layer != Layer::Void)
            {
                float dx = future_transform.position.x - transform.position.x;
                float dy = future_transform.position.y - transform.position.y;
                float angle = std::atan2(dy, dx);      // en radians
                transform.rotation = angle;
            }
            //TODO : case where spell or players hits:
        }
    }
}
