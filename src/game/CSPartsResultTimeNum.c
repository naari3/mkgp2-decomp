#include "game/types/c_region.h"
#include "game/types/CSAnimKey.h"
C_REGION_BEGIN
/*
 * 0x80144258..0x80144430: clCSPartsResultTimeNum, a two-model digit part on
 * the result screen built from one resource id.
 */
C_REGION_END
#pragma cplusplus on

#define CSPARTS_INLINE_DTOR
#include "game/CSParts.h"

static const CSAnimKey CSPartsResultTimeNum_rodata_80361C48[1] = {
    { CSANIM_HOLD, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey CSPartsResultTimeNum_rodata_80361C74[4] = {
    { CSANIM_LABEL, 0, 0, 0, 0.0f, 0.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 20, 0, 0, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 20, 0, 0, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.8f },
    { CSANIM_GOTO, 0, 0, 0, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f }
};

struct clCSPartsResultTimeNum : clCSParts {
    clCSPartsResultTimeNum(int res);
    virtual ~clCSPartsResultTimeNum();
};

clCSPartsResultTimeNum::clCSPartsResultTimeNum(int res) {
    PreloadResource(res);
    Add(new clCSModel(res, 0, 0, CSPartsResultTimeNum_rodata_80361C48, 0));
    Add(new clCSModel(res, 3, 0, CSPartsResultTimeNum_rodata_80361C74, 0));
}

clCSPartsResultTimeNum::~clCSPartsResultTimeNum() {
    if (model) {
        delete model;
    }
    model = 0;
}
