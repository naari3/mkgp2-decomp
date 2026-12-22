/* clRnkDisp: deferred definitions follow reverse target address order. */
#include "game/FlowScene.h"
#include "game/types/clCDispInterface.h"
extern "C" {
extern int g_countdownPhase;
#include "game/types/tween_set_order.h"
void Tween_Set(clFloatCounter *,int,float,float);
float Tween_GetValue(clFloatCounter *);
int TweenI_GetValue(clIntCounter *);
void TweenI_Set(clIntCounter *,int,int,int);
void ReleaseResource(int);
void SpriteHandle_SetActiveFlag(int,int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_SetCornerAlpha(int,unsigned char);
void SpriteLayer_SetResource(int,int);
void SpriteHandle_SetPos(int,float,float);
void SpriteHandle_SetScale(int,float,float);
void SpriteHandle_SetRot(int,float);

int SpriteHandle_CreateDefault(ResCtrl *, int);
void SpriteHandle_Destroy(int);
}
#include "game/types/clRnkDisp.h"
#include "game/SpriteHandle.h"
/* Where the rank sits on screen. */
static const float sRankPos[2] = { 582.5f, 58.5f };

clRnkDisp::clRnkDisp(int layer_)
    : layer(layer_), state(-1), position(0), offset((-220.0f)), countdown(0),
      fade(new clFloatCounter(0.0f)), scale(new clFloatCounter(0.0f)),
      rotation(new clFloatCounter(0.0f)), alpha(new clIntCounter) {
    PreloadResource(0xB23);
    fade.p->Set((-220.0f), 0.0f, 7);
    scale.p->Set(1.0f, 1.0f, 1);
    rotation.p->Set(0.0f, 0.0f, 1);
    alpha.p->Set(0, 0, 1);
    ResCtrl res;
    res.resId = 0xB23;
    sprites[0] = SpriteHandle_CreateDefault(&res, layer);
    res.mode = 3;
    sprites[1] = SpriteHandle_CreateDefault(&res, layer);
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}
clRnkDisp::~clRnkDisp() {
    for (int i = 0; i < 2; ++i) SpriteHandle_Destroy(sprites[i]);
}
extern "C" clRnkDisp *clRnkDisp_Create(int layer) {
    return new clRnkDisp(layer);
}
void clRnkDisp::SetPosition(int newPosition) {
    int p = newPosition;
    if (p >= 8) {
        p = 7;
    }
    if (p < 0) {
        p = 0;
    }
    if (position != p) {
        Tween_Set(scale.p, 4, 1.0f, 1.2f);
    }
    position = p;
}
void clRnkDisp::Update() {
    switch(state) {
    case -1: if(g_countdownPhase<4) state=0; return;
    case 0:
        offset=Tween_GetValue(fade.p);
        fade.p->Step();
        if(fade.p->Done()) { offset=0.0f; state=1; }
        break;
    case 1:
        if(g_countdownPhase<=2) { Tween_Set(scale.p,4,1.0f,1.2f); state=2; }
        break;
    case 2:
        if(scale.p->Done() && 1.0f==Tween_GetValue(scale.p)) state=3;
        break;
    case 7:
        if(--countdown==0) { state=3; TweenI_Set(alpha.p,0,255,2); }
        break;
    case 4:
        if(scale.p->Done()) {
            state=5;
            Tween_Set(scale.p,15,1.5f,0.95f);
            Tween_Set(rotation.p,1,0.0f,0.0f);
        }
        break;
    case 5:
        if(scale.p->Done()) { state=6; Tween_Set(fade.p,5,0.95f,0.1f); }
        break;
    case 6:
        if(scale.p->Done()) {
            state=8;
            ReleaseResource(0xB23);
            for(int i=0;i<2;i++) { SpriteHandle_SetActiveFlag(sprites[i],0); SpriteHandle_RecomputeCull(sprites[i]); }
            return;
        }
        break;
    case 8: return;
    default: return;
    case 3: break;
    }
    if(id>0) {
        id--;
        if(id<=0) {
            id=0; state=4;
            Tween_Set(scale.p,15,1.0f,1.5f);
            Tween_Set(rotation.p,15,0.0f,6.2744584f);
        }
    }
    int resource;
    int active=0;
    resource=position+0xB23;
    if(resource) {
        SpriteHandle_SetCornerAlpha(sprites[1],(unsigned char)TweenI_GetValue(alpha.p));
        float x=sRankPos[0]-offset;
        float y=sRankPos[1];
        active=1;
        float rotationValue=Tween_GetValue(rotation.p);
        float scaleValue=Tween_GetValue(scale.p);
        for(int i=0;i<2;i++) {
            SpriteLayer_SetResource(sprites[i],resource);
            SpriteHandle_SetPos(sprites[i],x,y);
            SpriteHandle_SetScale(sprites[i],scaleValue,scaleValue);
            SpriteHandle_SetRot(sprites[i],rotationValue);
        }
    }
    for(int i=0;i<2;i++) { SpriteHandle_SetActiveFlag(sprites[i],active); SpriteHandle_RecomputeCull(sprites[i]); }
    scale.p->Step(); rotation.p->Step();
    if(scale.p->Done()) {
        float value=Tween_GetValue(scale.p);
        if(1.2f==value) Tween_Set(scale.p,4,1.2f,1.0f);
        else if(1.0f==value) Tween_Set(scale.p,1,1.0f,1.0f);
    }
    alpha.p->Step();
    if(alpha.p->Done()) {
        unsigned char value=(unsigned char)TweenI_GetValue(alpha.p);
        if(value==255) TweenI_Set(alpha.p,255,0,2);
        else if(value==0) TweenI_Set(alpha.p,0,0,1);
    }
}

void clRnkDisp::Draw() { if (state == 8) return; }
void clRnkDisp::Finish() { if (state < 4) id = 1; }
