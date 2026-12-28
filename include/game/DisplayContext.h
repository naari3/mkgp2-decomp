#ifndef GAME_DISPLAYCONTEXT_H
#define GAME_DISPLAYCONTEXT_H

#include "game/types/DisplayContext.h"

/* The debug text console's functions (DisplayContext.cpp). */
extern "C" {
void DrawText(DisplayContext *ctx, int x, int y, int color, float scale, const char *fmt, ...);
/* The shared console that the boot check, the card creation screens and
 * clLiveTest allocate on first use (.sbss, DisplayContext.cpp). */
extern DisplayContext *g_displayContext;
}

static inline void DisplayContext_Ensure() {
    if (g_displayContext == 0) {
        g_displayContext = new DisplayContext;
    }
}

#endif /* GAME_DISPLAYCONTEXT_H */
