#include "game/InputButtons.h"
#include "game/sprite/Sprite.h"
#include "game/TCPConn.h"
#include "game/clsound/ClSound.h"
#include "game/FlowDispatcher_private.h"

/* .rodata 0x802E89A0..0x802E8F38: the shared speed curve table, the build
 * stamp, the label the constructor prints, then the string literals of the
 * functions. The label is a named object: the constructor loads it by its
 * own address, not through the section base the literals use, and it lies
 * ahead of the literals of functions generated before the constructor. */
#include "game/speed_curves.h"
extern "C" {
extern const char *const g_buildStampLabel;
const char *const g_buildStampLabel = "BUILD Feb  6 2007 : 08:25:20";
extern "C" const char g_emptyLabel[] = "";
static const char s_applicationLabel[] = "application\n";
}

#include "game/types/PlayerData.h"
extern "C" {
#include "game/Metrics.h"
#include "game/Profiler.h"
#include "game/clRom.h"
#include "game/cLNormal3DWrap.h"
#include "game/OSAlloc_Game.h"
#include "game/PCBCheck.h"
#include "game/car.h"
}

#include "game/types/operator_new.h"

#include "game/types/clJobRunner.h"

#include "game/types/FlowDispatcher.h"

#include "game/CreditHud.h"
extern "C" {
#include "game/types/BackupData.h"
#include "game/Sci2CardRW.h"
#include "game/BootDispatcher.h"
#include "game/clJobRunner.h"
#include "dolphin/gx/GXManage.h"
void Flow_TransitionTo(FlowDispatcher *, int);
void DebugOverlay_Dispatch(FlowDispatcher *);
unsigned char ServiceButton_Handler(void);
struct InputManager;
#include "game/WrapInRange.h"
#include "game/StrPcbDevice.h"
unsigned char BootDeviceCheck_Get(void);
void StrPcb_DrawErrorScreen(void); /* no header declares it */
#include "game/SpriteHandle.h"
}
#include "game/types/clInputInterface.h"
#include "game/InputMgr.h"
#include "game/types/ScopedTimer.h"

#include "game/types/size_t.h"

extern "C" const char g_emptyLabel[];

#include "game/types/FlowEntry.h"

#include "game/types/clMenu.h"

extern "C" { FlowDispatcher *g_flowDispatcher; }

/* What a scene's Update returns besides the flow entry to go to. */
enum FlowJump {
    FLOWJUMP_NEXT = -1, /* the next entry with a scene */
    FLOWJUMP_STAY = -2,
    FLOWJUMP_END = -3,  /* end the application */
    FLOWJUMP_MENU = -4  /* the debug sequence menu */
};

/* Runs flow table `table` from row start (FLOWJUMP_MENU: the debug
 * sequence menu first), counts its rows and clears the frame-time statistics. */
inline FlowDispatcher::FlowDispatcher(const FlowEntry *table, int start) {
    entries = table;
    currentIndex = start;
    DebugPrintf(s_applicationLabel);
    HeapStats_DumpForTag(g_emptyLabel, 0);
    menu = new clMenu((MenuEntry *)entries);
    if (start == FLOWJUMP_MENU) {
        current = menu;
    } else {
        current = entries[currentIndex].create();
    }
    for (count = 0; entries[count].create != 0; count++) {
    }
    overlay = 0;
    total[0] = 0.0f;
    total[1] = 0.0f;
    total[2] = 0.0f;
    average[0] = 0.0f;
    average[1] = 0.0f;
    average[2] = 0.0f;
    frames = 0;
    cleanupTag = 0;
    HeapStats_DumpForTag(g_emptyLabel, 0);
    DebugPrintf(s_applicationLabel);
    DebugLog_LvIdMsg(0, 0, g_emptyLabel);
}

/* FlowDispatcher_Create (0x8002CB80). ~ScopedTimer stays inline (inlined in
 * MainGameLoop); MainGameLoop's cleanup actions reference it, so its one
 * out-of-line copy (0x8002CCD8) is emitted after FlowDispatcher_Create. */
