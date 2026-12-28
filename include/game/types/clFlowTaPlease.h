#ifndef CLFLOWTAPLEASE_PRIVATE_H
#define CLFLOWTAPLEASE_PRIVATE_H
#include "game/CreditHud.h"
#include "game/FlowScene.h"
#include "game/types/clFlowProcess.h"
#include "game/singleton.h"
#include "game/types/SpritePairOwner.h"
/* types/Sprite.h's layout, built through its own two-argument inline ctor
 * (Sprite_CreateWithParams with fixed position, scale and angle). */
struct C8ParamSprite {
    int field0,layer; float time,x,y,scaleX,scaleY,rot,alpha; char pad[0xC];
    C8ParamSprite(int resource, int mode); ~C8ParamSprite();
};
struct C8SpriteBox {
    /* mode: the badge fades in, or fades out and turns off. */
    enum Fade { FADE_IN = 0, FADE_OUT = 1 };
    C8ParamSprite *sprite;
    unsigned char enabled,mode; int timer;
    C8SpriteBox();
    ~C8SpriteBox() { delete sprite; }
};
typedef TextManager C8Text;
struct clFlowTaPlease : clFlowProcess {
    int frames;         /* counts up; again from 0 once leaving */
    int selection;      /* the next FlowStep, -1 until chosen */
    Sprite *sprite;
    C8Text *text;
    C8Text *texts[3];
    short *params[4];
    unsigned char leaving;  /* fading to the race (after 240 frames, or the pedal after 120) */
    std::auto_ptr<SpritePairOwner> prompt;
    std::auto_ptr<C8SpriteBox> box;
    virtual ~clFlowTaPlease();
    virtual int Update();
    virtual void Draw();
    clFlowTaPlease();
    void SetTrackLabels(unsigned int round, int cup);
    void UpdateFade();
};
#endif
