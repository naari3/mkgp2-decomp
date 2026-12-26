/* clMenuInput, 0x80073E20..0x80073F6C.
 *
 * `clMenuInput : teSingleton<clMenuInput>` (names from the game's RTTI,
 * tools/rtti_classes.py). The compiler emits both vtables, the RTTI records
 * and the class-name strings. The other functions of the original file are
 * the small menu entry points below. clMiyazaki.cpp constructs it with
 * `new clMenuInput` (both destructors declared only, so it emits no weak
 * tables; its rename block maps the two vtables and ms_instance to their
 * symbols.txt names); other units still store the two tables by hand. */
#include "game/clMenuInput.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"

#include "game/types/operator_new.h"

extern "C" {
/* BootDispatcher.cpp's function. BootDispatcher.h does not carry it:
 * types/nsWakeup.h declares it with int, and CardTaskManager_RenderOverlay
 * includes both headers. */
void ServiceButtonExtra_Set(unsigned char value);
#include "game/clGame.h"
#include "game/Sci2Card_PrintReceipt.h"
}

#define CLMENUINPUT_DTOR_DEFINED
#include "game/types/clMenuInput.h"

#include "game/types/clTestMode.h"

clMenuInput::~clMenuInput() {}

extern "C" void *OpenFullServiceMenu(void)
{
    ServiceButtonExtra_Set(1);
    SetSyncTarget(SYNC_SERVICE_MENU);
    return new clTestMode(-1);
}

extern "C" void PostRace_StartScoreEntryFlow(void)
{
    Sci2Card_PrintReceipt_StartFlow(3, 1, 0);
}

extern "C" void PostRace_StartScoreEntryFlow_WithCardSave(void)
{
    Sci2Card_PrintReceipt_StartFlow(3, 1, 1);
}
