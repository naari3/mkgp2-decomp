#ifndef GAME_CASTLESCENERY_H
#define GAME_CASTLESCENERY_H

/* The moving scenery of Bowser's castle, shared by the challenge
 * (clCGameKP) and the demo scene before it (clCGameDemoKP). */

#include "game/DegToRad.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/JObjInline.h"
#include "sysdolphin/baselib/jobj.h"

/* Adds step to an angle below a full turn. */
static inline void Turn(float &angle, float step) {
    angle += step;
    if (angle >= DEG_TO_RAD(360.0f)) {
        angle -= DEG_TO_RAD(360.0f);
    }
}

/* The course's moving scenery for one frame: the lava's three textures flow
 * and the sky and its clouds turn at their own speeds. */
static inline void AnimateScenery(HSD_JObj *&lavaA, HSD_JObj *&lavaB, HSD_JObj *&lavaC, HSD_JObj *&sky, float &skyAngle,
                                  HSD_JObj *&clouds, float &cloudAngle) {
    JObjTree_TranslateTObjs(lavaA, 0.0f, 0.002f);
    JObjTree_TranslateTObjs(lavaB, 0.0f, -0.002f);
    JObjTree_TranslateTObjs(lavaC, 0.0f, -0.002f);
    Turn(skyAngle, DEG_TO_RAD(1.0f) / 20.0f);
    Turn(cloudAngle, DEG_TO_RAD(1.0f) / 30.0f);
    HSD_JObjSetRotationY(sky, skyAngle);
    HSD_JObjSetRotationY(clouds, cloudAngle);
}

#endif
