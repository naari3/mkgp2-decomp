/*
 * 0x8014388C..0x80143F8C: clCSParts (the model-chain result part, its
 * forwarding virtuals and dtor) and clCSPartsResultRank, the rank badge on
 * the result screen. clCSPartsResultRank_Preload preloads the resources the badge can use.
 * Built with deferred inlining, so functions are emitted in reverse order,
 * and with -sym on: clCSParts's members are in the class body
 * and go to CSParts.h's .text after this file's.
 */
#include "game/DegToRad.h"
#include "game/GameIds.h"
#include "game/types/CSAnimKey.h"

#include "game/CSParts.h"

#include "game/clGame.h"
#include "game/types/RankSlot.h"
#include "game/CourseTables.h"
#include "game/types/clCSPartsResultRank.h"

static const CSAnimKey sRankKeys[6] = {
    { CSANIM_WAIT, 60, 0.0f, 0.0f, 0.0f, 0.0f, MTXDegToRad(90.0f), 0.0f, 0.0f, 0.0f, 1.0f },
    { CSANIM_TWEEN, 15, 320.0f, -111.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f },
    { CSANIM_TWEEN, 2, 320.0f, 110.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f },
    { CSANIM_TWEEN, 13, 320.0f, 126.0f, 1.25f, 0.65f, 0.0f, 0.2f, 0.2f, 0.2f, 1.0f },
    { CSANIM_TWEEN, 15, 320.0f, 107.0f, 0.98f, 1.09f, 0.0f, 0.8f, 0.8f, 0.8f, 1.0f },
    { CSANIM_HOLD, 0, 320.0f, 110.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey sTitleKeys[3] = {
    { CSANIM_WAIT, 37, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 320.0f, 130.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_HOLD, 0, 320.0f, 130.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey sTitleKeysB[4] = {
    { CSANIM_WAIT, 37, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 320.0f, 130.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 320.0f, 130.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_END, 0, 320.0f, 130.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey sCupKeys[3] = {
    { CSANIM_WAIT, 37, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 320.0f, 211.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_HOLD, 0, 320.0f, 211.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey sCupKeysB[4] = {
    { CSANIM_WAIT, 37, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 320.0f, 211.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 320.0f, 211.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_END, 0, 320.0f, 211.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey sPanelKeys[6] = {
    { CSANIM_WAIT, 25, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 12, 320.0f, 110.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 4, 320.0f, 117.5f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 6, 320.0f, 120.0f, 1.05f, 0.81f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 5, 320.0f, 108.0f, 0.92f, 1.03f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_HOLD, 0, 320.0f, 110.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey sPanelKeysB[6] = {
    { CSANIM_WAIT, 25, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 12, 320.0f, 110.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 4, 320.0f, 117.5f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 6, 320.0f, 120.0f, 1.05f, 0.81f, 0.0f, 1.0f, 1.0f, 1.0f, 0.73f },
    { CSANIM_TWEEN, 5, 320.0f, 108.0f, 0.92f, 1.03f, 0.0f, 1.0f, 1.0f, 1.0f, 0.33f },
    { CSANIM_END, 0, 320.0f, 110.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey sPanelKeysC[3] = {
    { CSANIM_WAIT, 20, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 13, 320.0f, 110.0f, 0.5f, 0.5f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_END, 0, 320.0f, 110.0f, 2.5f, 2.5f, MTXDegToRad(-10.0f), 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey sEffectKeys1[9] = {
    { CSANIM_WAIT, 45, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 258.0f, 156.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 5, 258.0f, 156.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 15, 258.0f, 156.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f },
    { CSANIM_WAIT, 10, 258.0f, 156.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 368.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 5, 368.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 15, 368.0f, 166.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f },
    { CSANIM_END, 0, 368.0f, 166.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey sEffectKeys2[19] = {
    { CSANIM_WAIT, 55, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 438.0f, 96.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 5, 438.0f, 96.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 15, 438.0f, 96.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f },
    { CSANIM_WAIT, 30, 438.0f, 96.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_LABEL, 0, 0.0f, 0.0f, 0.0f, 0.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 10, 328.0f, 116.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 30, 328.0f, 116.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 20, 328.0f, 116.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 338.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 10, 338.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 13, 338.0f, 166.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 278.0f, 96.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 10, 278.0f, 96.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 3, 278.0f, 96.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 368.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 10, 368.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 4, 368.0f, 166.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_GOTO, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }
};

static const CSAnimKey sEffectKeys3[11] = {
    { CSANIM_WAIT, 65, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 258.0f, 146.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 5, 258.0f, 146.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 15, 258.0f, 146.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f },
    { CSANIM_WAIT, 20, 258.0f, 146.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_LABEL, 0, 0.0f, 0.0f, 0.0f, 0.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_WAIT, 15, 258.0f, 146.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 288.0f, 176.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 30, 288.0f, 176.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 20, 288.0f, 176.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_GOTO, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }
};

/* The badges for 2nd to 6th place. */
/* the big 2nd .. 6th */
static const int sRankSpriteIds[5] = {RES_RESULT_PLACE_2ND, RES_RESULT_PLACE_2ND + 2, RES_RESULT_PLACE_2ND + 4,
                                     RES_RESULT_PLACE_2ND + 6, RES_RESULT_PLACE_2ND + 8};

/* Loads the result rank's sprites ahead: the laurel, the places (2nd to
 * 4th in versus, to 6th otherwise), the sparkle outside versus, and the
 * cup model. */
extern "C" void clCSPartsResultRank_Preload(void) {
    int cup;

    bool mode = g_gameMode != GAMEMODE_GP;
    cup = g_cupId;

    PreloadResource(RES_RESULT_LAUREL);
    PreloadResource(RES_RESULT_PLACE_1ST);
    int n = (g_gameMode == GAMEMODE_VS) ? 3 : 5;
    for (int i = 0; i < n; i++) {
        PreloadResource(sRankSpriteIds[i]);
    }
    if (g_gameMode != GAMEMODE_VS) {
        PreloadResource(RES_RESULT_SPARKLE);
    }
    PreloadResource(Cup_GetModelResource(cup, mode));
}

/* slot is the place of the first kart driven on this cabinet (the rank slots
 * are in finishing order; 5 if none). A win gets the title, cup model and
 * panel, with sparkles outside versus; any other place gets its badge. */
clCSPartsResultRank::clCSPartsResultRank() {
    cup = g_cupId;
    if (g_gameMode == GAMEMODE_GP) {
        mode = 0;
    } else {
        mode = 1;
    }
    slot = 5;
    for (int i = 0; i < 6; i++) {
        if (RankSlot_GetByIndex(i)->localPlayer) {
            slot = i;
            break;
        }
    }
    if (slot == 0) {
        PreloadResource(RES_RESULT_LAUREL);
        Add(new clCSAnim(RES_RESULT_LAUREL, 0, 0, sTitleKeys, 0));
        Add(new clCSAnim(RES_RESULT_LAUREL, 3, 0, sTitleKeysB, 0));
        if (Cup_GetModelResource(cup, mode) != -1) {
            PreloadResource(Cup_GetModelResource(cup, mode));
            Add(new clCSAnim(Cup_GetModelResource(cup, mode), 0, 0, sCupKeys, 0));
            Add(new clCSAnim(Cup_GetModelResource(cup, mode), 3, 0, sCupKeysB, 0));
        }
        PreloadResource(RES_RESULT_PLACE_1ST);
        Add(new clCSAnim(RES_RESULT_PLACE_1ST, 0, 0, sPanelKeys, 0));
        Add(new clCSAnim(RES_RESULT_PLACE_1ST, 3, 0, sPanelKeysB, 0));
        Add(new clCSAnim(RES_RESULT_PLACE_1ST, 0, 1, sPanelKeysC, 0));
        if (g_gameMode != GAMEMODE_VS) {
            PreloadResource(RES_RESULT_SPARKLE);
            Add(new clCSAnim(RES_RESULT_SPARKLE, 0, 1, sEffectKeys1, 0));
            Add(new clCSAnim(RES_RESULT_SPARKLE, 0, 1, sEffectKeys2, 0));
            Add(new clCSAnim(RES_RESULT_SPARKLE, 0, 1, sEffectKeys3, 0));
        }
    } else {
        PreloadResource(sRankSpriteIds[slot - 1]);
        Add(new clCSAnim(sRankSpriteIds[slot - 1], 0, 0, sRankKeys, 0));
    }
}

clCSPartsResultRank::~clCSPartsResultRank() {
    if (model) {
        delete model;
    }
    model = 0;
}
