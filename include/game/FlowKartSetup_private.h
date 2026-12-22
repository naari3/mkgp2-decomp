#ifndef GAME_FLOWKARTSETUP_PRIVATE_H
#define GAME_FLOWKARTSETUP_PRIVATE_H
#include "game/FlowScene.h"
#include "game/FlowKartPosition_private.h"
extern "C" {
void *memcpy(void *,const void *,unsigned long);
void Sprite_SetupAnim(Sprite *,int,int,int);
void TexMgr_SetScale(TextManager *,float,float);
void ResCtrl_Clear(ResCtrl *);
void SpriteAnim_SetFlag(Sprite *,int);
void UiSE_PanelOpen();
}
static inline void FKShowIcon(ResCtrl *r,FKPosition p) { r->Show(p.x,p.y,1.0f); }
#endif
