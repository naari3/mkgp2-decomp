#ifndef GAME_FLOWKARTDRAW_PRIVATE_H
#define GAME_FLOWKARTDRAW_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/FlowScene.h"
inline TextManager::~TextManager() {}
#include "game/types/KartInfoPanel.h"
extern "C" {
extern const KartInfoEntry g_kartInfoPanelEntries[];
void *TextRenderer_GetInstance();
void TextRenderer_Draw(void *,TextManager *,int);
}
#endif
