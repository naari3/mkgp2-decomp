#ifndef GAME_TYPES_CLSCREENEFFECT_H
#define GAME_TYPES_CLSCREENEFFECT_H
#include <memory>
#include "game/clNormal3D.h"
#include "game/types/HSD_JObj.h"
#include "game/TransitionEffectMembers.h"
#include "game/types/GXStateSaver.h"
#include "game/types/teSingleton.h"

/* clScreenEffect (RTTI "clScreenEffect", a teSingleton<clScreenEffect>): the
 * screen transitions (fade, iris, shake, flash, quad, roulette). Defined in
 * clScreenEffect.cpp; teSingleton<clScreenEffect>::ms_instance is the instance. */
struct TransitionFade {
    float remaining, delay;
    unsigned char Tick();
};
struct TransitionIris {
    unsigned char opening; /* 0 while the iris closes, 1 once it opens again */
    float remaining, radius, step;
    unsigned int unused, alpha;
    unsigned char Tick();
};
struct TransitionFlash {
    float remaining;
    unsigned char active;
    float r, g, b, alpha;
    unsigned char Tick();
};
struct TransitionQuad { unsigned char active; float r, g, b, alpha; };

/* The owned types derive from the plain ones above
 * (tried 12-28 and 12-29: one class each with the constructor in it, with
 * or without its empty destructor, and RenderPass reading the members
 * through the auto_ptr instead of a local, in every combination; RenderPass
 * then loses the registers its base pointers have). The shake and the
 * roulette have no plain part. */
struct TransitionFadeInit : TransitionFade {
    TransitionFadeInit() { delay = 0.0f; remaining = 0.0f; }
    ~TransitionFadeInit() {}
};
struct TransitionIrisInit : TransitionIris {
    TransitionIrisInit() { remaining = 0.0f; step = 0.0f; opening = 1; }
    ~TransitionIrisInit() {}
};
struct TransitionShake {
    float remaining;
    TransitionShake() { remaining = 0.0f; }
    ~TransitionShake() {}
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
struct TransitionRoulette {
    std::auto_ptr<clNormal3D> model;
    float remaining, speed, fade;
    int phase;
    float elapsed;
    unsigned char active;
    TransitionRoulette() : model(new clNormal3D("warp.dat", 1)) {
        model->SetJObjFlagsAll(JOBJ_BILLBOARD);
        model->SetEnabled(1);
        remaining = 0.0f;
    }
    ~TransitionRoulette() {}

    unsigned char Tick();
    void DrawCarAndQuad(float fade, float angle);

    void Draw();
};
class clScreenEffect : public teSingleton<clScreenEffect> {
public:
    std::auto_ptr<TransitionFadeInit> fade;
    std::auto_ptr<TransitionIrisInit> iris;
    std::auto_ptr<TransitionShake> shake;
    std::auto_ptr<TransitionFlashInit> flash;
    std::auto_ptr<TransitionQuadInit> quad;
    std::auto_ptr<TransitionRoulette> roulette;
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

#endif
