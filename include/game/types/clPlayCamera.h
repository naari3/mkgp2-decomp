#ifndef GAME_TYPES_CLPLAYCAMERA_H
#define GAME_TYPES_CLPLAYCAMERA_H

/* A kart's race camera (playcamera.cpp, ShadowBillboard.c); clCarObject
 * owns one. C code sees it as PlayCamera (types/PlayCamera.h). The
 * constructor takes the character, the kart type and the start slot as
 * owner, viewIndex and scene, and the kart's movement as src.
 * RotateByYaw is defined inline in ShadowBillboard.c. */
#include "game/types/Vec3f.h"
#include "game/types/PCMtxBuf.h"

struct KartMovement;

struct PCSpin {
    unsigned char on;
    float b0;
    float b4;
    PCSpin() : on(0), b0(0.0f), b4(0.0f) {}
    ~PCSpin();
};

struct PCShake {
    int timer;
    int unusedBC;
    Vec3f offset;
    PCShake() : timer(0), unusedBC(0) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    }
    ~PCShake();
};

struct PCVec3 {
    float x, y, z;
    PCVec3() {}
    ~PCVec3();
};

struct clPlayCamera {
    unsigned char active;
    int owner;
    int viewIndex;
    int multiView;
    int scene;
    struct KartMovement *src;
    unsigned char coinJumpEnabled;
    unsigned char snapNext;
    float mtx[16];
    PCMtxBuf view;
    float fade;
    float fadeStep;
    int fadeMode;
    int holdMode;
    PCVec3 fixedPosition;
    PCVec3 camPos;
    PCVec3 axis;
    float unused94;
    float targetSaturation;
    float saturation;
    float introFade;
    float heightOffset;
    float groundBump;
    PCSpin spin;
    PCShake shake;
    int courseCam;
    float courseCamWeight;

    clPlayCamera(int owner, int viewIndex, int scene, struct KartMovement *src, unsigned char active,
                 unsigned char isPlayer, unsigned char coinJumpEnabled, float yaw);
    ~clPlayCamera(); /* PlayCamera_Dtor in ShadowBillboard.c, still a C function */
    void RotateByYaw(float yaw);
};

#endif /* GAME_TYPES_CLPLAYCAMERA_H */
