#include "game/types/c_region.h"
C_REGION_BEGIN
/* AnimState pool management, 0x800AF240..0x800AF4F8. */
#include "game/types/size_t.h"
extern void AnimState_Init(void*, void*);
extern void MemoryManager_TimedFree(void*);
extern unsigned int g_animStatePool[];
extern const float lbl_806D4FC8;
extern const float lbl_806D4FCC;

C_REGION_END
#pragma cplusplus on
void* operator new(size_t);
void operator delete(void*) throw();

struct PoolAnimState {
    unsigned char opaque00[0x28];
    float speed;
    unsigned char opaque2C[0x18];
    int key44;
    float position[4][3];
    float rotation[4][3];
    float scale[4][3];
    float weight[4];

    PoolAnimState(void* data) {
        key44 = -1;
        for (int i = 0; i < 4; ++i) {
            position[i][0] = lbl_806D4FC8;
            position[i][1] = lbl_806D4FC8;
            position[i][2] = lbl_806D4FC8;
            rotation[i][0] = lbl_806D4FC8;
            rotation[i][1] = lbl_806D4FC8;
            rotation[i][2] = lbl_806D4FC8;
            scale[i][0] = lbl_806D4FCC;
            scale[i][1] = lbl_806D4FCC;
            scale[i][2] = lbl_806D4FCC;
            weight[i] = lbl_806D4FCC;
        }
        speed = lbl_806D4FCC;
        AnimState_Init(this, data);
    }
};

#pragma cplusplus off
C_REGION_BEGIN
void AnimStatePool_Free(void* state) {
    int i;
    for (i = 0; i < 32; ++i) {
        if ((void*)g_animStatePool[i] == state) {
            MemoryManager_TimedFree((void*)g_animStatePool[i]);
            g_animStatePool[i] = 0;
            break;
        }
    }
}

C_REGION_END
#pragma cplusplus on
extern "C" void* AnimStatePool_Alloc(void* data) {
    for (int i = 0; i < 32; ++i) {
        if (g_animStatePool[i] == 0) {
            g_animStatePool[i] = (unsigned int)new PoolAnimState(data);
            return (void*)g_animStatePool[i];
        }
    }
    return 0;
}

extern "C" void AnimStatePool_FreeAll(void) {
    for (int i = 0; i < 32; ++i) {
        if (g_animStatePool[i] != 0) {
            MemoryManager_TimedFree((void*)g_animStatePool[i]);
            g_animStatePool[i] = 0;
        }
    }
}
#pragma cplusplus off
C_REGION_BEGIN

void AnimStatePool_ZeroInit(void) {
    g_animStatePool[0] = 0;
    g_animStatePool[1] = 0;
    g_animStatePool[2] = 0;
    g_animStatePool[3] = 0;
    g_animStatePool[4] = 0;
    g_animStatePool[5] = 0;
    g_animStatePool[6] = 0;
    g_animStatePool[7] = 0;
    g_animStatePool[8] = 0;
    g_animStatePool[9] = 0;
    g_animStatePool[10] = 0;
    g_animStatePool[11] = 0;
    g_animStatePool[12] = 0;
    g_animStatePool[13] = 0;
    g_animStatePool[14] = 0;
    g_animStatePool[15] = 0;
    g_animStatePool[16] = 0;
    g_animStatePool[17] = 0;
    g_animStatePool[18] = 0;
    g_animStatePool[19] = 0;
    g_animStatePool[20] = 0;
    g_animStatePool[21] = 0;
    g_animStatePool[22] = 0;
    g_animStatePool[23] = 0;
    g_animStatePool[24] = 0;
    g_animStatePool[25] = 0;
    g_animStatePool[26] = 0;
    g_animStatePool[27] = 0;
    g_animStatePool[28] = 0;
    g_animStatePool[29] = 0;
    g_animStatePool[30] = 0;
    g_animStatePool[31] = 0;
}
C_REGION_END
