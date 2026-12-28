#ifndef GAME_FLOWPANELLAYOUT_PRIVATE_H
#define GAME_FLOWPANELLAYOUT_PRIVATE_H
struct TextManager;
#include "game/types/FlowPanelOffset.h"
#include "game/TextRenderer_Draw.h"
static inline FlowPanelOffset operator+(const FlowPanelOffset &a, const FlowPanelOffset &b) {
    FlowPanelOffset r; r.x = a.x + b.x; r.y = a.y + b.y; return r;
}
#include "game/types/FlowPanel.h"
#include "game/types/Sprite.h"
#include "game/types/ResCtrl.h"
static inline void PanelSetSpritePos(Sprite *s, const FlowPanelOffset &p) { s->x=p.x; s->y=p.y; }
static inline void PanelShowIconAt(ResCtrl *icon, const FlowPanelOffset &p) { icon->flag=1; icon->x=p.x; icon->y=p.y; icon->z=1.0f; }
extern "C" {
extern const FlowPanelOffset g_flowPanelOffsets[];
}
static inline void PanelPlaceText(TextManager *t, const FlowPanelOffset &p) { t->SetPos(p.x,p.y); }
static inline FlowPanelOffset PanelOffsetAt(float x,float y,const FlowPanelOffset &b) { FlowPanelOffset r; r.x=x+b.x; r.y=y+b.y; return r; }

#endif
