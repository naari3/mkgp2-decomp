#ifndef GAME_TYPES_CLPLAYCAMERA_H
#define GAME_TYPES_CLPLAYCAMERA_H

/* A kart's race camera (playcamera.cpp, ShadowBillboard.c); clCarObject
 * owns one. The
 * constructor takes the character, the kart type and the start slot as
 * owner, viewIndex and scene, and the kart's movement as src.
 * RotateByYaw (linked as Camera_RotateByYaw) and the destructor are
 * defined in ShadowBillboard.c, before the constructor. */
#include "game/types/Vec.h"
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
    Vec offset;
    PCShake() : timer(0), unusedBC(0) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    }
    ~PCShake();
};

#include "game/types/Vec3c.h"


/* clPlayCamera::holdMode (PlayCamera_SetHoldMode): what the race camera
 * looks at while an item holds the kart. */
enum PlayCamHold {
    CAMHOLD_FOLLOW = 0,     /* the normal chase camera */
    CAMHOLD_KART = 1,       /* stays put, looks at the kart */
    CAMHOLD_FIXED_XZ = 2,   /* looks at fixedPosition at the kart's height (tornado) */
    CAMHOLD_RISE = 3,       /* looks at the kart from above it (explosion) */
    CAMHOLD_FIXED = 4       /* looks at fixedPosition (boss grab) */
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
    int holdMode;          /* PlayCamHold */
    Vec3c fixedPosition;
    Vec3c camPos;
    Vec3c axis;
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
    ~clPlayCamera();
    void RotateByYaw(float yaw);
};

#endif /* GAME_TYPES_CLPLAYCAMERA_H */
