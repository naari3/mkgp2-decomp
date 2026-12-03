#pragma push
#pragma use_lmw_stmw on
typedef struct VtxDesc {
    int attr;
    int type;
    int count;
    int format;
    int frac;
    void *array;
} VtxDesc;

#include "game/types/VtxAttrEntry.h"

extern VtxAttrEntry g_dlistVtxAttrs[22];
extern unsigned int g_dlistVtxSize;
extern const char lbl_80376F60[];
extern void DebugPrintf(const char *, ...);

void DList_SetupVtxLayout(VtxDesc *verts) {
    const char *messages = lbl_80376F60;
    int i;
    g_dlistVtxSize = 0;
    if (verts == 0) return;
    for (i = 0; i < 22; ++i, ++verts) {
        g_dlistVtxAttrs[i].desc = verts;
        g_dlistVtxAttrs[i].offset = g_dlistVtxSize;
        switch (verts->attr) {
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8:
            g_dlistVtxSize += 1;
            break;
        case 9:
            if (verts->type == 3) g_dlistVtxSize += 2;
            else if (verts->type == 2) g_dlistVtxSize += 1;
            else {
                DebugPrintf(messages + 0x90);
                DebugPrintf(messages + 0x9c);
                g_dlistVtxSize = 0;
                return;
            }
            break;
        case 10: case 25:
            if (verts->type == 3) g_dlistVtxSize += 2;
            else g_dlistVtxSize += 1;
            break;
        case 13: case 14: case 15: case 16:
        case 17: case 18: case 19: case 20:
            if (verts->type == 3) g_dlistVtxSize += 2;
            else g_dlistVtxSize += 1;
            break;
        case 11: case 12:
            if (verts->type == 3) g_dlistVtxSize += 2;
            else if (verts->type == 2) g_dlistVtxSize += 1;
            else {
                switch (verts->format) {
                case 0: case 3: g_dlistVtxSize += 2; break;
                case 1: case 4: g_dlistVtxSize += 3; break;
                case 2: case 5: g_dlistVtxSize += 4; break;
                }
            }
            break;
        case 255: return;
        default:
            DebugPrintf(messages + 0xbc);
            g_dlistVtxSize = 0;
            return;
        }
    }
}
#pragma pop
