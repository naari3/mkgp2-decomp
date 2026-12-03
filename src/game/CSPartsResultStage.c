#include "game/types/c_region.h"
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

static const CSAnimKey CSPartsResultStage_rodata_80361970[3] = {
    { CSANIM_WAIT, 37, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 682.0f, 30.0f, 0.6f, 0.6f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_HOLD, 0, 420.0f, 30.0f, 0.6f, 0.6f, 0, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey lbl_803619F4[3] = {
    { CSANIM_WAIT, 40, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 725.0f, 30.0f, 0.6f, 0.6f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_HOLD, 0, 463.0f, 30.0f, 0.6f, 0.6f, 0, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey lbl_80361A78[3] = {
    { CSANIM_WAIT, 43, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 15, 754.0f, 28.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_HOLD, 0, 559.0f, 28.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const int lbl_80361AFC[17][2] = {
    {-1, -1},
    {0x16EE, 0x16EE},
    {0x16F0, 0x16F0},
    {0x1705, 0x1705},
    {0x1706, 0x1706},
    {0x1707, 0x1707},
    {0x1708, 0x1708},
    {0x16ED, 0x16ED},
    {0x16EF, 0x16EF},
    {0x16EE, 0x16EE},
    {0x16F0, 0x16F0},
    {0x1705, 0x1705},
    {0x1706, 0x1706},
    {0x1707, 0x1707},
    {0x1708, 0x1708},
    {0x16ED, 0x16ED},
    {0x16EF, 0x16EF},
};

static const int lbl_80361B84[17][2] = {
    {-1, -1},
    {0x1A7A, 0x1A7B},
    {0x1A7E, 0x1A7F},
    {0x1A80, 0x1A81},
    {0x1A82, 0x1A83},
    {0x1A84, 0x1A85},
    {0x1A86, 0x1A87},
    {0x1A78, 0x1A79},
    {0x1A7C, 0x1A7D},
    {0x1A7A, 0x1A7B},
    {0x1A7E, 0x1A7F},
    {0x1A80, 0x1A81},
    {0x1A82, 0x1A83},
    {0x1A84, 0x1A85},
    {0x1A86, 0x1A87},
    {0x1A78, 0x1A79},
    {0x1A7C, 0x1A7D},
};

struct clCSPartsResultStage : clCSParts {
    int mode;
    int cup;
    int longRound;

    clCSPartsResultStage();
    virtual ~clCSPartsResultStage();
};

clCSPartsResultStage::clCSPartsResultStage() {
    if (g_gameMode == 0) {
        mode = 0;
    } else {
        mode = 1;
    }
    cup = g_cupId;
    longRound = g_longRoundFlag;
    PreloadResource(lbl_80361AFC[cup][mode]);
    Add(new clCSModel(lbl_80361AFC[cup][mode], 0, 0, lbl_803619F4, 0));
    PreloadResource(lbl_80361B84[cup][longRound]);
    Add(new clCSModel(lbl_80361B84[cup][longRound], 0, 0, lbl_80361A78, 0));
    if (g_roundIndex >= 4 && g_gameMode == 0) {
        PreloadResource(0x15F4);
        Add(new clCSModel(0x15F4, 0, 0, CSPartsResultStage_rodata_80361970, 0));
    }
}

clCSPartsResultStage::~clCSPartsResultStage() {
    if (model) {
        delete model;
    }
    model = 0;
}
