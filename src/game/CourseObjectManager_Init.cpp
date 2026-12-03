struct CourseObjectSlot {
    unsigned char active;
    unsigned char pad[0x1CB];
};

#include "game/types/clNormal3DNodeManager.h"

extern CourseObjectSlot g_drawEffectSlots[0x200];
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
