#ifndef HUD_SPRITE2454_PRIVATE_H
#define HUD_SPRITE2454_PRIVATE_H
#include "game/FlowScene.h"
struct HudTween {
    virtual ~HudTween();
    short limit, frame;
};
struct HudByteTween {
    virtual ~HudByteTween();
    short limit, frame;
};
struct HudSprite2454 {
    void *__vt__9clCGameKP;
    int layer;
    float x, y, scale;
    HudTween *size, *rotation;
    HudByteTween *color;
};
struct HudSprite2457 {
    void *__vt__9clCGameKP;
    unsigned char visible;
    char pad[3];
    float x,y;
};
extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *, int);
void ResCtrl_Clear(ResCtrl *);
void ReleaseResource(int);
float Tween_GetValue(HudTween *);
int TweenI_GetValue(HudByteTween *);
#include "game/types/tween_set_order.h"
void Tween_Set(HudTween *, int, float, float);
void TweenI_Set(HudByteTween *, int, int, int);
void MemoryManager_TimedFree(void *);
extern float lbl_806DBE90, lbl_806DBE64, lbl_806DBED8;
}
inline void HudTweenTick(HudTween *t) {
    t->frame++;
    short limit=t->limit;
    if (t->frame >= limit) t->frame=limit;
}
inline void HudTweenTick(HudByteTween *t) {
    t->frame++;
    short limit=t->limit;
    if(t->frame>=limit) t->frame=limit;
}
#endif
