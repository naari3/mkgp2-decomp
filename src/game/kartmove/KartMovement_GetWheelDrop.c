#include "game/KartMovement.h"

float KartMovement_GetWheelDrop(KartMovement *o, int i) {
    KartMoveParams *r = o->config;
    float v = o->wheelValues[i];
    float d = v - r->rearWheelRadius;
    if (i < 2) {
        d = v - r->frontWheelRadius;
    }
    return d;
}
