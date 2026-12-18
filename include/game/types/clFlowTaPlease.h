#ifndef CLFLOWTAPLEASE_PRIVATE_H
#define CLFLOWTAPLEASE_PRIVATE_H
#include "game/CreditHud.h"
#include "game/FlowScene.h"
#include "game/types/clFlowProcess.h"
#include "game/singleton.h"
#include "game/types/SpritePairOwner.h"
struct C8PromptHolder {
    SpritePairOwner *p;
    C8PromptHolder(SpritePairOwner *q):p(q) {}
    ~C8PromptHolder() throw() { delete p; }
};
/* types/Sprite.h's layout, built through its own two-argument inline ctor
 * (Sprite_CreateWithParams with fixed position, scale and angle). */
struct C8ParamSprite {
    int field0,layer; float time,x,y,scaleX,scaleY,rot,alpha; char pad[0xC];
    C8ParamSprite(int,int); ~C8ParamSprite();
};
struct C8SpriteBox {
    C8ParamSprite *sprite;
    unsigned char enabled,mode; int timer;
    C8SpriteBox();
    ~C8SpriteBox() { delete sprite; }
};
struct C8BoxHolder {
    C8SpriteBox *p;
    C8BoxHolder(C8SpriteBox *q):p(q) {}
    ~C8BoxHolder() throw() { delete p; }
};
typedef TextManager C8Text;
typedef InputState C8Input;
struct clFlowTaPlease : clFlowProcess {
    int state,selection;
    Sprite *sprite;
    C8Text *text;
    C8Text *texts[3];
    short *params[4];
    unsigned char flag;
    C8PromptHolder prompt;
    C8BoxHolder box;
    virtual ~clFlowTaPlease();
    virtual int Update();
    virtual void Draw();
    clFlowTaPlease();
};
#endif
