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
extern "C" {
extern C8Input *g_pInputState;
extern int g_cupId,g_longRoundFlag,g_reverseRoundFlag;
extern const float lbl_806D9EB8,lbl_806D9EA8,lbl_806D9EBC;
extern const float lbl_806D9EC0,lbl_806D9EC4,lbl_806D9EC8,lbl_806D9ECC,lbl_806D9ED0;
void Sprite_CreateWithParams(C8ParamSprite *,int,int,float,float,float,float,float,float);
void SetSyncTarget(int);
void SetupBgSprites(int);
const char *Item_GetLocalizedName(int);
const char *Item_GetLocalizedAsset(int,int);

short *SpriteAnim_FindParam(Sprite *,int);
void Sprite_SetAnimParam(Sprite *,short,short);
float TaRecord_GetTime_Current(int);
int Time_GetClockDigit(int,float);
void SpriteAnim_Preload(Sprite *);
void SpritePairOwner_SetFrontPos(SpritePairOwner *,float,float);
void SpritePairOwner_SetFrontHandlePos(SpritePairOwner *,float,float);
float Course_GetRecordCursorX(int,int);
void InitRumbleController(int);
}
inline C8Input *C8GetInput() { return SINGLETON_INSTANCE(g_pInputState); }
inline C8ParamSprite::C8ParamSprite(int resource,int mode) {
    float pos=lbl_806D9EB8;
    float scale=lbl_806D9EA8;
    float alpha=lbl_806D9EBC;
    Sprite_CreateWithParams(this,resource,mode,pos,pos,scale,scale,alpha,alpha);
}
inline C8SpriteBox::C8SpriteBox() {
    enabled=0; mode=0; timer=0;
    sprite=new C8ParamSprite(0x9E,1);
}
#endif
