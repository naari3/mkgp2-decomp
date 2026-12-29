/* 0x800AB17C..0x800AB958: the speedometer of the race HUD: the panel,
 * the unit ("KM" or "MPH", by the operator's speed setting, g_tachUnit) and
 * the speed's digits. */
#include "game/Tachometer.h"
#include "game/clGame.h"
#include "game/GameIds.h"
#include "game/types/BackupData.h"
#include "game/types/ResCtrl.h"
#include "game/SpriteHandle.h"

/* .sdata: the most speed shown, and the sprites' scale. */
float g_tachometer_maxDisplaySpeed = 1.0f;
float g_tachometer_scale = 1.0f;

unsigned char g_tachometer_isInitialized;
unsigned char g_tachUnit; /* 1: km/h, 0: mph (Backup speedKmh) */
int g_tachometer_ccOffset;
unsigned int g_tachometer_coinTier;
unsigned int g_tachometer_coinCount;
float g_tachometer_offsetX;
float g_tachometer_offsetY;
float g_tachometer_displaySpeed;
float g_tachometer_slideX;
/* The sprites in g_tachSprites. */
enum TachSprite { TACHSPR_UNIT, TACHSPR_PANEL, TACHSPR_ONES, TACHSPR_TENS, TACHSPR_HUNDREDS, TACHSPR_COUNT };
unsigned int g_tachSprites[TACHSPR_COUNT + 1];

struct TachGlyphPos { int id; float x; float y; };
/* Rows of g_tachGlyphRes. The others belong to a meter that nothing draws:
 * a small bar (1), the meter's segments (3 .. 26) and a seven-segment digit
 * (27). */
enum TachGlyph {
    TACHGLYPH_PANEL = 0,
    TACHGLYPH_UNIT = 2,     /* "MPH" / "KM" */
    TACHGLYPH_DIGIT_0 = 28, /* digit n is + n */
    TACHGLYPH_COUNT = 38
};
/* The speedometer's sprite resources by [glyph][g_tachUnit]. */
int g_tachGlyphRes[TACHGLYPH_COUNT][2] = {
    {0xbcb, 0xbcb},
    {0x9f0, 0x9ca},
    {0xbba, 0xb68},
    {0x9f2, 0x9cc},
    {0x9f3, 0x9cd},
    {0x9f4, 0x9ce},
    {0x9f5, 0x9cf},
    {0x9f6, 0x9d0},
    {0x9f7, 0x9d1},
    {0x9f8, 0x9d2},
    {0x9f9, 0x9d3},
    {0x9fa, 0x9d4},
    {0x9fb, 0x9d5},
    {0x9fc, 0x9d6},
    {0x9fd, 0x9d7},
    {0x9fe, 0x9d8},
    {0x9ff, 0x9d9},
    {0xa00, 0x9da},
    {0xa01, 0x9db},
    {0xa02, 0x9dc},
    {0xa03, 0x9dd},
    {0xa04, 0x9de},
    {0xa05, 0x9df},
    {0xa06, 0x9e0},
    {0xa07, 0x9e1},
    {0xa08, 0x9e2},
    {0xa09, 0x9e3},
    {0xa0a, 0x9e4},
    {0xbb0, 0xb5e},
    {0xbb1, 0xb5f},
    {0xbb2, 0xb60},
    {0xbb3, 0xb61},
    {0xbb4, 0xb62},
    {0xbb5, 0xb63},
    {0xbb6, 0xb64},
    {0xbb7, 0xb65},
    {0xbb8, 0xb66},
    {0xbb9, 0xb67},
};
static TachGlyphPos s_tachPos[40] = {
    { 27, 530.0f, 443.0f },
    { 27, 553.0f, 443.0f },
    { 27, 576.0f, 443.0f },
    { 1, 573.0f, 381.0f },
    { 1, 579.0f, 381.0f },
    { 1, 585.0f, 381.0f },
    { 1, 591.0f, 381.0f },
    { 1, 597.0f, 381.0f },
    { 1, 603.0f, 381.0f },
    { 1, 609.0f, 381.0f },
    { 1, 615.0f, 381.0f },
    { 1, 621.0f, 381.0f },
    { 3, 480.0f, 457.0f },
    { 4, 480.0f, 450.0f },
    { 5, 482.0f, 443.0f },
    { 6, 483.0f, 435.0f },
    { 7, 486.0f, 429.0f },
    { 8, 489.0f, 423.0f },
    { 9, 493.0f, 417.0f },
    { 10, 498.0f, 412.0f },
    { 11, 502.0f, 407.0f },
    { 12, 508.0f, 402.0f },
    { 13, 513.0f, 398.0f },
    { 14, 519.0f, 395.0f },
    { 15, 525.0f, 392.0f },
    { 16, 532.0f, 389.0f },
    { 17, 538.0f, 387.0f },
    { 18, 545.0f, 386.0f },
    { 19, 551.0f, 385.0f },
    { 20, 559.0f, 384.0f },
    { 21, 566.0f, 384.0f },
    { 22, 573.0f, 383.0f },
    { 23, 579.0f, 383.0f },
    { 24, 585.0f, 383.0f },
    { 25, 591.0f, 383.0f },
    { 26, 597.0f, 383.0f },
    { 26, 603.0f, 383.0f },
    { 26, 609.0f, 383.0f },
    { 26, 615.0f, 383.0f },
    { 26, 621.0f, 383.0f }
};
static int s_tachGlyph[10] = { 28, 29, 30, 31, 32, 33, 34, 35, 36, 37 };

