#include "game/DrawEffectPool.h"

#include "game/types/clNormal3DNodeManager.h"

extern "C" clNormal3DNodeManager *g_normal3DWrapMgr;
extern "C" void TireSprite_Load(void);

extern "C" void CourseObjectManager_Init(void) {
    int i;

    for (i = 0; i < 0x200; i++) {
        g_drawEffectSlots[i].active = 0;
    }
    g_normal3DWrapMgr = new clNormal3DNodeManager;
    TireSprite_Load();
}
