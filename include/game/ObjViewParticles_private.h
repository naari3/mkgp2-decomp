#ifndef OBJVIEW_PARTICLES_PRIVATE_H
#define OBJVIEW_PARTICLES_PRIVATE_H
#include "game/mapobject/mapobject.h"

struct ParticleDirection {
    Vec3f direction;
    int cooldown;
};
struct ObjParticle {
    float age;
    Vec3f position;
    Vec3f rotation;
    float ageStep;
    float alpha;
    Vec3f velocity;
    Vec3f spin;
    float sway;
    float phase;
    float phaseStep;
};
struct ObjParticleView {
    void *vtable;
    clNormal3D *model;
    ParticleDirection *directions;
    ObjParticle *particles;
    int positionRandom;
    int spinRandom;
    int phaseRandom;
    int cooldownRandom;
    int velocityRandom;
};
struct ParticleEmitter {
    Vec3f start;
    Vec3f end;
};
extern "C" {
extern ParticleEmitter kBlossomEmitters[7];
extern float g_randTable64[64];
extern float g_randTable48[49];
}
#endif
