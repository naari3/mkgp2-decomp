#ifndef GAME_TEXTRENDERER_H
#define GAME_TEXTRENDERER_H

/* The text renderer as the units that draw TextManager lines call it
 * (game/TextRenderer_Draw.cpp). See game/TexMgr.h. */
#include "game/types/TextManager.h"

extern "C" {
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, TextManager *tm, int layer);
}

#endif /* GAME_TEXTRENDERER_H */
