/*
 * Trivial deleting destructor @ 0x80036E40 (size 0x3C, 15 instr).
 *
 * vtable-dispatched dtor with 13+ callers across the KartMovement and
 * WarpDashMgr constructors, WarpZone_* etc. Body is byte-identical to its
 * dead-code twin TerrainStepper_Dtor (see game/TerrainStepperDtor.c) but the two
 * functions live in separate vtable slots so the binary keeps both.
 *
 * (src/game/StrPcb.c until 12-24; the name came from its neighbours.)
 * Lives in its own TU because of the QuadFrame_FromPackedCorners/QuadFrame_FromCornerPtrs wedge
 * (extabindex-carrying functions between 0x80036988 and 0x80036E40).
 */

#include "game/MemoryManager_Alloc.h"

void *Vec3c_Dtor(void *this, short flag) {
    if (this != 0) {
        if (flag > 0) {
            MemoryManager_TimedFree(this);
        }
    }
    return this;
}
