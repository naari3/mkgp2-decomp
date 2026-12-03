/* The sprite slot manager's global object, 0x801A1714..0x801A1798: a static
 * initializer that constructs its ResCtrl member and registers the object
 * for destruction at exit, and the implicit destructor after it. */
#include "game/types/SprMgr.h"

extern "C" {
SprMgr g_sprSlotState;
}
