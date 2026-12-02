/* FlowDispatcher_Create (0x8002CB80) and ~ScopedTimer (0x8002CCD8).
 * ~ScopedTimer is defined in game/FlowScopedTimer.h, included before
 * FlowDispatcher_Create: it is generated first (its extab entry is first)
 * and under -sym on its .text follows this file's. */
#include "game/types/size_t.h"
extern "C" const char lbl_806D2264[4];
/* === extracted from auto_FlowDispatcher_Creat_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
void *operator new(size_t size);
void operator delete(void *p);
extern "C" void DebugLog_LvIdMsg(int lv, int id, const char *msg);
extern "C" void DebugPrintf(const char *fmt, ...);
extern "C" void HeapStats_DumpForTag(const char *tag, int flag);
extern "C" void MemoryManager_TimedFree(void *);
extern "C" unsigned int OSGetTick(void);
extern "C" void Profiler_RecordFrame(int, float);

/* --- extern decls: sda21-referenced data --- */
extern "C" const float lbl_806D2268;
extern "C" float lbl_806D2280;
extern "C" unsigned int lbl_806D2288;

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
extern "C" const char FlowDispatcher_Create_rodata_802E8DBC[];

#include "game/types/FlowEntry.h"

struct SeqMenuScene {
    char pad[0x14];
    SeqMenuScene(FlowEntry *entries);
};

struct FlowDispatcher {
    FlowEntry *table;
    int start;
    void *current;
    int count;
    SeqMenuScene *menu;
    int f14;
    float v18[3];
    float v24[3];
    int f30;
    int f34;

    FlowDispatcher(FlowEntry *t, int s) {
        table = t;
        start = s;
        DebugPrintf(FlowDispatcher_Create_rodata_802E8DBC);
        HeapStats_DumpForTag(lbl_806D2264, 0);
        menu = new SeqMenuScene(table);
        if (s == -4) {
            current = menu;
        } else {
            current = table[start].create();
        }
        for (count = 0; table[count].create != 0; count++) {
        }
        f14 = 0;
        v24[0] = lbl_806D2268;
        v24[1] = lbl_806D2268;
        v24[2] = lbl_806D2268;
        v18[0] = lbl_806D2268;
        v18[1] = lbl_806D2268;
        v18[2] = lbl_806D2268;
        f30 = 0;
        f34 = 0;
        HeapStats_DumpForTag(lbl_806D2264, 0);
        DebugPrintf(FlowDispatcher_Create_rodata_802E8DBC);
        DebugLog_LvIdMsg(0, 0, lbl_806D2264);
    }
};

extern "C" FlowDispatcher *FlowDispatcher_Create_bss_806D0F80;

#include "game/FlowScopedTimer.h"

#pragma exceptions on
extern "C" FlowDispatcher *FlowDispatcher_Create(FlowEntry *table, int start) {
    if (FlowDispatcher_Create_bss_806D0F80 == 0) {
        FlowDispatcher_Create_bss_806D0F80 = new FlowDispatcher(table, start);
    }
    return FlowDispatcher_Create_bss_806D0F80;
}
#pragma exceptions reset
