#ifndef GAME_TYPES_CLKPTHUNDER_H
#define GAME_TYPES_CLKPTHUNDER_H
#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"
/* One lightning flash of clKPThunder: lit for 0x50 frames at root's child
 * joint `index`, picked at random among those not already lit. */
struct CourseSpark {
    unsigned char active;
    int timer;
    int index;
};
/* The lightning over the volcano on the Bowser cup's course
 * (clKPThunder.cpp). */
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
    void ApplyTransform(HSD_JObj *j);
};
#endif
