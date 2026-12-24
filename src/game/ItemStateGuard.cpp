/* 0x80052F20..0x80052FB0: the item state's hold on the running damage
 * action (C7ItemOwners::active), dropped once its Tick reports it over. */
#include "game/types/clCarObject.h"
#include "game/types/KartDriver.h"
#include "game/types/C7ItemOwners.h"
#include "game/types/clDamageAction.h"

unsigned char C7ItemOwners::PruneIfDeadAndReport() {
    if (this->active == 0) {
        return 0;
    }
    if (!this->active->Tick()) {
        this->active->Init();
        this->active = 0;
        return 0;
    }
    return 1;
}

/* No exception table entry in the binary for this one. */
unsigned char C7ItemOwners::IsActive() {
    return this->active != 0;
}
