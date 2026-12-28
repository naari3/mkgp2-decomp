#ifndef GAME_TYPES_CLRBSHOOTINGSTAR_H
#define GAME_TYPES_CLRBSHOOTINGSTAR_H

#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"

struct clNormal3D;

/* One star: a copy of a star joint's world matrix, stretched at random. */
struct ShootingStar {
    float age;
    HSD_JObj *joint;
    float matrix[3][4];
};

/* One sparkle of a star's tail, drawn with the billboard model. */
struct StarSparkle {
    float age, scale, alpha;
    Vec pos;
    float speed, maxAlpha;
    void UpdateParticle();
};

/* The RB course's shooting stars (objview/clRBShootingStar.cpp). */
struct clCamera;
class clRBShootingStar : public clMapEffectParts {
public:
    virtual ~clRBShootingStar();
    virtual void Update();
    virtual void Draw();
    clRBShootingStar(clNormal3D *root);
    clNormal3D *model, *billboard; /* shooting_star.dat, star_dust.dat */
    int count;                     /* star joints */
    ShootingStar *matrices;        /* one per star joint */
    StarSparkle *particles;        /* 60 sparkles */
    int delay;                     /* frames until the next launch */
    int randomIndex, variationIndex; /* g_randTable64 / g_randTable48 positions */
    StarSparkle *Particle(int i) { return &particles[i]; }
    float Variation();
    void FreeParticle(StarSparkle *&out);
    void InitializeMatrix(clCamera *scene, int index);
    void UpdateMatrices(int &i);
};

#endif /* GAME_TYPES_CLRBSHOOTINGSTAR_H */
