#ifndef GAME_TYPES_CLSCREENEFFECT_H
#define GAME_TYPES_CLSCREENEFFECT_H

/* clScreenEffect (RTTI "clScreenEffect", a teSingleton<clScreenEffect>): the
 * screen transitions (fade, iris, shake, flash, quad, roulette). Defined in
 * TransitionEffect.cpp; g_screenEffect is the instance. */
#include "game/TransitionEffectPrivate.h"

extern "C" {
void __ct__10clNormal3DFPCcUc(void *, const char *, int);
void Object_SetJObjFlagsAll(void *, int);
}

struct TransitionFadeInit : TransitionFade {
    TransitionFadeInit() { delay = 0.0f; remaining = 0.0f; }
    ~TransitionFadeInit() {}
};
struct TransitionIrisInit : TransitionIris {
    TransitionIrisInit() { remaining = 0.0f; step = 0.0f; closing = 1; }
    ~TransitionIrisInit() {}
};
struct TransitionShakeInit {
    float remaining;
    TransitionShakeInit() { remaining = 0.0f; }
    ~TransitionShakeInit() {}
};
struct TransitionFlashInit : TransitionFlash {
    TransitionFlashInit() { remaining = 0.0f; active = 0; }
    ~TransitionFlashInit() {}
};
struct TransitionQuadInit : TransitionQuad {
    TransitionQuadInit() { active = 0; }
    ~TransitionQuadInit() {}
};
struct TransitionModelInit {
    unsigned char opaque[0x5C];
    TransitionModelInit() { __ct__10clNormal3DFPCcUc(this, "warp.dat", 1); }
};
#include "game/types/clNormal3D.h"
#include "game/TransitionEffectMembers.h"
typedef TransitionModelOwnerT<TransitionModelInit> TransitionModelOwner;
struct TransitionRouletteInit {
    TransitionModelOwner holder;
    float remaining, speed, fade;
    int phase;
    float elapsed;
    unsigned char active;
    TransitionRouletteInit() {
        Object_SetJObjFlagsAll(holder.object, 0x200);
        ((clNormal3D *)holder.object)->SetEnabled(1);
        remaining = 0.0f;
    }
};
#include "game/types/teSingleton.h"
class clScreenEffect;
class clScreenEffect : public teSingleton<clScreenEffect> {
public:
    TransitionOwner<TransitionFadeInit> fade;
    TransitionOwner<TransitionIrisInit> iris;
    TransitionOwner<TransitionShakeInit> shake;
    TransitionOwner<TransitionFlashInit> flash;
    TransitionOwner<TransitionQuadInit> quad;
    TransitionOwner<TransitionRouletteInit> roulette;
    int mode;
    float duration;
    unsigned char active;
    TransitionEmptyMember<clScreenEffect> emptyMember;
    unsigned char align[2];
    TransitionRenderState<clScreenEffect> renderState;
    clScreenEffect();
    virtual ~clScreenEffect();
    static TransitionEffectView *Create();
};
extern "C" clScreenEffect *g_screenEffect;

#endif
