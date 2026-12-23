#ifndef GAME_TYPES_CLRBSHOOTINGSTAR_H
#define GAME_TYPES_CLRBSHOOTINGSTAR_H

#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec3f.h"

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
    Vec3f pos;
    float speed, maxAlpha;
};

/* The RB course's shooting stars (objview/clRBShootingStar.cpp). */
class clRBShootingStar : public clMapEffectParts {
public:
    virtual ~clRBShootingStar();
    virtual void Update();
    virtual void Draw();
    clRBShootingStar(clNormal3D *);
    clNormal3D *model, *billboard;
    int count;
    ShootingStar *matrices;
    StarSparkle *particles;
    int delay, randomIndex, variationIndex;
};

#endif /* GAME_TYPES_CLRBSHOOTINGSTAR_H */
