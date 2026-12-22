#ifndef GAME_TYPES_PLAYERCAR_H
#define GAME_TYPES_PLAYERCAR_H

#include "game/types/CarObject.h"

extern "C" {
int GetDisplayBufferIndex(void);
float GetCourseStartYaw(void);
}

/* The challenge games' player kart: a CarObject on this cabinet's display,
 * placed at the course start with the start yaw. The games differ only in
 * the cc class and the path id they pass. */
struct PlayerCar : CarObject {
    PlayerCar(const float *x, const float *z, int chara, int cc, int pathId)
        : CarObject(GetDisplayBufferIndex(), chara, *x, *z, GetCourseStartYaw(), cc, 0, 1, pathId, 0, 0) {}
};

#endif /* GAME_TYPES_PLAYERCAR_H */
