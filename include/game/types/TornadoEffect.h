#ifndef GAME_TYPES_TORNADOEFFECT_H
#define GAME_TYPES_TORNADOEFFECT_H

/*
 * The kart's visual controller (0x154 bytes): wheel and tire effects, the
 * tornado model and its draw effect. Constructed by TornadoEffect_Ctor
 * (0x80056EC0), destroyed by VisualEffectHolder_Dtor (0x80056C4C).
 * C++ only (Vec3c has a destructor).
 */

struct KartDriver;
struct clNormal3D;

#include "game/types/Vec3c.h"

struct TornadoEffect {
    unsigned char mode;
    int characterId;
    unsigned char tireEffectsEnabled;
    KartDriver *driver;       /* 0x0C */
    void *effect;             /* 0x10: DrawEffect */
    void *x14;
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
    int leftTerrainType;
    int rightTerrainType;
    unsigned char flagD0, flagD1, warpTransit;
    int scaleMode;
    char padD8[8];
    Vec3c targetScale;
    Vec3c scale;
    unsigned char flagF8;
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
    ~TornadoEffect(); /* VisualEffectHolder_Dtor */
};

#endif