/* Defined below. */
float Tach_GetDigitSpeed();
void Tach_PlaceFrame();

/* The three ResCtrl locals have an empty inline dtor (__dt__7ResCtrlFv),
 * which gives the extab its destroy-local actions. */
extern "C" int Tachometer_Init()
{
    if (g_tachometer_isInitialized == 1) {
        return 0;
    }
    g_tachometer_isInitialized = 1;
    g_tachUnit = g_backupData.options.speedKmh;
    g_tachometer_ccOffset = (g_ccClass == CCCLASS_50) ? 0 : 6;
    g_tachometer_coinTier = 0;
    g_tachometer_coinCount = 0;
    g_tachometer_offsetX = 0.0f;
    g_tachometer_offsetY = 0.0f;
    g_tachometer_maxDisplaySpeed = 200.0f;
    g_tachometer_displaySpeed = 0.0f;
    g_tachometer_slideX = 0.0f;
    g_tachometer_scale = 1.0f;
    Tachometer_UpdateDisplaySpeed(0.0f, -1.0f);
    PreloadResource(g_tachGlyphRes[TACHGLYPH_PANEL][g_tachUnit]);
    int *unit = g_tachGlyphRes[TACHGLYPH_UNIT];
    PreloadResource(unit[g_tachUnit]);
    int *digit = g_tachGlyphRes[TACHGLYPH_DIGIT_0];
    PreloadResource(digit[g_tachUnit]);
    {
        ResCtrl rc;
        rc.resId = g_tachGlyphRes[TACHGLYPH_PANEL][g_tachUnit];
        g_tachSprites[TACHSPR_PANEL] = (unsigned int)rc.CreateHandle(4);
    }
    {
        ResCtrl rc;
        rc.resId = unit[g_tachUnit];
        g_tachSprites[TACHSPR_UNIT] = (unsigned int)rc.CreateHandle(4);
    }
    {
        ResCtrl rc;
        rc.resId = digit[g_tachUnit];
        for (int i = TACHSPR_ONES; i < TACHSPR_COUNT; i++) {
            g_tachSprites[i] = (unsigned int)rc.CreateHandle(4);
        }
    }
    for (int i = 0; i < TACHSPR_COUNT; i++) {
        SpriteHandle_SetActiveFlag(g_tachSprites[i], 0);
        SpriteHandle_RecomputeCull(g_tachSprites[i]);
    }
    return 1;
}

int Tachometer_Destroy() {
    if (!g_tachometer_isInitialized) {
        return 0;
    }
    for (int i = 0; i < TACHSPR_COUNT; i++) {
        SpriteHandle_Destroy(g_tachSprites[i]);
    }
    ReleaseResource(g_tachGlyphRes[TACHGLYPH_PANEL][g_tachUnit]);
    ReleaseResource(g_tachGlyphRes[TACHGLYPH_UNIT][g_tachUnit]);
    ReleaseResource(g_tachGlyphRes[TACHGLYPH_DIGIT_0][g_tachUnit]);
    g_tachometer_isInitialized = 0;
    return 1;
}

static int Tach_GlyphRes(int glyph) {
    if (glyph < 0 || glyph >= TACHGLYPH_COUNT) {
        return 0;
    }
    return g_tachGlyphRes[glyph][g_tachUnit];
}

