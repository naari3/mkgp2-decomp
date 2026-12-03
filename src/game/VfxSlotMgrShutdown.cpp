/* Standalone pool shutdown, real C++ virtual delete. */
#include "game/DrawEffectPool.h"
#include "game/types/Resource.h"
extern "C" { void VfxSlot_Release(void*); void TireSprite_Release();
extern Resource *g_normal3DWrapMgr; }
extern "C" void VfxSlotMgr_Shutdown() {
    for(int i=0;i<512;++i) {
        DrawEffect *slot=&g_drawEffectSlots[i];
        VfxSlot_Release(&slot->slot);
        slot->active=0;
    }
    delete g_normal3DWrapMgr;
    g_normal3DWrapMgr=0;
    TireSprite_Release();
}
