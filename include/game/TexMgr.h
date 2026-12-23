#ifndef GAME_TEXMGR_H
#define GAME_TEXMGR_H

/* The TextManager setters (game/TextRenderer_Draw.cpp) with the class as
 * their parameter, and game/TextRenderer.h the renderer's two. Units that
 * still declare them with void * cannot include these; move them here as
 * they are touched. */
#include "game/types/TextManager.h"

extern "C" {
void TexMgr_SetTexture(TextManager *tm, const char *fmt, ...);
void TexMgr_SetPos(TextManager *tm, float x, float y);
void TexMgr_SetScale(TextManager *tm, float sx, float sy);
void TexMgr_SetAngle(TextManager *tm, float angle);
void TexMgr_SetAlign(TextManager *tm, int mode);
void TexMgr_ApplyAlign(TextManager *tm);
}

#endif /* GAME_TEXMGR_H */
