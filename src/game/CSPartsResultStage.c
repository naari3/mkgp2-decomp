#include "game/types/c_region.h"
#include "game/GameIds.h"
#include "game/types/CSAnimKey.h"
C_REGION_BEGIN
/*
 * 0x80143F8C..0x80144258: clCSPartsResultStage, the cup/stage banner on the
 * result screen. Model resources are picked per cup from two [cup][2]
 * tables (by mode and by the long-round flag).
 */
C_REGION_END
#pragma cplusplus on

#define CSPARTS_INLINE_DTOR
#include "game/CSParts.h"

extern "C" {
extern int g_longRoundFlag;
extern int g_roundIndex;
}

static const CSAnimKey kStageFinalRoundAnimKeys[3] = {
    { CSANIM_WAIT, 37, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 682.0f, 30.0f, 0.6f, 0.6f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_HOLD, 0, 420.0f, 30.0f, 0.6f, 0.6f, 0, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey kStageCupAnimKeys[3] = {
    { CSANIM_WAIT, 40, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 725.0f, 30.0f, 0.6f, 0.6f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_HOLD, 0, 463.0f, 30.0f, 0.6f, 0.6f, 0, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey kStageCourseAnimKeys[3] = {
    { CSANIM_WAIT, 43, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 754.0f, 28.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_HOLD, 0, 559.0f, 28.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const int kStageCupSprites[17][2] = {
    {-1, -1},
    {0x16EE, 0x16EE}, /* CUP_MR */
    {0x16F0, 0x16F0}, /* CUP_DK */
    {0x1705, 0x1705}, /* CUP_WC */
    {0x1706, 0x1706}, /* CUP_PC */
    {0x1707, 0x1707}, /* CUP_KP */
    {0x1708, 0x1708}, /* CUP_RB */
    {0x16ED, 0x16ED}, /* CUP_YI */
    {0x16EF, 0x16EF}, /* CUP_DN */
    {0x16EE, 0x16EE}, /* CUP_MR_CHALLENGE */
    {0x16F0, 0x16F0}, /* CUP_DK_CHALLENGE */
    {0x1705, 0x1705}, /* CUP_WC_CHALLENGE */
    {0x1706, 0x1706}, /* CUP_PC_CHALLENGE */
    {0x1707, 0x1707}, /* CUP_KP_CHALLENGE */
    {0x1708, 0x1708}, /* CUP_RB_CHALLENGE */
    {0x16ED, 0x16ED}, /* CUP_YI_CHALLENGE */
    {0x16EF, 0x16EF} /* CUP_DN_CHALLENGE */
};

static const int kStageCourseSprites[17][2] = {
    {-1, -1},
    {0x1A7A, 0x1A7B}, /* CUP_MR */
    {0x1A7E, 0x1A7F}, /* CUP_DK */
    {0x1A80, 0x1A81}, /* CUP_WC */
    {0x1A82, 0x1A83}, /* CUP_PC */
    {0x1A84, 0x1A85}, /* CUP_KP */
    {0x1A86, 0x1A87}, /* CUP_RB */
    {0x1A78, 0x1A79}, /* CUP_YI */
    {0x1A7C, 0x1A7D}, /* CUP_DN */
    {0x1A7A, 0x1A7B}, /* CUP_MR_CHALLENGE */
    {0x1A7E, 0x1A7F}, /* CUP_DK_CHALLENGE */
    {0x1A80, 0x1A81}, /* CUP_WC_CHALLENGE */
    {0x1A82, 0x1A83}, /* CUP_PC_CHALLENGE */
    {0x1A84, 0x1A85}, /* CUP_KP_CHALLENGE */
    {0x1A86, 0x1A87}, /* CUP_RB_CHALLENGE */
    {0x1A78, 0x1A79}, /* CUP_YI_CHALLENGE */
    {0x1A7C, 0x1A7D} /* CUP_DN_CHALLENGE */
};

#include "game/types/clCSPartsResultStage.h"

clCSPartsResultStage::clCSPartsResultStage() {
    if (g_gameMode == GAMEMODE_GP) {
        mode = 0;
    } else {
        mode = 1;
    }
    cup = g_cupId;
    longRound = g_longRoundFlag;
    PreloadResource(kStageCupSprites[cup][mode]);
    Add(new clCSAnim(kStageCupSprites[cup][mode], 0, 0, kStageCupAnimKeys, 0));
    PreloadResource(kStageCourseSprites[cup][longRound]);
    Add(new clCSAnim(kStageCourseSprites[cup][longRound], 0, 0, kStageCourseAnimKeys, 0));
    if (g_roundIndex >= 4 && g_gameMode == GAMEMODE_GP) {
        PreloadResource(0x15F4);
        Add(new clCSAnim(0x15F4, 0, 0, kStageFinalRoundAnimKeys, 0));
    }
}

clCSPartsResultStage::~clCSPartsResultStage() {
    if (model) {
        delete model;
    }
    model = 0;
}
