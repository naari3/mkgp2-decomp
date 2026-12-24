#ifndef GAME_ITEMPANELDRAWPRIVATE_H
#define GAME_ITEMPANELDRAWPRIVATE_H
#include "game/FlowScene.h"
#include "game/types/clMrrItem.h"
#include "game/types/clMrrFace.h"
extern "C" {
extern const float g_itemPanelFacePartOffsets[12];
extern const float g_faceIconScaleX,g_faceIconScaleY;
void ResCtrl_Clear(ResCtrl *);
void SpriteHandle_DrawOnce(ResCtrl *, int);
void ItemPanel_DrawCaution(clMrrFace *,float,float,float);
int ItemUseStats_GetEquippedItemId(struct ItemUseStats *stats);
int KartMovement_GetCurrentItemId(KartDriver *);
}
inline void SetMarkPos(clFaceEffect *m,float px,float py) { m->x=px; m->y=py; }
inline void DrawPanelMark(clMrrFace *self,unsigned char enabled,float x,float y,float scale) {
    SetMarkPos(self->mark,x,y);
    self->mark->scale=scale;
    self->mark->Update(enabled);
}
inline unsigned char PanelSuppressed(KartDriver *k) {
    if ((k->itemBus->mask & 0x8000000000ULL)==0) return 0;
    return 1;
}
#endif
