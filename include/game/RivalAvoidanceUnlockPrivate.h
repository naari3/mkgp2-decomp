#ifndef GAME_RIVAL_AVOIDANCE_UNLOCK_PRIVATE_H
#define GAME_RIVAL_AVOIDANCE_UNLOCK_PRIVATE_H
#include "game/PhysicsCollisionPrivate.h"
#include "game/types/AIPairRecord.h"
#include "game/types/PathEntry.h"
#include "game/types/RivalWaypoint.h"
struct RivalAvoidanceCandidate {
    int id;
    float distance, angle;
    PhysicsPlainVec position;
    RivalAvoidanceCandidate() {
        id=-1;
        distance=1200000000.0f;
        position.x=20000.0f;
        position.y=20000.0f;
        position.z=20000.0f;
        angle=0.0f;
    }
    ~RivalAvoidanceCandidate() {}
};
#endif
