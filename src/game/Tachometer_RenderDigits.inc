#include "game/GameIds.h"
/* Tachometer_RenderDigits @ 0x800AB324 (0x398 bytes). */
/* --- function index (1 fns, .text 0x800AB324..0x800AB6BC) ---
 * [  0] 0x800AB324 size:0x398   global Tachometer_RenderDigits
 */


static inline int Tach_GlyphRes(int glyph) {
    if (glyph < 0 || glyph >= 38) {
        return 0;
    }
    return g_tachGlyphRes[glyph][g_tachUnit];
}

#pragma exceptions on
int Tachometer_RenderDigits(void) {
    int speed;
    int i;
    float y1;
    float x1;
    float x2;
    float y2;
    float x3;
    float y3;

    if (!g_tachometer_isInitialized) {
        return 0;
    }
    if (g_gameMode != GAMEMODE_VS) {
        speed = Tach_GetDigitSpeed();

        x1 = g_tachometer_offsetX + s_tachPos[2].x - g_tachometer_slideX;
        y1 = g_tachometer_offsetY + s_tachPos[2].y;
        SpriteLayer_SetResource(g_tachSprites[2], Tach_GlyphRes(s_tachGlyph[speed % 10]));
        SpriteHandle_SetPos(g_tachSprites[2], x1, y1);
        SpriteHandle_SetActiveFlag(g_tachSprites[2], 1);

        x2 = g_tachometer_offsetX + s_tachPos[1].x - g_tachometer_slideX;
        y2 = g_tachometer_offsetY + s_tachPos[1].y;
        SpriteLayer_SetResource(g_tachSprites[3], Tach_GlyphRes(s_tachGlyph[speed / 10 % 10]));
        SpriteHandle_SetPos(g_tachSprites[3], x2, y2);
        SpriteHandle_SetActiveFlag(g_tachSprites[3], 1);

        x3 = g_tachometer_offsetX + s_tachPos[0].x - g_tachometer_slideX;
        y3 = g_tachometer_offsetY + s_tachPos[0].y;
        SpriteLayer_SetResource(g_tachSprites[4], Tach_GlyphRes(s_tachGlyph[speed / 100 % 10]));
        SpriteHandle_SetPos(g_tachSprites[4], x3, y3);
        SpriteHandle_SetActiveFlag(g_tachSprites[4], 1);

        Tach_PlaceFrame();
        for (i = 0; i < 5; i++) {
            SpriteHandle_SetScale(g_tachSprites[i], g_tachometer_maxSpeedRef, g_tachometer_maxSpeedRef);
            SpriteHandle_RecomputeCull(g_tachSprites[i]);
        }
    }
    return 1;
}
#pragma exceptions reset
