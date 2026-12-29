/*
 * 0x80143F8C..0x80144258: clCSPartsResultStage, the cup/stage banner on the
 * result screen: the cup's name sprite (by mode), the course's (by the
 * long-round flag), both from [cup][2] tables, and in a GP once g_roundIndex
 * reaches 4 (the URA rounds) the URA star (RES_CARDINFO_URA_STAR).
 */
#include "game/GameIds.h"
#include "game/types/CSAnimKey.h"

#include "game/CSParts.h"
#include "game/clGame.h"
#include "game/types/clCSPartsResultStage.h"

static const CSAnimKey kStageUraStarAnimKeys[3] = {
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
    {RES_CUP_LOGO_MR, RES_CUP_LOGO_MR}, /* CUP_MR */
    {RES_CUP_LOGO_DK, RES_CUP_LOGO_DK}, /* CUP_DK */
    {RES_CUP_LOGO_WC, RES_CUP_LOGO_WC}, /* CUP_WC */
    {RES_CUP_LOGO_PC, RES_CUP_LOGO_PC}, /* CUP_PC */
    {RES_CUP_LOGO_KP, RES_CUP_LOGO_KP}, /* CUP_KP */
    {RES_CUP_LOGO_RB, RES_CUP_LOGO_RB}, /* CUP_RB */
    {RES_CUP_LOGO_YI, RES_CUP_LOGO_YI}, /* CUP_YI */
    {RES_CUP_LOGO_DN, RES_CUP_LOGO_DN}, /* CUP_DN */
    {RES_CUP_LOGO_MR, RES_CUP_LOGO_MR}, /* CUP_MR_CHALLENGE */
    {RES_CUP_LOGO_DK, RES_CUP_LOGO_DK}, /* CUP_DK_CHALLENGE */
    {RES_CUP_LOGO_WC, RES_CUP_LOGO_WC}, /* CUP_WC_CHALLENGE */
    {RES_CUP_LOGO_PC, RES_CUP_LOGO_PC}, /* CUP_PC_CHALLENGE */
    {RES_CUP_LOGO_KP, RES_CUP_LOGO_KP}, /* CUP_KP_CHALLENGE */
    {RES_CUP_LOGO_RB, RES_CUP_LOGO_RB}, /* CUP_RB_CHALLENGE */
    {RES_CUP_LOGO_YI, RES_CUP_LOGO_YI}, /* CUP_YI_CHALLENGE */
    {RES_CUP_LOGO_DN, RES_CUP_LOGO_DN} /* CUP_DN_CHALLENGE */
};

static const int kStageCourseSprites[17][2] = {
    {-1, -1},
    {RES_COURSE_LABEL_MR_1, RES_COURSE_LABEL_MR_2}, /* CUP_MR */
    {RES_COURSE_LABEL_DK_1, RES_COURSE_LABEL_DK_2}, /* CUP_DK */
    {RES_COURSE_LABEL_WC_1, RES_COURSE_LABEL_WC_2}, /* CUP_WC */
    {RES_COURSE_LABEL_PC_1, RES_COURSE_LABEL_PC_2}, /* CUP_PC */
    {RES_COURSE_LABEL_KP_1, RES_COURSE_LABEL_KP_2}, /* CUP_KP */
    {RES_COURSE_LABEL_RB_1, RES_COURSE_LABEL_RB_2}, /* CUP_RB */
    {RES_COURSE_LABEL_YI_1, RES_COURSE_LABEL_YI_2}, /* CUP_YI */
    {RES_COURSE_LABEL_DN_1, RES_COURSE_LABEL_DN_2}, /* CUP_DN */
    {RES_COURSE_LABEL_MR_1, RES_COURSE_LABEL_MR_2}, /* CUP_MR_CHALLENGE */
    {RES_COURSE_LABEL_DK_1, RES_COURSE_LABEL_DK_2}, /* CUP_DK_CHALLENGE */
    {RES_COURSE_LABEL_WC_1, RES_COURSE_LABEL_WC_2}, /* CUP_WC_CHALLENGE */
    {RES_COURSE_LABEL_PC_1, RES_COURSE_LABEL_PC_2}, /* CUP_PC_CHALLENGE */
    {RES_COURSE_LABEL_KP_1, RES_COURSE_LABEL_KP_2}, /* CUP_KP_CHALLENGE */
    {RES_COURSE_LABEL_RB_1, RES_COURSE_LABEL_RB_2}, /* CUP_RB_CHALLENGE */
    {RES_COURSE_LABEL_YI_1, RES_COURSE_LABEL_YI_2}, /* CUP_YI_CHALLENGE */
    {RES_COURSE_LABEL_DN_1, RES_COURSE_LABEL_DN_2} /* CUP_DN_CHALLENGE */
};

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
    if (g_roundIndex >= ROUND_INDEX_URA_FIRST && g_gameMode == GAMEMODE_GP) {
        PreloadResource(RES_CARDINFO_URA_STAR);
        Add(new clCSAnim(RES_CARDINFO_URA_STAR, 0, 0, kStageUraStarAnimKeys, 0));
    }
}

clCSPartsResultStage::~clCSPartsResultStage() {
    if (model) {
        delete model;
    }
    model = 0;
}
