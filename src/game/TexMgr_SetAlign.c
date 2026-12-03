#include "game/types/TextManager.h"

/* 0 left, 1 centre, 2 right; anything else is left. */
void TexMgr_SetAlign(TextManager *text, int align) {
    if (align < 1 || align > 2) {
        text->align = 0;
        return;
    }
    text->align = align;
}

/* 1 draws at text->z (TexMgr_SetPosZ); anything else is 0. */
void TexMgr_SetMode(TextManager *text, int mode) {
    if (mode != 0 && mode != 1) {
        text->mode = 0;
        return;
    }
    text->mode = mode;
}
