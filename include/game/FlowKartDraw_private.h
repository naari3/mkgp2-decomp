#ifndef GAME_FLOWKARTDRAW_PRIVATE_H
#define GAME_FLOWKARTDRAW_PRIVATE_H
#include "game/FlowScene.h"
inline TextManager::~TextManager() {}
#include "game/types/KartInfoPanel.h"
extern "C" {
extern const KartInfoEntry g_kartInfoPanelEntries[];
extern const float lbl_806DA190,lbl_806DA194;
void SpriteAnim_Draw(void *);
void *TextRenderer_GetInstance();
void TextRenderer_Draw(void *,TextManager *,int);
}
#endif