/* The speed's three digits, the unit and the panel, placed and scaled (not in VS). */
int Tachometer_RenderDigits() {
    float onesY;
    float onesX;
    float tensX;
    float hundredsX;

    if (!g_tachometer_isInitialized) {
        return 0;
    }
    if (g_gameMode != GAMEMODE_VS) {
        int speed = Tach_GetDigitSpeed();

        onesX = g_tachometer_offsetX + s_tachPos[2].x - g_tachometer_slideX;
        onesY = g_tachometer_offsetY + s_tachPos[2].y;
        SpriteLayer_SetResource(g_tachSprites[TACHSPR_ONES], Tach_GlyphRes(s_tachGlyph[speed % 10]));
        SpriteHandle_SetPos(g_tachSprites[TACHSPR_ONES], onesX, onesY);
        SpriteHandle_SetActiveFlag(g_tachSprites[TACHSPR_ONES], 1);

        tensX = g_tachometer_offsetX + s_tachPos[1].x - g_tachometer_slideX;
        float tensY = g_tachometer_offsetY + s_tachPos[1].y;
        SpriteLayer_SetResource(g_tachSprites[TACHSPR_TENS], Tach_GlyphRes(s_tachGlyph[speed / 10 % 10]));
        SpriteHandle_SetPos(g_tachSprites[TACHSPR_TENS], tensX, tensY);
        SpriteHandle_SetActiveFlag(g_tachSprites[TACHSPR_TENS], 1);

        hundredsX = g_tachometer_offsetX + s_tachPos[0].x - g_tachometer_slideX;
        float hundredsY = g_tachometer_offsetY + s_tachPos[0].y;
        SpriteLayer_SetResource(g_tachSprites[TACHSPR_HUNDREDS], Tach_GlyphRes(s_tachGlyph[speed / 100 % 10]));
        SpriteHandle_SetPos(g_tachSprites[TACHSPR_HUNDREDS], hundredsX, hundredsY);
        SpriteHandle_SetActiveFlag(g_tachSprites[TACHSPR_HUNDREDS], 1);

        Tach_PlaceFrame();
        for (int i = 0; i < TACHSPR_COUNT; i++) {
            SpriteHandle_SetScale(g_tachSprites[i], g_tachometer_scale, g_tachometer_scale);
            SpriteHandle_RecomputeCull(g_tachSprites[i]);
        }
    }
    return 1;
}

/* Written with more than 30 statements, so that Tachometer_Init calls it
 * (docs/thread_tips.md, "the 30 statement rule"). */
int Tachometer_UpdateDisplaySpeed(float speed, float maxSpeed) {
    int coins;
    if (!g_tachometer_isInitialized) {
        return 0;
    }
    float step = (1.08f * maxSpeed - maxSpeed) / 15.0f;
    if ((int)g_tachometer_coinCount > 15) {
        coins = 15;
    } else {
        coins = g_tachometer_coinCount;
    }
    float display = speed;
    display += step * coins;
    if (maxSpeed > 0.0f && g_tachometer_isInitialized) {
        if ((int)g_tachometer_coinCount > 15) {
            coins = 15;
        } else {
            coins = g_tachometer_coinCount;
        }
        float newMax = maxSpeed;
        newMax += step * coins;
        if (newMax > 0.0f) {
            g_tachometer_maxDisplaySpeed = newMax;
        }
    }
    if (speed <= 0.0f) {
        g_tachometer_displaySpeed = 0.0f;
    } else if (display <= 0.0f) {
        g_tachometer_displaySpeed = 0.0f;
    } else if (display >= g_tachometer_maxDisplaySpeed) {
        display = g_tachometer_maxDisplaySpeed;
        g_tachometer_displaySpeed = display;
    } else {
        g_tachometer_displaySpeed = display;
    }
    return 1;
}

/* The unit and the panel. */
void Tach_PlaceFrame() {
    SpriteHandle_SetPos(g_tachSprites[TACHSPR_UNIT], 612.0f + g_tachometer_offsetX - g_tachometer_slideX,
                        443.0f + g_tachometer_offsetY);
    SpriteHandle_SetActiveFlag(g_tachSprites[TACHSPR_UNIT], 1);
    SpriteHandle_SetPos(g_tachSprites[TACHSPR_PANEL], 559.0f + g_tachometer_offsetX - g_tachometer_slideX,
                        427.0f + g_tachometer_offsetY);
    SpriteHandle_SetActiveFlag(g_tachSprites[TACHSPR_PANEL], 1);
}

/* Two steps of Tachometer_RenderDigits as ordinary functions, which it
 * expands; the linker drops their own copies. They stand in front of
 * Tachometer_UpdateDisplaySpeed: the pool starts with their constants. */
/* The number to show: half the display speed, scaled down first unless the
 * unit is raw speed. */
float Tach_GetDigitSpeed() {
    if (g_tachUnit == 1) {
        return g_tachometer_displaySpeed / 2.0f;
    }
    return g_tachometer_displaySpeed / 1.6f / 2.0f;
}

/* The coin count and its tier: 0 for none, 1 below 5, 2 below 10, else 3. */
int Tachometer_SetCoinCount(int count) {
    if (!g_tachometer_isInitialized) {
        return 0;
    }
    g_tachometer_coinCount = count;
    if (count <= 0) {
        g_tachometer_coinTier = 0;
    } else if (count < 5) {
        g_tachometer_coinTier = 1;
    } else if (count < 10) {
        g_tachometer_coinTier = 2;
    } else {
        g_tachometer_coinTier = 3;
    }
    return 1;
}

int Tachometer_SetSlideX(float value) {
    if (!g_tachometer_isInitialized) {
        return 0;
    }
    g_tachometer_slideX = value;
    return 1;
}

/* The scale of all five sprites; clCoinDisp passes its counter zoom so the
 * meter pops with the coin count. */
int Tachometer_SetScale(float value) {
    if (!g_tachometer_isInitialized) {
        return 0;
    }
    g_tachometer_scale = value;
    return 1;
}
