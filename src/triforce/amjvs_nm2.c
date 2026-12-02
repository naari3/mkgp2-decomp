#include <triforce/amjvs_internal.h>

s32 AmJvs_DecCoinNoLock(s32 node, u8 idx, s16 v) {
    u8* count = Jvs_GetNodeCountPtr();
    JvsNode* nodes = Jvs_GetNodes();
    JvsMgrNode* m;
    u32 used;
    s16* p;

    if (node < 1 || node > *count) {
        return 1;
    }
    if (nodes[node].coinSlots == 0 || (u8)idx < 1 || (u8)idx > (u32)(nodes[node].coinSlots + nodes[node].cardSlots)) {
        return 1;
    }
    m = &Mgr.node[node];
    if ((m->flags & 0x10000) || m->used + 2 > 0x100) {
        return 4;
    }
    m->flags |= 0x10000;
    used = m->used;
    m->used = used + 2;
    p = (s16*)&m->buf[used];
    m->arg[16] = idx;
    m->data[16] = p;
    *p = v;
    return 0;
}
