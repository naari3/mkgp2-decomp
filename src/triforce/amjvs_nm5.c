#include <triforce/amjvs_internal.h>

static inline void UpdateErrorStats(BOOL filter) {
    s32 n;
    OSSemaphore* sem = &Mgr.sem;
    JvsStats* st;
    JvsEvent ev;
    u32 i;
    JvsMgr* m;

    OSWaitSemaphore(sem);
    m = &Mgr;
    for (i = 0; i < 16; i++) {
        m->node[i].err.count = 0;
    }
    if (Jvs_GetEventCount() != 0) {
        for (n = Jvs_GetEventCount(); n > 0; n--) {
            ev = Jvs_PopEvent();
            if (!filter || !((ev.node == 0 && ev.cmd == 0xF0 && (ev.err & 8)) ||
                             (ev.node == 0 && ev.cmd == 0xF1 && (ev.err & 8)) || (ev.cmd == 0x15 && (ev.err & 0x40))))
            {
                st = &Mgr.node[ev.node].err;
                st->total++;
                st->count++;
            }
        }
    }
    for (i = 0; i < 16; m = (JvsMgr*)((u8*)m + sizeof(JvsMgrNode)), i++) {
        st = &m->node[0].err;
        if (st->count > 0) {
            st->runs++;
            st->streak++;
        } else {
            st->streak = 0;
        }
    }
    OSSignalSemaphore(sem);
}

void AmJvs_UpdateErrorStats(BOOL filter) {
    UpdateErrorStats(filter);
}
