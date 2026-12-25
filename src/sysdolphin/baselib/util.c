typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float Mtx[3][4];

#include "game/types/GXColor.h"

/* debug.c's; no sysdolphin header declares it */
extern void __assert(const char* file, int line, const char* cond);

Mtx HSD_identityMtx = { { 1.0f, 0, 0, 0 },
                        { 0, 1.0f, 0, 0 },
                        { 0, 0, 1.0f, 0 } };

void HSD_MulColor(GXColor* c0, GXColor* c1, GXColor* dest)
{
    dest->r = (c0->r * c1->r) / 255U;
    dest->g = (c0->g * c1->g) / 255U;
    dest->b = (c0->b * c1->b) / 255U;
    dest->a = (c0->a * c1->a) / 255U;
}

u32 HSD_GetNbBits(u32 c)
{
    int ret = 0;
    int i;

    for (i = 0; i < 32; i++) {
        if (c & (1 << i)) {
            ret++;
        }
    }
    return ret;
}

s32 HSD_Index2PosNrmMtx(u32 index)
{
    switch (index) {
    case 0:
        return 0;
    case 1:
        return 3;
    case 2:
        return 6;
    case 3:
        return 9;
    case 4:
        return 12;
    case 5:
        return 15;
    case 6:
        return 18;
    case 7:
        return 21;
    case 8:
        return 24;
    case 9:
        return 27;
    default:
        __assert("util.c", 132, "0");
        return 0;
    }
}
