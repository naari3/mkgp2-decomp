/* The sprite slot manager's global object, 0x801A1714..0x801A1798: a static
 * initializer that constructs its ResCtrl member and registers the object
 * for destruction at exit, and the implicit destructor after it. The slot
 * functions (SprSlot_Create.c) use the object through their own view. */
#include "game/types/ResCtrl.h"

struct SprMgr {
    int id;
    unsigned char pad4[0x38 - 0x4];
    ResCtrl rc;
};

extern "C" {
SprMgr g_sprSlotState;
}
