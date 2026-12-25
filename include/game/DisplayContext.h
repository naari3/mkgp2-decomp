#ifndef GAME_DISPLAYCONTEXT_H
#define GAME_DISPLAYCONTEXT_H

#include "game/types/DisplayContext.h"

/* The debug text console's functions (DisplayContext.c). */
#ifdef __cplusplus
extern "C" {
#endif
void DrawText(DisplayContext *ctx, int x, int y, int color, float scale, const char *fmt, ...);
void DisplayContext_Flush(DisplayContext *self);
/* The shared console that the boot check, the card creation screens and
 * clLiveTest allocate on first use (.sbss, DisplayContext.c). */
extern DisplayContext *g_displayContext;
#ifdef __cplusplus
}
#endif

#endif /* GAME_DISPLAYCONTEXT_H */
