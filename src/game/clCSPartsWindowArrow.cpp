/* clCSPartsWindowArrow: .text 0x80146160..0x8014640C. The arrow that
 * slides out of a window to point right or left (clCSPartsYNWindow, the
 * accolade screen): sprite 0x8CD with four animations, the right and the
 * left slide, each also in a copy that starts 10 frames late.
 * Canonical clCSParts base, compiler-emitted vtable and RTTI, with the
 * model descriptor pool preserved. Deferred definitions are in reverse
 * address order, so the arrow's track helpers (0x80146160..0x801461B0)
 * close the file. Weak base destructors are discarded by the linker. */

#include "game/DegToRad.h"
#include "game/GameIds.h"
#include "game/types/InputPlayer.h"
#include "game/types/CSAnimKey.h"
#include "game/types/SelSlot.h"

#include "game/CSParts.h"

#include "game/speed_curves.h"
#include "game/types/clCSPartsWindowArrow.h"

static const CSAnimKey kArrowRightKeys[4] = {
    { CSANIM_TWEEN, 10, 314.0f, 300.0f, 0.8f, 0.8f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 330.0f, 300.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 30, 346.0f, 300.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.3f },
    { CSANIM_END, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey kArrowRightLateKeys[5] = {
    { CSANIM_WAIT, 10, 0.0f, 0.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 314.0f, 300.0f, 0.8f, 0.8f, 0, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 330.0f, 300.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 20, 346.0f, 300.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.3f },
    { CSANIM_END, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0, 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey kArrowLeftKeys[4] = {
    { CSANIM_TWEEN, 10, 326.0f, 300.0f, 0.8f, 0.8f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 310.0f, 300.0f, 1.0f, 1.0f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 30, 294.0f, 300.0f, 1.0f, 1.0f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 0.3f },
    { CSANIM_END, 0, 0.0f, 0.0f, 1.0f, 1.0f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey kArrowLeftLateKeys[5] = {
    { CSANIM_WAIT, 10, 0.0f, 0.0f, 1.0f, 1.0f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 326.0f, 300.0f, 0.8f, 0.8f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 310.0f, 300.0f, 1.0f, 1.0f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 20, 294.0f, 300.0f, 1.0f, 1.0f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 0.3f },
    { CSANIM_END, 0, 0.0f, 0.0f, 1.0f, 1.0f, MTXDegToRad(180.0f), 1.0f, 1.0f, 1.0f, 0.0f }
};

clCSPartsWindowArrow::clCSPartsWindowArrow() {
    PreloadResource(RES_CEREMONY_ARROW);
    Add(new clCSAnim(RES_CEREMONY_ARROW, 0, 0, kArrowRightKeys, 1));
    Add(new clCSAnim(RES_CEREMONY_ARROW, 0, 0, kArrowRightLateKeys, 1));
    Add(new clCSAnim(RES_CEREMONY_ARROW, 0, 0, kArrowLeftKeys, 0));
    Add(new clCSAnim(RES_CEREMONY_ARROW, 0, 0, kArrowLeftLateKeys, 0));
}

clCSPartsWindowArrow::~clCSPartsWindowArrow() {
    if (model) {
        delete model;
    }
    model = 0;
}

/* The arrow's animation nodes, played by clCSPartsYNWindow. Deferred
 * inlining emits these in reverse, so PlayTrack0 comes first here. */

void clCSPartsWindowArrow::PlayTrack0() {
    model->PlayTrack(0);
}

void clCSPartsWindowArrow::PlayTrack1() {
    model->PlayTrack(1);
}
