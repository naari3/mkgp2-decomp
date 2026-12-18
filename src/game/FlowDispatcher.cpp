#include "game/FlowDispatcher_private.h"

/* .rodata 0x802E89A0..0x802E8F38: a float table, the build stamp and the
 * dispatcher's debug messages (read as offsets from lbl_802E89A0 and from
 * FlowDispatcher_Create_rodata_802E8DBC). */
extern "C" {
extern const float lbl_802E89A0[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};
extern const char lbl_802E8D9C[] = "BUILD Feb  6 2007 : 08:25:20";
extern const char FlowDispatcher_Create_rodata_802E8DBC[380] =
    "application\n\0\0\0\0"
    "return main menu\n\0\0\0"
    "--- construct before ---\n\0\0\0"
    "--- construct after ---\n\0\0\0\0"
    "JOB    ave  %f\0\0"
    "DRAW   ave  %f\0\0"
    "RENDER ave  %f\0\0"
    "SYNC        %f\0\0"
    "ALL         %f\0\0"
    "clRom          %04d\0"
    "cLNormal3DWrap %04d\0"
    "all alloc memory %d[kb]\0"
    "max alloc memory %d[kb]\0"
    "memory block     %d\0"
    "all %2.5f\0\0\0"
    "CARD REMAIN %d\n\0"
    "draw after 0\n\0\0\0"
    "run after 0\n\0\0\0\0"
    "end of application\n\0"
    "jump to test mode\n\0"
    "";
}

extern "C" void Flow_TransitionTo(FlowDispatcher *self, int index)
{
    const char *text = (const char *)lbl_802E89A0;
    if (self->currentIndex != -4) {
        if (self->current) {
            delete self->current;
        }
    }
    SpriteHandlePool_GC();
    SpriteHandle_ResetAll();
    SceneFlow_DefaultGetZero(-2);
    SceneFlow_InitCleanupList();
    ++self->cleanupTag;
    SceneFlow_SetCleanupTag(self->cleanupTag);
    if (index == -4) {
        DebugPrintf(text + 0x42c);
        self->currentIndex = -4;
        self->current = self->menu;
    } else {
        if (index == -1) {
            int next = self->currentIndex + 1;
            int count = self->count;
            FlowEntry *entries = self->entries;
            for (;;) {
                next %= count;
                if (entries[next].create) {
                    self->currentIndex = next;
                    break;
                }
                ++next;
            }
        } else {
            self->currentIndex = index;
        }
        DebugPrintf(text + 0x440);
        int size = HeapStats_DumpForTag(lbl_806D2264, 0);
        DebugPrintf(self->entries[self->currentIndex].name);
        self->current = self->entries[self->currentIndex].create();
        DebugPrintf(text + 0x45c);
        HeapStats_DumpForTag(lbl_806D2264, size);
    }
}

