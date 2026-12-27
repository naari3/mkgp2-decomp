#ifndef GAME_TYPES_CLKPTHUNDER_H
#define GAME_TYPES_CLKPTHUNDER_H
#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"
struct CourseSpark {
    unsigned char active;
    unsigned char pad[3];
    int timer;
    int index;
};
struct clKPThunder : clMapEffectParts {
    HSD_JObj *root;
    int count;
    clNormal3D *volcano, *thunder;
    HSD_JObj *joints[4];
    CourseSpark sparks[5];
    int cooldown, randomIndex;
    virtual ~clKPThunder();
    virtual void Update();
    virtual void Draw();
    clKPThunder(HSD_JObj *at);
};
#endif
