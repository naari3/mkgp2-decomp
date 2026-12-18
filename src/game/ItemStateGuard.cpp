/* ItemStateGuard, 0x80052F20..0x80052FB0: holds the item object a kart is
 * using and drops it once it reports itself dead. */
#include "game/types/ItemStateGuard.h"

class GuardedItem {
public:
    virtual void Destroy();
    virtual unsigned char IsAlive();
};

extern "C" int ItemStateGuard_PruneIfDeadAndReport(ItemStateGuard *guard) {
    if (guard->active == 0) {
        return 0;
    }
    if (!guard->active->IsAlive()) {
        guard->active->Destroy();
        guard->active = 0;
        return 0;
    }
    return 1;
}

/* No exception table entry in the binary for this one. */
#pragma push
#pragma exceptions off
extern "C" unsigned char ItemStateGuard_IsActive(ItemStateGuard *guard) {
    return guard->active != 0;
}
#pragma pop
