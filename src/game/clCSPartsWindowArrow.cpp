/* clCSPartsWindowArrow: .text 0x801461B0..0x8014640C.
 * Canonical clCSParts base, compiler-emitted vtable and RTTI, with the
 * model descriptor pool preserved. Deferred definitions are in reverse
 * address order, so the arrow's track helpers (0x80146160..0x801461B0)
 * close the file. Weak base destructors are discarded by the linker. */

#include "game/types/InputPlayer.h"
#include "game/types/CSAnimKey.h"
#include "game/types/SelSlot.h"

/* TOP-END */


#define CSPARTS_INLINE_DTOR
#include "game/CSParts.h"

#include "game/speed_curves.h"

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
    { CSANIM_TWEEN, 10, 326.0f, 300.0f, 0.8f, 0.8f, 3.1415927f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 310.0f, 300.0f, 1.0f, 1.0f, 3.1415927f, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 30, 294.0f, 300.0f, 1.0f, 1.0f, 3.1415927f, 1.0f, 1.0f, 1.0f, 0.3f },
    { CSANIM_END, 0, 0.0f, 0.0f, 1.0f, 1.0f, 3.1415927f, 1.0f, 1.0f, 1.0f, 0.0f }
};

static const CSAnimKey kArrowLeftLateKeys[5] = {
    { CSANIM_WAIT, 10, 0.0f, 0.0f, 1.0f, 1.0f, 3.1415927f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 326.0f, 300.0f, 0.8f, 0.8f, 3.1415927f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 310.0f, 300.0f, 1.0f, 1.0f, 3.1415927f, 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 20, 294.0f, 300.0f, 1.0f, 1.0f, 3.1415927f, 1.0f, 1.0f, 1.0f, 0.3f },
    { CSANIM_END, 0, 0.0f, 0.0f, 1.0f, 1.0f, 3.1415927f, 1.0f, 1.0f, 1.0f, 0.0f }
};
#include "game/types/clCSPartsWindowArrow.h"

clCSPartsWindowArrow::clCSPartsWindowArrow() {
    PreloadResource(0x8CD);
    Add(new clCSAnim(0x8CD, 0, 0, kArrowRightKeys, 1));
    Add(new clCSAnim(0x8CD, 0, 0, kArrowRightLateKeys, 1));
    Add(new clCSAnim(0x8CD, 0, 0, kArrowLeftKeys, 0));
    Add(new clCSAnim(0x8CD, 0, 0, kArrowLeftLateKeys, 0));
}

clCSPartsWindowArrow::~clCSPartsWindowArrow() {
    if (model) { delete model; }
    model = 0;
}

/* The arrow's animation track at 0x18, restarted by clCSPartsYNWindow.
 * Deferred inlining emits these in reverse, so Track0 comes first here. */
#include "game/types/CSPartsArrow.h"

extern "C" {
extern void CSAnim_PlayTrack(int, int);

void CSParts_PlayTrack0(CSPartsArrow *self) {
    CSAnim_PlayTrack(self->anim, 0);
}

void CSParts_PlayTrack1(CSPartsArrow *self) {
    CSAnim_PlayTrack(self->anim, 1);
}
}