#include "game/types/PlayerData.h"
extern "C" {
float MetricsTable_Get(int);
float Profiler_DrawBar(int, int, int);
void OverlayText(int, int, int, const char *, ...);
int clRom_GetActiveCount();
int cLNormal3DWrap_Mgr_GetPeakActiveCount();
void MemoryHeap_GetStats(void *, int *, int *, int *);
extern void *__OSCurrHeap;
extern const float lbl_806D2268;
extern float lbl_806D226C, lbl_806D2270;
extern const char *lbl_806D2260;
extern PlayerData g_playerData;
void ClSound_DrawDebugEvents();
void DebugOverlay_DumpPcbState();
void DebugOverlay_KartPhysicsForLocalPlayer();
}
extern "C" void DebugOverlay_Dispatch(FlowDispatcher *self)
{
    const char *text = (const char *)lbl_802E89A0;
    float frame;
    float update;
    float draw;
    float other;
    int total, used, count;
    switch (self->overlay) {
    case 1:
        frame = MetricsTable_Get(0);
        update = MetricsTable_Get(6);
        draw = MetricsTable_Get(2);
        other = MetricsTable_Get(21);
        ++self->frames;
        self->total[0] += update;
        self->total[1] += draw;
        self->total[2] += frame - (update + draw);
        OverlayText(1, 0, 2, text + 0x478, self->average[0]);
        OverlayText(1, 0, 3, text + 0x488, self->average[1]);
        OverlayText(1, 0, 4, text + 0x498, self->average[2]);
        OverlayText(1, 0, 5, text + 0x4a8, other);
        OverlayText(1, 0, 6, text + 0x4b8, frame);
        if (self->frames >= 60) {
            self->average[0] = self->total[0] / self->frames;
            self->average[1] = self->total[1] / self->frames;
            self->average[2] = self->total[2] / self->frames;
            self->frames = 0;
            self->total[0] = 0.0f;
            self->total[1] = 0.0f;
            self->total[2] = 0.0f;
        }
        break;
    case 2:
        Profiler_DrawBar(2, 0, 16);
        Profiler_DrawBar(2, 1, 21);
        Profiler_DrawBar(2, 2, 20);
        Profiler_DrawBar(2, 5, 36);
        Profiler_DrawBar(2, 6, 37);
        Profiler_DrawBar(2, 7, 13);
        Profiler_DrawBar(2, 8, 38);
        Profiler_DrawBar(2, 9, 40);
        Profiler_DrawBar(2, 10, 39);
        Profiler_DrawBar(2, 11, 19);
        Profiler_DrawBar(2, 12, 15);
        OverlayText(1, 2, 16, text + 0x4c8, clRom_GetActiveCount());
        OverlayText(1, 2, 17, text + 0x4dc, cLNormal3DWrap_Mgr_GetPeakActiveCount());
        break;
    case 3:
        Profiler_DrawBar(2, 0, 22);
        Profiler_DrawBar(2, 1, 23);
        Profiler_DrawBar(2, 2, 24);
        break;
    case 4:
        Profiler_DrawBar(2, 0, 25);
        Profiler_DrawBar(2, 1, 26);
        Profiler_DrawBar(2, 2, 27);
        Profiler_DrawBar(2, 4, 43);
        Profiler_DrawBar(2, 5, 44);
        Profiler_DrawBar(2, 6, 45);
        Profiler_DrawBar(2, 8, 41);
        Profiler_DrawBar(2, 9, 42);
        Profiler_DrawBar(2, 11, 46);
        break;
    case 5:
        Profiler_DrawBar(2, 0, 28);
        Profiler_DrawBar(2, 1, 29);
        Profiler_DrawBar(2, 2, 30);
        break;
    case 6:
        Profiler_DrawBar(2, 0, 31);
        Profiler_DrawBar(2, 1, 32);
        Profiler_DrawBar(2, 2, 33);
        Profiler_DrawBar(2, 3, 34);
        Profiler_DrawBar(2, 4, 35);
        break;
    case 7:
        MemoryHeap_GetStats(__OSCurrHeap, &total, &used, &count);
        total /= 1024;
        used /= 1024;
        OverlayText(1, 0, 2, text + 0x4f0, total);
        OverlayText(1, 0, 3, text + 0x508, used);
        OverlayText(1, 0, 4, text + 0x520, count);
        break;
    case 8:
        Profiler_DrawBar(2, 0, 7);
        Profiler_DrawBar(2, 1, 8);
        Profiler_DrawBar(2, 2, 11);
        Profiler_DrawBar(2, 3, 9);
        Profiler_DrawBar(2, 4, 10);
        break;
    case 9: {
        float accumulated;
        float drawTime;
        accumulated = lbl_806D2268;
        Profiler_DrawBar(2, 0, 16);
        accumulated += Profiler_DrawBar(2, 1, 21);
        accumulated += Profiler_DrawBar(2, 2, 20);
        accumulated += Profiler_DrawBar(2, 3, 36);
        accumulated += Profiler_DrawBar(2, 4, 37);
        accumulated += Profiler_DrawBar(2, 5, 13);
        accumulated += Profiler_DrawBar(2, 6, 38);
        accumulated += Profiler_DrawBar(2, 7, 31);
        accumulated += Profiler_DrawBar(2, 8, 32);
        accumulated += Profiler_DrawBar(2, 9, 33);
        drawTime = Profiler_DrawBar(2, 10, 22);
        accumulated += drawTime;
        accumulated += Profiler_DrawBar(2, 11, 23);
        accumulated += Profiler_DrawBar(2, 12, 25);
        accumulated += Profiler_DrawBar(2, 13, 26);
        accumulated += Profiler_DrawBar(2, 14, 28);
        accumulated += Profiler_DrawBar(2, 15, 29);
        accumulated += Profiler_DrawBar(2, 16, 40);
        accumulated += Profiler_DrawBar(2, 17, 39) - lbl_806D226C * (lbl_806D2270 * drawTime);
        OverlayText(1, 2, 20, text + 0x534, accumulated);
        break;
    }
    case 10: ClSound_DrawDebugEvents(); break;
    case 11: DebugOverlay_DumpPcbState(); break;
    case 12: DebugOverlay_KartPhysicsForLocalPlayer(); break;
    case 13:
        OverlayText(1, 2, 2, lbl_806D2260);
        OverlayText(1, 2, 3, text + 0x540, g_playerData.playsLeft);
        break;
    }
}

