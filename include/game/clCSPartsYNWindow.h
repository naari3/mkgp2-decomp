#ifndef GAME_CLCSPARTSYNWINDOW_H
#define GAME_CLCSPARTSYNWINDOW_H

/* game/clCSPartsYNWindow.cpp: the yes/no window of the next-race screens.
 * The class is game/types/clCSPartsYNWindow.h; callers pass the window as
 * void *. clCSPartsYNWindow_TickTimer is declared the way its caller
 * reads it, testing only the low byte; the definition returns int, so
 * clCSPartsYNWindow.cpp does not include this header. */

#ifdef __cplusplus
extern "C" {
#endif

void clCSPartsYNWindow_DrawText(void *self, int idx, const char *fmt, float x,
                                float y, float sx, float sy, float c0,
                                float c1, float c2, float c3, ...);
void clCSPartsYNWindow_DrawSprite(void *self, int idx, int a, int b, float x,
                                  float y, float sx, float sy, float c0,
                                  float c1, float c2, float c3);
int clCSPartsYNWindow_GetCursor(void *self);
void clCSPartsYNWindow_SetCursor(void *self, int idx);
void clCSPartsYNWindow_StartSlotAnim(void *self, int idx);
unsigned char clCSPartsYNWindow_TickTimer(void *self);
void clCSPartsYNWindow_SetTimer(void *self, int v);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCSPARTSYNWINDOW_H */
