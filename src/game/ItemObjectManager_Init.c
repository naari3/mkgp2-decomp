#include "game/types/c_region.h"
C_REGION_BEGIN
/* Item-object slot pool initialization, 0x800D81E0 (168 bytes).
 * clNormal3D allocation cleanup is emitted by the C++ new expression.
 */
#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on
#include "game/ItemModelTables.h"
#include "game/types/clNormal3D.h"
#include "game/types/ItemObjectManager.h"

void *operator new(size_t);
void operator delete(void *);
extern "C" {
void *memset(void *, int, size_t);
void AnimStatePool_ZeroInit(void);
void ItemHitRegistry_Reset(void);
ItemObjectManager g_itemObjectManager;

/* Each slot is reset independently before the shared model is created. */
static inline void ResetSlots(ItemObject *slot) {
    int i = 0;
    do {
        memset(slot, 0, sizeof(*slot));
        ++i;
        ++slot;
    } while (i < 256);
}

void ItemObjectManager_Init(void) {
    ResetSlots(g_itemObjectManager.slots);
    g_itemObjectManager.shadowObj = new clNormal3D(g_effectModelTable[0x89].archive, 1);
    AnimStatePool_ZeroInit();
    g_itemObjectManager.frame = 0;
    ItemHitRegistry_Reset();
}
}