/* ---- FlowDispatcher_Dtor.cpp ---- */
extern "C" void MemoryManager_TimedFree(void *p);

#include "game/types/FlowObject.h"

#include "game/types/FlowDispatcher.h"

/* 0x8002C554: deleting destructor of the flow dispatcher. */
extern "C" FlowDispatcher *FlowDispatcher_Dtor(FlowDispatcher *self, short flag)
{
    if (self != 0) {
        if (self->current != 0) {
            delete self->current;
        }
        if (self->menu != 0) {
            delete self->menu;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

/* ---- MainGameLoop.cpp ---- */
#pragma push
#pragma use_lmw_stmw on
#include "game/types/reg_args.h"
#include "game/FlowDispatcher_private.h"
#include "game/CreditHud.h"
extern "C" {
extern const float lbl_806D2280;
extern unsigned char g_pcbLinkError;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
void MetricsTable_ResetAll();
void Sci2Card_PollAndAdvanceState();
void Frame_Begin();
void Scene_Draw(FlowObject *);
void Frame_PostDraw_BackupBuffer();
int Vtable_CallSlot2(FlowObject *);
void GXDrawDone();
void Flow_TransitionTo(FlowDispatcher *, int);
void DebugOverlay_Dispatch(FlowDispatcher *);
void Timer_Decrement();
void PCBComm_Process(int, int);
void Frame_PostDrawOverlay();
void Frame_UpdatePerFrameState();
unsigned char ServiceButton_Handler();
void Profiler_ResetWriteIndex();
void *GetInputManager();
int WrapInRange(int, int, int);
void *StrPcb_GetInstance();
unsigned char BootConfigFlag_Get();
const char *StrPcb_GetErrorCodeString(void *);
unsigned char StrPcb_HasError(void *);
unsigned char StrPcb_GetCommErrorFlag(void *);
void DrawLinkErrorOverlay();
void CardTaskWelcome_DrawStatus(REG_ARGS1(void *unused));
void CreditHud_Draw(CreditHud *);
void SpriteHandle_DrawSingleLayer(int);
void SprSlot_ClearAll();
void Game_Shutdown();
}
#include "game/types/clInputInterface.h"
extern "C" clInputInterface *InputMgr_GetPlayer(void *, unsigned int);
#include "game/types/ScopedTimer.h"
extern "C" void MainGameLoop(FlowDispatcher *self)
{
    const char *text = (const char *)lbl_802E89A0;
    unsigned char error = 0;
    while (!error) {
        DebugOverlay_Dispatch(self);
        MetricsTable_ResetAll();
        Sci2Card_PollAndAdvanceState();
        {
            ScopedTimer frame(0);
            Frame_Begin();
            {
                ScopedTimer draw(2);
                Scene_Draw(self->current);
                SpriteHandlePool_GC();
                if (!self) DebugPrintf(text + 0x550);
            }
            Frame_PostDraw_BackupBuffer();
            {
                ScopedTimer update(6);
                int next = Vtable_CallSlot2(self->current);
                if (!self) DebugPrintf(text + 0x560);
                if (next != -2) {
                    if (next == -3) {
                        DebugPrintf(text + 0x570);
                        break;
                    }
                    GXDrawDone();
                    Flow_TransitionTo(self, next);
                }
            }
            Timer_Decrement();
            PCBComm_Process(1, 1);
            error = g_pcbLinkError;
        }
        Frame_PostDrawOverlay();
        {
            ScopedTimer update(6);
            Frame_UpdatePerFrameState();
            if (ServiceButton_Handler() == 1) {
                DebugPrintf(text + 0x584);
                break;
            }
            {
                ScopedTimer draw(2);
                Profiler_ResetWriteIndex();
            }
            if (g_backupData.debugDisplay) {
                clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
                int change = 0;
                if (input->IsPressed(0x40) == 1) change = -1;
                else if (input->IsPressed(0x80) == 1) change = 1;
                self->overlay = WrapInRange(self->overlay + change, 0, 13);
            }
        }
        void *pcb = StrPcb_GetInstance();
        if (pcb && BootConfigFlag_Get() == 1) {
            StrPcb_GetErrorCodeString(pcb);
            if (StrPcb_HasError(pcb) == 1) error = 1;
            if (StrPcb_GetCommErrorFlag(pcb) == 1) error = 1;
        }
    }
    if (error == 1) {
        SpriteHandle_ResetAll();
        CreditHud *hud = new CreditHud(0);
        do {
            Frame_Begin();
            if (g_pcbLinkError) DrawLinkErrorOverlay();
            else CardTaskWelcome_DrawStatus(REG_ARGS1(0)); /* the callee ignores its parameter */
            hud->Update();
            CreditHud_Draw(hud);
            for (int i = 0; i < 8; ++i) SpriteHandle_DrawSingleLayer(i);
            SprSlot_ClearAll();
            SpriteHandlePool_GC();
            Frame_PostDraw_BackupBuffer();
            if (g_pcbLinkError) {
                Timer_Decrement();
                PCBComm_Process(1, 1);
            }
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
        } while (!InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x1000));
        delete hud;
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
    }
    Game_Shutdown();
}
#pragma pop

/* ---- FlowDispatcher_Create ---- */
/* FlowDispatcher_Create (0x8002CB80). ~ScopedTimer stays inline (inlined in
 * MainGameLoop); MainGameLoop's cleanup actions reference it, so its one
 * out-of-line copy (0x8002CCD8) is emitted after FlowDispatcher_Create. */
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
extern "C" void MemoryManager_TimedFree(void *);
extern "C" unsigned long OSGetTick(void);
extern "C" void Profiler_RecordFrame(int, float);

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */

#include "game/types/FlowEntry.h"

struct SeqMenuScene {
    char pad[0x14];
    SeqMenuScene(FlowEntry *entries);
};

#include "game/types/FlowDispatcher.h"

inline FlowDispatcher::FlowDispatcher(FlowEntry *t, int s) {
    entries = t;
    currentIndex = s;
    DebugPrintf(FlowDispatcher_Create_rodata_802E8DBC);
    HeapStats_DumpForTag(lbl_806D2264, 0);
    menu = (FlowObject *)new SeqMenuScene(entries);
    if (s == -4) {
        current = menu;
    } else {
        current = entries[currentIndex].create();
    }
    for (count = 0; entries[count].create != 0; count++) {
    }
    overlay = 0;
    total[0] = lbl_806D2268;
    total[1] = lbl_806D2268;
    total[2] = lbl_806D2268;
    average[0] = lbl_806D2268;
    average[1] = lbl_806D2268;
    average[2] = lbl_806D2268;
    frames = 0;
    cleanupTag = 0;
    HeapStats_DumpForTag(lbl_806D2264, 0);
    DebugPrintf(FlowDispatcher_Create_rodata_802E8DBC);
    DebugLog_LvIdMsg(0, 0, lbl_806D2264);
}

extern "C" FlowDispatcher *g_flowDispatcher;

extern "C" FlowDispatcher *FlowDispatcher_Create(FlowEntry *table, int start) {
    if (g_flowDispatcher == 0) {
        g_flowDispatcher = new FlowDispatcher(table, start);
    }
    return g_flowDispatcher;
}

