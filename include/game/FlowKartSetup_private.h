#ifndef GAME_FLOWKARTSETUP_PRIVATE_H
#define GAME_FLOWKARTSETUP_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/TextRenderer_Draw.h"
#include "game/FlowScene.h"
#include "game/FlowKartPosition_private.h"
extern "C" {
void *memcpy(void *,const void *,unsigned long);
void ResCtrl_Clear(ResCtrl *);
void UiSE_PanelOpen();
}
static inline void FKShowIcon(ResCtrl *r, const FKPosition &p) { r->Show(p.x,p.y,1.0f); }
#endif
