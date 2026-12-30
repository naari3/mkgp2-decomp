#ifndef GAME_TYPES_KARTVISUAL_H
#define GAME_TYPES_KARTVISUAL_H

/*
 * The kart's visual controller (0x154 bytes): wheel and tire effects, the
 * tornado model and its draw effect. The constructor (0x80056EC0) is in
 * KartVisual.cpp, the destructor (KartVisual::~KartVisual, 0x80056C4C) in
 * KartItemRender.cpp.
 * C++ only (Vec3c has a destructor).
 */

#include "game/types/Matrix44.h"
#include "game/types/Vec3c.h"

struct KartDriver;
struct clNormal3D;

/* KartVisual::visualState: the tint DispatchEffectRenderByState adds to the
 * kart (the KartItem_RenderCb_<colour> pairs). secondaryVisualState takes
 * the last two, which swap the kart's material instead. */
enum KartVisualState {
    KARTVIS_NONE = 0,
    KARTVIS_SHOCK_BLINK = 1, /* teal, 5 frames in 8: the electric stick's hit */
    KARTVIS_POWER_GLOW = 2,  /* yellow: star, power-ups, shell bodies */
    KARTVIS_GREEN = 3,       /* green; nothing sets it */
    KARTVIS_SLIPPERY = 4,    /* yellow: the slippery mushroom */
    KARTVIS_WHITE_GLOW = 5,  /* white: food and drinks, the high beam's hit */
    KARTVIS_HIT = 6,         /* violet: most item hits */
    KARTVIS_IN_SHADOW = 7,   /* darkened, in a shadow area */
    KARTVIS_HEAVY = 9,       /* secondary: the heavy mushroom's flash material */
    KARTVIS_INVISIBLE = 10   /* secondary: faded (invisible mushroom, soul flower) */
};

/* KartVisual::scaleMode: how Tick moves scale toward targetScale. */
enum KartScaleMode {
    KARTSCALE_NONE = 0,
    KARTSCALE_UNSQUASH = 1, /* y back up to 1 over 60 frames (SetSquashY) */
    KARTSCALE_UNIFORM = 2,  /* all axes to targetScale.y (giant, shrunk) */
    KARTSCALE_PER_AXIS = 3  /* each axis 0.1 a frame (SetScale) */
};

/* KartVisual::wheelScaleMode: how Tick moves the wheels' scale. */
enum KartWheelScaleMode {
    WHEELSCALE_NORMAL = 0, /* back to 1, 0.1 a frame */
    WHEELSCALE_TARGET = 1, /* to targetWheelScale (TriggerWheelScaleAnim) */
    WHEELSCALE_PULSE = 2   /* between 0.75 and 1.25 (the big-small tyre hit) */
};

struct KartVisual {
    unsigned char isRaceKart; /* 1 for a race kart (clCarObject), 0 for a demo scene's */
    int characterId;
    unsigned char tireEffectsEnabled;
    KartDriver *driver;       /* 0x0C */
    struct DrawEffect *effect; /* 0x10 */
    void *x14;  /* SpawnHitEffect spawns only while set; nothing sets it */
    float wheelHeight;
    Matrix44 modelMatrix;
    Vec3c matrixRow;  /* SetMatrixRow (car.cpp, clEnemyThink); nothing reads it */
    Matrix44 localMatrix;  /* set to identity at init; nothing reads it */
    clNormal3D *model;        /* 0xA8: tornado.dat */
    float steer;
    float initialTireStrength;
    unsigned char fullTireStrength;
    float tireStrength;
    float tireRate;
    unsigned char suppressTireEffect;
    float pendingTireStrength;
    int leftTerrainType;   /* enum TerrainType */
    int rightTerrainType;
    unsigned char flagD0, flagD1;  /* cleared at init, never read */
    unsigned char dashFx;  /* dash effects on (boost, warp run; PulseDashFx: 15 frames after a coin) */
    int scaleMode;        /* KartScaleMode */
    char padD8[8];
    Vec3c targetScale;
    Vec3c scale;
    unsigned char flagF8;  /* flagF8, valueFC: cleared at init, never read */
    float valueFC;
    int tornadoFadeFrames;  /* 60 on a tornado hit (ITEM_TATUMAKI_HIT): the tornado model fades over them; -1 at init */
    int wheelScaleMode;   /* KartWheelScaleMode */
    float targetWheelScale;
    float wheelScale;
    float wheelScaleStep;
    float spinAngle;
    float previousSpinAngle;
    float targetLean;
    float lean;
    int visualState;      /* KartVisualState: the tint */
    int secondaryVisualState; /* 0, KARTVIS_HEAVY or KARTVIS_INVISIBLE */
    unsigned char drawSpecialEffect;
    int visualStateFrames;
    int secondaryVisualStateFrames;
    int itemCooldown;
    int dashFxFrames;  /* PulseDashFx countdown, -1 while held by SetDashFx */
    int shadowAreaFrames;
    int scaleChange;
    int wheelScaleChange;
    int primaryItem;      /* the kart's own item effect (SetPrimaryItemVisual), -1 for none */
    int secondaryItem;    /* the item that hit it (SetSecondaryItemVisual), -1 for none */
    KartVisual(unsigned char raceKart, KartDriver *driver, float x, float y, int chara,
                  unsigned char tires, float z);
    ~KartVisual();

    void TriggerShadowArea();
    void SetPrimaryItemVisual(int item, int restart);
    void SetSecondaryItemVisual(int item, int restart);
    void ClearItemVisual(int item);
    void SetSecondaryVisualState(int state, unsigned char reset);
    void SetScale(unsigned char now, float x, float y, float z);
    void TriggerWheelScaleAnim(float v);
    void SetSpinAngle(float v);
    float GetSpinAngle();
    void SetSquashY(float y);
    void SpawnHitEffect(float x, float y, float z, float centerX, float centerY, float centerZ, float scale);
    void SetModelMatrix(const float *m);
    void SetSteer(float v);
    void SetMatrixRow(float x, float y, float z);
    void ResetTireStrength(float strength, float rate);
    void SetTireStrengthAndRate(float strength, float rate);
    void SuppressTireEffect();
    void SetFullTireStrength(unsigned char on);
    void SetTargetLean(float v);
    void ResumeTireEffect(float v);
    void SetTerrainTypes(unsigned int leftFlags, unsigned int rightFlags);  /* TerrainFlag words */
    void SetDashFx(unsigned char on);
    void PulseDashFx();
    void Tick(int display);
    void SubmitRender();
    void InitDetails(KartDriver *drv, float x, float y, float z);

    void ComposeRenderMatrix(const Matrix44 *src, Matrix44 *out) const;
    void DispatchEffectRenderByState();
    void EndRenderOverride();
    void FlushRenderIfReady();
    void FlushPendingRender();
    void SetVisualState(int state, unsigned char restart);
    void ReapplyCompact(int item, int restart);
};

#endif
