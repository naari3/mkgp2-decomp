#include "game/types/c_region.h"
C_REGION_BEGIN
/* Item pool rendering, frame updates and explicit resource cleanup. */
C_REGION_END
#pragma cplusplus on
#include "game/ItemObjectPool.h"
#include "game/os_time.h"
#include "game/types/clNormal3D.h"

extern "C" {
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int slot, float value);
void AnimStatePool_FreeAll(void);
extern const float lbl_806D5A94;
}
class ScopedTimer {
public:
    inline ScopedTimer(int slot) { m_slot = slot; m_startTick = OSGetTick(); }
    inline ~ScopedTimer()
    {
        Profiler_RecordFrame(m_slot,
            (float)(((OSGetTick() - m_startTick) * 8) /
                (OS_TIMER_CLOCK / 125000)) / lbl_806D5A94);
    }
private:
    unsigned int m_startTick;
    volatile int m_slot;
};
static inline void DestroySlots(ItemObject *first)
{
    ItemObject *slot = first;
    int i;

    for (i = 0; i < 256; ++i, ++slot) {
        ItemPool_Release(slot);
    }
}

extern "C" {
void ItemObjectManager_RenderImpl(ItemObjectManager *manager);
void ItemObjectManager_TickActiveItems(ItemObjectManager *manager);
void ItemObjectManager_Render(void)
{
    ScopedTimer timer(0x1D);
    ItemObjectManager_RenderImpl(&g_itemObjectManager);
}
void ItemObjectManager_Reset(void)
{
    DestroySlots(g_itemObjectManager.slots);
    if (g_itemObjectManager.shadowObj != 0) {
        delete g_itemObjectManager.shadowObj;
    }
    g_itemObjectManager.shadowObj = 0;
    AnimStatePool_FreeAll();
}
void ItemObjectManager_Update(void)
{
    ScopedTimer timer(0x1C);
    ItemObjectManager_TickActiveItems(&g_itemObjectManager);
}
}


