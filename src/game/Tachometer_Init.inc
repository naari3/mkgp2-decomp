#include "game/types/c_region.h"
#include "game/GameIds.h"
C_REGION_BEGIN
/* Tachometer_Init @ 0x800AB77C (size 0x1DC): C++ island. The three ResCtrl
 * locals have an empty inline dtor (__dt__7ResCtrlFv), which gives the extab
 * its destroy-local actions. */

extern void PreloadResource(int id);
#include "game/clGame.h"
extern int g_tachometer_ccOffset;
extern const float lbl_806D4E78;
extern const float lbl_806D4E7C;
extern const float lbl_806D4E80;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern const float lbl_806D4E68;
#define TACH_ZERO lbl_806D4E68

C_REGION_END
#pragma cplusplus on
extern "C" int SpriteHandle_CreateDefault(void *ctrl, int layer);

#include "game/types/ResCtrl.h"

#pragma exceptions on
extern "C" int Tachometer_Init(void)
{
    int i;
    int *needle;
    int *digit;

    if (g_tachometer_isInitialized == 1) {
        return 0;
    }
    g_tachometer_isInitialized = 1;
    g_tachUnit = g_backupData.speedKmh;
    g_tachometer_ccOffset = (g_ccClass == CCCLASS_50) ? 0 : 6;
    g_tachometer_coinTier = 0;
    g_tachometer_coinCount = 0;
    g_tachometer_offsetX = TACH_ZERO;
    g_tachometer_offsetY = TACH_ZERO;
    g_tachometer_maxDisplaySpeed = lbl_806D4E78;
    g_tachometer_displaySpeed = TACH_ZERO;
    g_tachometer_slideX = TACH_ZERO;
    g_tachometer_maxSpeedRef = lbl_806D4E7C;
    Tachometer_UpdateDisplaySpeed(TACH_ZERO, lbl_806D4E80);
    PreloadResource(g_tachGlyphRes[0][g_tachUnit]);
    needle = g_tachGlyphRes[2];
    PreloadResource(needle[g_tachUnit]);
    digit = g_tachGlyphRes[28];
    PreloadResource(digit[g_tachUnit]);
    {
        ResCtrl rc;
        rc.resId = g_tachGlyphRes[0][g_tachUnit];
        g_tachSprites[1] = (unsigned int)SpriteHandle_CreateDefault(&rc, 4);
    }
    {
        ResCtrl rc;
        rc.resId = needle[g_tachUnit];
        g_tachSprites[0] = (unsigned int)SpriteHandle_CreateDefault(&rc, 4);
    }
    {
        ResCtrl rc;
        rc.resId = digit[g_tachUnit];
        for (i = 2; i < 5; i++) {
            g_tachSprites[i] = (unsigned int)SpriteHandle_CreateDefault(&rc, 4);
        }
    }
    for (i = 0; i < 5; i++) {
        SpriteHandle_SetActiveFlag(g_tachSprites[i], 0);
        SpriteHandle_RecomputeCull(g_tachSprites[i]);
    }
    return 1;
}
#pragma exceptions reset
#pragma cplusplus reset
