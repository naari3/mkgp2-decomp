#ifndef GAME_GROUNDED_MOVEMENT_PRIVATE_H
#define GAME_GROUNDED_MOVEMENT_PRIVATE_H
#include "game/PhysicsCollisionPrivate.h"
#include "game/types/AIPairRecord.h"

struct GroundedWaypoint { union { int valid; float metadata; }; float x,y,z; };
#endif
