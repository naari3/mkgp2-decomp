#ifndef GAME_TYPES_CLWCSNOW_H
#define GAME_TYPES_CLWCSNOW_H

#include "game/types/clMapEffectParts.h"

#include "game/types/Vec3f.h"
struct clNormal3D;
struct ZoneVolume;

/* One snowflake, swaying as it falls. */
struct SnowParticle {
    unsigned char active;
    unsigned char pad[3];
    float x, y, depth, alpha;
    float speed, amplitude, angle, angularSpeed;
};

/* Falling snow (objview/clWCSnow.cpp). */
struct clWCSnow : clMapEffectParts {
    clNormal3D *model;
    ZoneVolume *table;
    SnowParticle *particles;
    int delay;
    unsigned char reset, enabled;
    unsigned char pad16[2];
    Vec3f position;
    int randomX, randomY, randomParam, randomDelay;
    clWCSnow();
    virtual ~clWCSnow();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLWCSNOW_H */
