#ifndef GAME_TYPES_CLPLAYCAMERA_H
#define GAME_TYPES_CLPLAYCAMERA_H

#include "game/types/Vec.h"
#include "game/types/PlayCamMtxBuf.h"
#include "game/types/Vec3c.h"

/* A kart's race camera (playcamera.cpp); clCarObject owns one. The
 * constructor takes the character, the kart type, the start slot and the
 * kart's movement (src). */

struct KartMovement;

struct PlayCamSpin {
    unsigned char on;
    float step;
    float angle; /* 0..1 and back, times 70 degrees */
    PlayCamSpin() : on(0), step(0.0f), angle(0.0f) {}
    ~PlayCamSpin();
    void Start();
};

struct PlayCamShake {
    int timer;
    int unusedBC;
    Vec offset;
    PlayCamShake() : timer(0), unusedBC(0) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    }
    ~PlayCamShake();
    unsigned char IsActive() const;
    void SetFromView(float dir);
    void Step();
    Vec GetOffset() const;
};

/* clPlayCamera::fadeMode: which way FadedDistance moves the camera between
 * its two distances. A boost pulls it back, its end lets it return. */
enum PlayCamFade {
    CAMFADE_NONE = 0,   /* at the near distance */
    CAMFADE_TO_NEAR = 1,
    CAMFADE_TO_FAR = 2  /* and stays there */
};

/* clPlayCamera::holdMode (clPlayCamera::SetHoldMode): what the race camera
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
    int character;
    int kartType;
    int typeRow;   /* kartType > 1: the second row of g_playCamCharaTable */
    int startSlot;
    struct KartMovement *src;
    unsigned char firstPersonView;
    unsigned char snapNext;
    Matrix44 mtx;
    PlayCamMtxBuf view;
    float fade;
    float fadeStep;
    int fadeMode;          /* PlayCamFade */
    int holdMode;          /* PlayCamHold */
    Vec3c fixedPosition;
    Vec3c camPos;
    Vec3c axis;
    float unused94;
    float targetSpeedPull; /* 0..2.5: how far speed and coins pull the camera back (15 units each) */
    float speedPull;
    float introLeft;       /* 1 to 0 over the 360 frames of the three intro shots */
    float heightOffset;
    float groundBump;
    PlayCamSpin spin;
    PlayCamShake shake;
    int courseCam;
    float blackAlpha;      /* the black fade between the intro shots */

    clPlayCamera(int character, int kartType, int startSlot, struct KartMovement *src, unsigned char active,
                 unsigned char isPlayer, unsigned char firstPersonView, float yaw);
    ~clPlayCamera();
    void SetFirstPersonView(int enabled);
    void LerpView(const float *target, float t);
    void SetHeightOffset(float value);
    unsigned char IsIntroPlaying();
    void SetFixedPosition(const Vec *v);
    void SetHoldMode(int value); /* PlayCamHold */
    void Tick(struct clCamera *lineCam, struct clCamera *worldObj);
    void FadeAtCut(int shotFrame);
    void EaseView(Matrix44 &m2);
    void StepSpin();
    void EaseSpeedPull();
    void StepSimple(struct clCamera *lineCam, struct clCamera *worldObj);
    void SetTargetSpeedPull(float value);
    int TriggerSpinFlash();
    void BeginReturn();
    void BeginPullBack();
    void RotateByYaw(float yaw);
    void InitView(float yaw);
    float PullDistance();
    float FadedDistance(float lo, float hi);
    void LerpRow(const float *target, float t, float scale, int row);
};

#endif /* GAME_TYPES_CLPLAYCAMERA_H */
