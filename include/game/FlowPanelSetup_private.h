#ifndef GAME_FLOWPANELSETUP_PRIVATE_H
#define GAME_FLOWPANELSETUP_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/TextRenderer_Draw.h"
#include "game/FlowScene.h"
#include "game/FlowPanelLayout_private.h"
extern "C" {
void *memcpy(void *,const void *,unsigned long);
#include "game/SpriteHandle.h"
void UiSE_PanelOpen();
}
static inline void PanelShowIcon(ResCtrl *r, const FlowPanelOffset &p) { r->Show(p.x,p.y,1.0f); }
#endif