extern "C" FlowDispatcher *FlowDispatcher_Create(const FlowEntry *table, int start) {
    if (g_flowDispatcher == 0) {
        g_flowDispatcher = new FlowDispatcher(table, start);
    }
    return g_flowDispatcher;
}

/* The game's main loop. Each frame draws and then updates the current
 * scene (Scene_Update returns enum FlowJump or
 * the flow entry to go to), runs the PCB link and the per-frame state, and
 * with the debug display option on lets player 0 page through the debug
 * overlays. It leaves for test mode on the service button; on a link or
 * steering board error it shows the error until TEST is pressed. Then
 * Game_Shutdown. */
extern "C" void MainGameLoop(FlowDispatcher *self)
{
    unsigned char error = 0;
    while (!error) {
        DebugOverlay_Dispatch(self);
        MetricsTable_ResetAll();
        CardPrint_TickResults();
        {
            ScopedTimer frame(METRIC_SYSTEM);
            Frame_Begin();
            {
                ScopedTimer draw(METRIC_DRAW);
                Scene_Draw(self->current);
                SpriteHandlePool_GC();
                if (!self) DebugPrintf("draw after 0\n");
            }
            Frame_PostDraw_BackupBuffer();
            {
                ScopedTimer update(METRIC_NOWJOB);
                int next = Scene_Update(self->current);
                if (!self) DebugPrintf("run after 0\n");
                if (next != FLOWJUMP_STAY) {
                    if (next == FLOWJUMP_END) {
                        DebugPrintf("end of application\n");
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
            ScopedTimer update(METRIC_NOWJOB);
            Frame_UpdatePerFrameState();
            if (ServiceButton_Handler() == 1) {
                DebugPrintf("jump to test mode\n");
                break;
            }
            {
                ScopedTimer draw(METRIC_DRAW);
                Profiler_ResetWriteIndex();
            }
            if (g_backupData.options.debugDisplay) {
                clInputInterface *input = GetInputManager()->GetPlayer(0);
                int change = 0;
                if (input->IsPressed(0x40) == 1) change = -1;
                else if (input->IsPressed(0x80) == 1) change = 1;
                self->overlay = WrapInRange(self->overlay + change, 0, 13);
            }
        }
        StrPcb *pcb = StrPcb_GetInstance();
        if (pcb && BootDeviceCheck_Get() == 1) {
            pcb->GetErrorCodeString();
            if (pcb->HasError() == 1) error = 1;
            if (pcb->GetCommErrorFlag() == 1) error = 1;
        }
    }
    if (error == 1) {
        SpriteHandle_ResetAll();
        CreditHud *hud = new CreditHud(0);
        do {
            Frame_Begin();
            if (g_pcbLinkError) DrawLinkErrorOverlay();
            else StrPcb_DrawErrorScreen();
            hud->Update();
            hud->Draw();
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
        } while (!GetInputManager()->GetPlayer(0)->IsPressed(INPUT_TEST));
        delete hud;
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
    }
    Game_Shutdown();
}

FlowDispatcher::~FlowDispatcher()
{
    if (current != 0) {
        delete current;
    }
    if (menu != 0) {
        delete menu;
    }
}

/* The debug overlay chosen with self->overlay (0: none): 1 job, draw and
 * render times (averaged over 60 frames), 2 to 6 and 8 profiler bars (the
 * main systems, karts, effects, items, the map, the programmers' own
 * timers), 7 heap use, 9 the main bars with their sum, 10 sound events,
 * 11 the PCB link, 12 the local kart's physics, 13 the build stamp and the
 * card's plays left. */
extern "C" void DebugOverlay_Dispatch(FlowDispatcher *self)
{
    float frame;
    float update;
    float draw;
    float other;
    long total, used, count;
    switch (self->overlay) {
    case 1:
        frame = MetricsTable_Get(METRIC_SYSTEM);
        update = MetricsTable_Get(METRIC_NOWJOB);
        draw = MetricsTable_Get(METRIC_DRAW);
        other = MetricsTable_Get(METRIC_BACKUPBUFFER);
        ++self->frames;
        self->total[0] += update;
        self->total[1] += draw;
        self->total[2] += frame - (update + draw);
        OverlayText(1, 0, 2, "JOB    ave  %f", self->average[0]);
        OverlayText(1, 0, 3, "DRAW   ave  %f", self->average[1]);
        OverlayText(1, 0, 4, "RENDER ave  %f", self->average[2]);
        OverlayText(1, 0, 5, "SYNC        %f", other);
        OverlayText(1, 0, 6, "ALL         %f", frame);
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
        Profiler_DrawBar(2, 0, METRIC_GRCHK);
        Profiler_DrawBar(2, 1, METRIC_BACKUPBUFFER);
        Profiler_DrawBar(2, 2, METRIC_DRAWMAN);
        Profiler_DrawBar(2, 5, METRIC_ITEMBOX);
        Profiler_DrawBar(2, 6, METRIC_COIN);
        Profiler_DrawBar(2, 7, METRIC_SPRITE);
        Profiler_DrawBar(2, 8, METRIC_NETWORK);
        Profiler_DrawBar(2, 9, METRIC_PLAYER);
        Profiler_DrawBar(2, 10, METRIC_ENEMY);
        Profiler_DrawBar(2, 11, METRIC_ALLOC);
        Profiler_DrawBar(2, 12, METRIC_ANIM);
        OverlayText(1, 2, 16, "clRom          %04d", clRom_GetPeakCount());
        OverlayText(1, 2, 17, "cLNormal3DWrap %04d", cLNormal3DWrap_Mgr_GetPeakActiveCount());
        break;
    case 3:
        Profiler_DrawBar(2, 0, METRIC_KART_EXEC);
        Profiler_DrawBar(2, 1, METRIC_KART_DRAW);
        Profiler_DrawBar(2, 2, METRIC_KART_MOTION);
        break;
    case 4:
        Profiler_DrawBar(2, 0, METRIC_EFFECT_EXEC);
        Profiler_DrawBar(2, 1, METRIC_EFFECT_DRAW);
        Profiler_DrawBar(2, 2, METRIC_EFFECT_MOTION);
        Profiler_DrawBar(2, 4, METRIC_SCREFF_EXEC);
        Profiler_DrawBar(2, 5, METRIC_SCREFF_DRAW);
        Profiler_DrawBar(2, 6, METRIC_SCREFF_CAPTURE);
        Profiler_DrawBar(2, 8, METRIC_DRAWMAN_ENTRY);
        Profiler_DrawBar(2, 9, METRIC_DRAWMAN_DRAW);
        Profiler_DrawBar(2, 11, METRIC_NODE_SHARE);
        break;
    case 5:
        Profiler_DrawBar(2, 0, METRIC_ITEM_EXEC);
        Profiler_DrawBar(2, 1, METRIC_ITEM_DRAW);
        Profiler_DrawBar(2, 2, METRIC_ITEM_MOTION);
        break;
    case 6:
        Profiler_DrawBar(2, 0, METRIC_MAP_EXEC);
        Profiler_DrawBar(2, 1, METRIC_MAP_DRAW);
        Profiler_DrawBar(2, 2, METRIC_MAP_EFFECT);
        Profiler_DrawBar(2, 3, METRIC_MAP_OBJ_EXEC);
        Profiler_DrawBar(2, 4, METRIC_MAP_OBJ_DRAW);
        break;
    case 7:
        MemoryHeap_GetStats(__OSCurrHeap, &total, &used, &count);
        total /= 1024;
        used /= 1024;
        OverlayText(1, 0, 2, "all alloc memory %d[kb]", total);
        OverlayText(1, 0, 3, "max alloc memory %d[kb]", used);
        OverlayText(1, 0, 4, "memory block     %d", count);
        break;
    case 8:
        Profiler_DrawBar(2, 0, METRIC_MIYOSHI);
        Profiler_DrawBar(2, 1, METRIC_YAMANA);
        Profiler_DrawBar(2, 2, METRIC_MIYAZAKI);
        Profiler_DrawBar(2, 3, METRIC_HIDAKA);
        Profiler_DrawBar(2, 4, METRIC_YOKOME);
        break;
    case 9: {
        float accumulated;
        float drawTime;
        accumulated = 0.0f;
        Profiler_DrawBar(2, 0, METRIC_GRCHK);
        accumulated += Profiler_DrawBar(2, 1, METRIC_BACKUPBUFFER);
        accumulated += Profiler_DrawBar(2, 2, METRIC_DRAWMAN);
        accumulated += Profiler_DrawBar(2, 3, METRIC_ITEMBOX);
        accumulated += Profiler_DrawBar(2, 4, METRIC_COIN);
        accumulated += Profiler_DrawBar(2, 5, METRIC_SPRITE);
        accumulated += Profiler_DrawBar(2, 6, METRIC_NETWORK);
        accumulated += Profiler_DrawBar(2, 7, METRIC_MAP_EXEC);
        accumulated += Profiler_DrawBar(2, 8, METRIC_MAP_DRAW);
        accumulated += Profiler_DrawBar(2, 9, METRIC_MAP_EFFECT);
        drawTime = Profiler_DrawBar(2, 10, METRIC_KART_EXEC);
        accumulated += drawTime;
        accumulated += Profiler_DrawBar(2, 11, METRIC_KART_DRAW);
        accumulated += Profiler_DrawBar(2, 12, METRIC_EFFECT_EXEC);
        accumulated += Profiler_DrawBar(2, 13, METRIC_EFFECT_DRAW);
        accumulated += Profiler_DrawBar(2, 14, METRIC_ITEM_EXEC);
        accumulated += Profiler_DrawBar(2, 15, METRIC_ITEM_DRAW);
        accumulated += Profiler_DrawBar(2, 16, METRIC_PLAYER);
        accumulated += Profiler_DrawBar(2, 17, METRIC_ENEMY) - 5.0f * (0.16666667f * drawTime);
        OverlayText(1, 2, 20, "all %2.5f", accumulated);
        break;
    }
    case 10: ClSound_DrawDebugEvents(); break;
    case 11: DebugOverlay_DumpPcbState(); break;
    case 12: DebugOverlay_KartPhysicsForLocalPlayer(); break;
    case 13:
        OverlayText(1, 2, 2, g_buildStampLabel);
        OverlayText(1, 2, 3, "CARD REMAIN %d\n", g_playerData.playsLeft);
        break;
    }
}

/* Leaves the current scene (freeing its sprites and cleanup list) and
 * starts flow entry index, the next entry with a scene, or the debug menu
 * (enum FlowJump), printing the heap use around its construction. */
extern "C" void Flow_TransitionTo(FlowDispatcher *self, int index)
{
    if (self->currentIndex != FLOWJUMP_MENU) {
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
    if (index == FLOWJUMP_MENU) {
        DebugPrintf("return main menu\n");
        self->currentIndex = FLOWJUMP_MENU;
        self->current = self->menu;
    } else {
        if (index == FLOWJUMP_NEXT) {
            int next = self->currentIndex + 1;
            int count = self->count;
            const FlowEntry *entries = self->entries;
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
        DebugPrintf("--- construct before ---\n");
        int size = HeapStats_DumpForTag(g_emptyLabel, 0);
        DebugPrintf(self->entries[self->currentIndex].name);
        self->current = self->entries[self->currentIndex].create();
        DebugPrintf("--- construct after ---\n");
        HeapStats_DumpForTag(g_emptyLabel, size);
    }
}
