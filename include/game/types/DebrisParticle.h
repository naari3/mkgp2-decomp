#ifndef GAME_TYPES_DEBRISPARTICLE_H
#define GAME_TYPES_DEBRISPARTICLE_H

typedef struct BoxParticle {
    float x, y, z;
    float vx, vy, vz;
    float acceleration;
    float age;
    float scale;
    float rotation;
    float spin;
#ifdef __cplusplus
    BoxParticle();
    ~BoxParticle();
#endif
} DebrisParticle;

#endif /* GAME_TYPES_DEBRISPARTICLE_H */
