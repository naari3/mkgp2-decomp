#ifndef GAME_TYPES_CLSCREENEFFECT_H
#define GAME_TYPES_CLSCREENEFFECT_H

/* clScreenEffect (RTTI "clScreenEffect", a teSingleton<clScreenEffect>): the
 * screen transitions (fade, iris, shake, flash, quad, roulette). Defined in
 * clScreenEffect.cpp; teSingleton<clScreenEffect>::ms_instance is the instance. */
#include "game/TransitionEffectPrivate.h"

extern "C++" {
#include <memory>
}

/* The owned types derive from the plain ones (tried 12-28: one class each
 * with the constructor in it; RenderPass then loses the registers its base
 * pointers have, 30 words). */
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
    unsigned char Tick();
};
struct TransitionFlashInit : TransitionFlash {
    TransitionFlashInit() { remaining = 0.0f; active = 0; }
    ~TransitionFlashInit() {}
};
struct TransitionQuadInit : TransitionQuad {
    TransitionQuadInit() { active = 0; }
    ~TransitionQuadInit() {}
};
#include "game/types/clNormal3D.h"
#include "game/TransitionEffectMembers.h"
#include "game/types/GXStateSaver.h"
struct TransitionRouletteInit {
    std::auto_ptr<clNormal3D> model;
    float remaining, speed, fade;
    int phase;
    float elapsed;
    unsigned char active;
    TransitionRouletteInit() : model(new clNormal3D("warp.dat", 1)) {
        model->SetJObjFlagsAll(0x200);
        model->SetEnabled(1);
        remaining = 0.0f;
    }
    ~TransitionRouletteInit() {}

    unsigned char Tick();
    void DrawCarAndQuad(float fade, float angle);

    void Draw();
};
#include "game/types/teSingleton.h"
class clScreenEffect;
class clScreenEffect : public teSingleton<clScreenEffect> {
public:
    std::auto_ptr<TransitionFadeInit> fade;
    std::auto_ptr<TransitionIrisInit> iris;
    std::auto_ptr<TransitionShakeInit> shake;
    std::auto_ptr<TransitionFlashInit> flash;
    std::auto_ptr<TransitionQuadInit> quad;
    std::auto_ptr<TransitionRouletteInit> roulette;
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
