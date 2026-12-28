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

struct KartDriver;
struct clNormal3D;

#include "game/types/Vec3c.h"

struct KartVisual {
    unsigned char mode;
    int characterId;
    unsigned char tireEffectsEnabled;
    KartDriver *driver;       /* 0x0C */
    struct DrawEffect *effect; /* 0x10 */
    void *x14;  /* SpawnHitEffect spawns only while set; nothing sets it */
    float wheelHeight;
    Matrix44 modelMatrix;
    Vec3c matrixRow;
    Matrix44 localMatrix;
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
    int scaleMode;
    char padD8[8];
    Vec3c targetScale;
    Vec3c scale;
    unsigned char flagF8;  /* flagF8, valueFC: cleared at init, never read */
    float valueFC;
    int renderFrames;
    int wheelScaleMode;
    float targetWheelScale;
    float wheelScale;
    float wheelScaleStep;
    float spinAngle;
    float previousSpinAngle;
    float targetLean;
    float lean;
    int visualState;
    int secondaryVisualState;
    unsigned char drawSpecialEffect;
    int visualStateFrames;
    int secondaryVisualStateFrames;
    int itemCooldown;
    int dashFxFrames;  /* PulseDashFx countdown, -1 while held by SetDashFx */
    int shadowAreaFrames;
    int scaleChange;
    int wheelScaleChange;
    int primaryItem;
    int secondaryItem;
    KartVisual(unsigned char mode, KartDriver *driver, float x, float y, int chara,
                  unsigned char tires, float z);
    ~KartVisual();

    void TriggerShadowArea();
    void SetPrimaryItemVisual(int item, int restart);
    void SetSecondaryItemVisual(int item, int restart);
    void ClearItemVisual(int item);
    void SetSecondaryVisualState(int v, unsigned char reset);
    void SetScale(unsigned char now, float x, float y, float z);
    void TriggerWheelScaleAnim(float v);
    void SetSpinAngle(float v);
    float GetSpinAngle();
    void SetSquashY(float y);
    void SpawnHitEffect(float x, float y, float z, float centerX, float centerY, float centerZ, float scale);
    void SetModelMatrix(const float *m);
    void SetSteer(float v);
    void SetMatrixRow(float x, float y, float z);
    void ResetTireStrength(float a, float b);
    void SetTireStrengthAndRate(float a, float b);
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
    void SetVisualState(int r, int restart);
    void SetVisualState2(int r, int restart);
    void ReapplyCompact(int item, int restart);
};

#endif
