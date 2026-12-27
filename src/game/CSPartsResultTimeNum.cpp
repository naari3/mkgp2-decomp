#include "game/types/c_region.h"
#include "game/types/CSAnimKey.h"
C_REGION_BEGIN
/*
 * 0x80144258..0x80144430: clCSPartsResultTimeNum, one character of the
 * time on the time-attack result board (clCSResultTA::digits): the sprite
 * res held on screen, and a copy over it whose alpha pulses (0 to 0.8 and
 * back, 20 frames each way).
 */
C_REGION_END

#include "game/CSParts.h"

static const CSAnimKey kTimeNumShowKeys[1] = {
    { CSANIM_HOLD, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f }
};

static const CSAnimKey kTimeNumBlinkKeys[4] = {
    { CSANIM_LABEL, 0, 0, 0, 0.0f, 0.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 20, 0, 0, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 20, 0, 0, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.8f },
    { CSANIM_GOTO, 0, 0, 0, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f }
};

#include "game/types/clCSPartsResultTimeNum.h"

clCSPartsResultTimeNum::clCSPartsResultTimeNum(int res) {
    PreloadResource(res);
    Add(new clCSAnim(res, 0, 0, kTimeNumShowKeys, 0));
    Add(new clCSAnim(res, 3, 0, kTimeNumBlinkKeys, 0));
}

clCSPartsResultTimeNum::~clCSPartsResultTimeNum() {
    if (model) {
        delete model;
    }
    model = 0;
}
