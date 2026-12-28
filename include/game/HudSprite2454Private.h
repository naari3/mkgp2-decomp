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
extern "C" {
#include "game/SpriteHandle.h"
#include "game/types/operator_new.h"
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
