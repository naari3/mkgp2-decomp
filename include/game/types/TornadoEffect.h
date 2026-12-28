#ifndef GAME_TYPES_TORNADOEFFECT_H
#define GAME_TYPES_TORNADOEFFECT_H

/*
 * The kart's visual controller (0x154 bytes): wheel and tire effects, the
 * tornado model and its draw effect. The constructor (0x80056EC0) is in
 * TornadoEffect.cpp, the destructor (TornadoEffect::~TornadoEffect, 0x80056C4C) in
 * KartItemRender.cpp.
 * C++ only (Vec3c has a destructor).
 */

#include "game/types/Matrix44.h"

struct KartDriver;
struct clNormal3D;

#include "game/types/Vec3c.h"

struct TornadoEffect {
    unsigned char mode;
    int characterId;
    unsigned char tireEffectsEnabled;
    KartDriver *driver;       /* 0x0C */
    struct DrawEffect *effect; /* 0x10 */
    void *x14;  /* SpawnHitEffect spawns only while set; nothing sets it */
    float wheelHeight;
    float modelMatrix[16];
    Vec3c matrixRow;
    float localMatrix[16];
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
    unsigned char flagD0, flagD1, warpTransit;  /* flagD0 / D1: cleared at init, never read */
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
    int warpFrames;
    int shadowAreaFrames;
    int scaleChange;
    int wheelScaleChange;
    int primaryItem;
    int secondaryItem;
    TornadoEffect(unsigned char mode, KartDriver *driver, float x, float y, int chara,
                  unsigned char tires, float z);
    ~TornadoEffect();

    void TriggerShadowArea();
    void SetPrimaryItemVisual(int item, int flag);
    void SetSecondaryItemVisual(int item, int flag);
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
    void SetWarpTransit(unsigned char on);
    void StartWarpTransit();
    void Tick(int display);
    void SubmitRender();
    void InitDetails(KartDriver *drv, float x, float y, float z);

    void ComposeRenderMatrix(const Matrix44 *src, Matrix44 *out) const;
    void DispatchEffectRenderByState();
    void EndRenderOverride();
    void FlushRenderIfReady();
    void FlushPendingRender();
};

#endif
