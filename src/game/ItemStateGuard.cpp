/* 0x80052F20..0x80052FB0: the item state's hold on the running damage
 * action (C7ItemOwners::active), dropped once its Tick reports it over. */
#include "game/types/CarObject.h"
#include "game/types/clCarObject.h"
#include "game/types/KartDriver.h"
#include "game/types/C7ItemOwners.h"
#include "game/types/clDamageAction.h"

extern "C" int ItemStateGuard_PruneIfDeadAndReport(C7ItemOwners *guard) {
    if (guard->active == 0) {
        return 0;
    }
    if (!guard->active->Tick()) {
        guard->active->Init();
        guard->active = 0;
        return 0;
    }
    return 1;
}

/* No exception table entry in the binary for this one. */
#pragma push
extern "C" unsigned char ItemStateGuard_IsActive(C7ItemOwners *guard) {
    return guard->active != 0;
}
#pragma pop
