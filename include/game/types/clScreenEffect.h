#ifndef GAME_TYPES_CLSCREENEFFECT_H
#define GAME_TYPES_CLSCREENEFFECT_H

/* clScreenEffect (RTTI "clScreenEffect", a teSingleton<clScreenEffect>): the
 * screen transitions (fade, iris, shake, flash, quad, roulette). Defined in
 * clScreenEffect.cpp; teSingleton<clScreenEffect>::ms_instance is the instance. */
#include "game/TransitionEffectPrivate.h"

extern "C" {
void __ct__10clNormal3DFPCcUc(void *, const char *, int);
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
#include "game/types/GXStateSaver.h"
typedef TransitionModelOwnerT<TransitionModelInit> TransitionModelOwner;
struct TransitionRouletteInit {
    TransitionModelOwner holder;
    float remaining, speed, fade;
    int phase;
    float elapsed;
    unsigned char active;
    TransitionRouletteInit() {
        holder.object->SetJObjFlagsAll(0x200);
        holder.object->SetEnabled(1);
        remaining = 0.0f;
    }

    void DrawCarAndQuad(float fade, float angle);

    void Draw();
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
    GXStateSaver renderState;
    clScreenEffect();
    virtual ~clScreenEffect();
    static clScreenEffect *Create();
    int Start(float duration, int mode);
    int SetQuadColor(int mode, float r, float g, float b, float alpha);
    void RenderPass(int pass);
    void Tick();
};
class clScreenEffect;

#endif
