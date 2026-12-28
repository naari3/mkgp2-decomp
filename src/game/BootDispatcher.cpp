/* The boot file, 0x8002CFB8..0x8002F9B4. It starts with the setting flag
 * accessors for the card reader, the camera and the service menu (their
 * bytes stand between the boot variables in .sbss, so they are this
 * file's), then ServiceButton_Handler, the camera and
 * BackupBuffer_InitAsTexture. */
#include "game/InputButtons.h"
#include "game/BootDispatcher.h"
#include <dolphin/os.h>
#include "game/GameIds.h"
#include "game/clstream/ClStream.h"
#include "game/StrPcbDevice.h"
#include "game/clsound/ClSound.h"
#include "game/types/size_t.h"
#include <dolphin/gx/GXEnum.h>
#include "game/TestMenuPage.h"
#include "game/SpriteHandle.h"
#include "game/types/clTestMode.h"
#include <dolphin/gx.h>
#include "triforce/amsys.h"
#include "game/types/BootTimer.h"
#include "game/types/BackupData.h"
#include "game/types/clCallback.h"
#include "game/types/BootHooks.h"
#include "game/types/BootColor.h"

struct BootError {
    unsigned char code[3]; unsigned char pad03;
    unsigned int pad04, enabled;
    unsigned char pad0C[12];
};
struct BootVI { unsigned char pad00[0x48]; BootColor color; };

extern "C" {
#include "game/types/operator_new.h"
#include "game/Debug.h"
#include "game/Profiler.h"
#include "game/types/BootCheckManager.h"
void BootStateStruct_RefreshIfDue(); /* defined below */
#include "dolphin/base/PPCArch.h"
#include "triforce/amboot.h"
int AcLib_Init(int, int, AmOptions *); /* acLib.cpp takes three ints; the third is AmSys_Init's options */
unsigned int AmJvs_GetBaseStatus(); /* triforce/amjvs.h returns unsigned char, and with it the code changes */
const GXRenderModeObj* AmBoot_GetRenderMode(unsigned long i); /* triforce/amboot.h leaves it out */
#include "triforce/amcoin.h"
int AmSys_IsStarted(); /* triforce/amsys.c; triforce/amsys.h leaves it out */
#include "game/acLib.h"
#include "game/SceneFlow.h"
#include "dolphin/os/OSAlloc.h"
void HSD_InitComponent(GXRenderModeObj *); /* initialize.c */
#include <dolphin/vi.h>
#include "game/Backup.h"
#include "game/PlayStats.h"
#include "game/Sci2CardRW.h"
#include "game/InputMgr.h"
#include "game/clInputJAMMA.h"
#include "game/types/InputManager.h"
#include "sysdolphin/baselib/video.h"
#include "game/TextRenderer_Draw.h"

#include "sysdolphin/baselib/initialize.h"
#include "game/types/ZProbe.h"
#include "game/Sci2Card.h"
#include "game/CreditMgr.h"
#include "game/Sci2Card_Status.h"
#include "game/clGame.h"
#include "game/types/clGame.h"
#include "game/TCPConn.h"
#include "dolphin/dvd.h"
#include "triforce/acsocket.h"
#include "triforce/amsrv.h"
unsigned char BootPCBCheck_Poll(void); /* defined int; read as int (PCBCheck.h form) the caller changes */
#include "game/PCBCheck.h"
#include "game/DisplayContext.h"
extern void (*g_dvdLoadCallback)(); /* .sbss 0x806D2238, a stretch no unit owns yet: no owner header */

}
static const char *g_bootNoticeLines[10] = {
    "             NOTICE", "", " THIS GAME IS FOR USE EXCLUSIVELY", "IN JAPAN.",
    " THE SALE,EXPORT,USE OR OPERATION", "OF THIS GAME OUTSIDE OF JAPAN MAY", "BE  A VIOLATION OF INTERNATIONAL", "COPYRIGHT, TRADEMARK AND/OR OTHER",
    "RELATED LAWS SUBJECTING THE VIOL-", "ATOR TO LEGAL PENALTIES."
};
#include "game/types/NamCamCapture.h"
#include "game/speed_curves.h"
extern "C" {
/* The file's zero data, in address order (.bss 0x804FE060, .sbss 0x806D0F88). */
GXTexObj g_backupBufferTexObj;
/* One 640x480 RGB565 frame. */
char g_backupBufferTexture[640 * 480 * 2];
AmInfo g_bootState;

unsigned char g_serviceMenuOpen;
unsigned char g_bootStatsOverlay;
BootCheckManager *g_bootCheckManager;
unsigned char g_cardRwAvailable;
unsigned char g_cameraAvailable;
unsigned char g_cardRwCheckFailed;
unsigned char g_cameraCheckFailed;
unsigned char g_cardRwOff;
unsigned char g_cameraOff;
BootTimer *g_bootTimer;
/* 0 when the boot skips the device check ("no device check"). */
unsigned char g_bootDeviceCheck;
unsigned char g_memoryManagerReady;
BootHooks g_frameHooks = { 0, 0 };
unsigned char g_backupBufferCopyEnabled = 1;
/* One frame, in seconds. */
#define SAFE (1.0f / 60.0f)
/* video.c defines HSD_VIData as HSD_VIInfo; BootVI views only its clear colour
 * (current.vi.clear_clr at 0x48), without the sysdolphin video header. */
extern BootVI HSD_VIData;
BootColor g_frameClearColor = { 0, 0, 0, 0xFF };
extern char *g_bootTextChars;
extern unsigned int g_bootTextCols, g_bootTextRows, g_bootTextCells;

}

#include "game/DebugCardNames.h"
/* Nothing in the game reads this. */
static const unsigned char sUnreadBootBytes[0x10] = {1,42,0,10,1,1,1,1,2,1,1,1,1,1,1,1};
/* The two messages of Frame_PostDraw_BackupBuffer keep their names: as
 * literals they come out behind the "BD ID" strings of the overlay, whose
 * function is compiled first; the target has them ahead (docs/thread_tips.md). */
static const char sBackupBufferAlignError[0x2C] = "clLibrary::backupBuffer error align no 32b\n";
static const char sBackupBufferSizeError[0x30] = "clLibrary::backupBuffer error buffer size over\n";

#ifdef __MWERKS__
#else
#endif

#include "game/types/ScopedTimer.h"
#include "game/BootDispatcher_classes.h"
/* The boot text screen's cell size: width and height are a character cell
 * in pixels (the columns and rows of g_bootTextCols / g_bootTextRows come
 * from them). The first four words are zeroed by the constructor (fieldC
 * not even that) and nothing reads them. */
struct BootTextBuffer {
    unsigned int field0, field4, field8, fieldC, width, height;
    BootTextBuffer() { field4=0; field8=0; width=11; height=14; field0=0; }
};
extern "C" BootTextBuffer *g_bootTextBuffer;

/* Keep this block here: a declaration behind BootDispatcher makes the
 * compiler emit the queued destructors of BootNotice and Stopwatch now, which
 * is where their exception tables are (docs/thread_tips.md). */
extern "C" {
#include "game/OSAlloc_Game.h"
}

extern "C" void CameraAvailable_Set(unsigned char enable); /* also in game/types/nsWakeup.h, which this unit does not include */

/* ASSUMED: a memory report nothing calls (the linker drops it); only its
 * three format strings are left in the target. */
static void DebugLog_MemoryReport(int allKb, int maxKb, int blocks)
{
    DebugPrintf("all alloc memory %d[kb]", allKb);
    DebugPrintf("max alloc memory %d[kb]", maxKb);
    DebugPrintf("memory block     %d", blocks);
}

extern "C" void DebugLog_LvIdMsg(int lv, int id, const char *msg)
{
    DebugPrintf("lv %d id %d msg:%s\n", lv, id, msg);
}

extern "C" int isEnglishVersion(void)
{
    return 0;
}

/* Prints the size, peak use and block count of the current heap. The
 * first line's arguments are in the wrong order for its format (the tag
 * goes to %f). */
extern "C" int HeapStats_DumpForTag(const char *tag, int previous)
{
    long total;
    long used;
    long count;

    DebugPrintf("------------------------------------\n");
    MemoryHeap_GetStats(__OSCurrHeap, &total, &used, &count);
    total /= 1024;
    used /= 1024;
    DebugPrintf("all   %d[kb] %f[Mb] %s\n", total, (float)total / 1024.0f, tag);
    DebugPrintf("max   %d[kb]\n", used);
    DebugPrintf("block %d\n", count);
    return 0;
}

static unsigned char BootState_IsDue(void)
{
    BootTimer *timer = g_bootTimer;
    if ((float)OSTicksToMicroseconds(OSGetTick() - timer->lastTick) / 1000000.0f >= SAFE) {
        return 1;
    }
    return 0;
}

/* ASSUMED: the initial value of the static below. The target sets the word
 * to 0 behind an init guard, and the word stands before the guard, which is
 * the layout of a scalar with a non-constant initialiser (an object with a
 * constructor puts the guard first). Nothing reads the word. */
static void RefreshBootState();

extern "C" void BootStateStruct_RefreshIfDue(void)
{
    static int count = 0;
    if (BootState_IsDue() == 1) {
        RefreshBootState();
    }
}

static void RefreshBootState() {
    AcLib_Update();
    AmInfo *src=AmSys_GetInfo();
    BootTimer *timer=g_bootTimer;
    g_bootState=*src;
    timer->lastTick=OSGetTick();
}

static void SetBootColor(BootColor color) {
    HSD_VIData.color=color;
}

/* The boot sequence before the main loop: the AM libraries, memory, HSD and
 * video, then waits for the system to start, loads the backup and play
 * statistics, sets up input, the steering board (calibration, power, the
 * cabinet number on its outputs) and sound. When the boot was a wake into
 * test mode it stops there with *serviceMode = 1.
 * Otherwise it runs the device checks (steering, card reader, camera;
 * skipped when the JVS base status says so), waits for the network, finds
 * the other cabinets (BootPCBCheck) and shows the boot notice unless the
 * debug display is on. */
extern "C" void BootDispatcher(unsigned char *serviceMode)
{
    g_dvdLoadCallback=BootStateStruct_RefreshIfDue;
    unsigned int hid = PPCMfhid0();
    PPCMthid0(hid | 0x200);
    *serviceMode=0;
    unsigned char service=0;
    GXRenderModeObj *component=0;
    unsigned int bootInfo[64];
    AmBoot_GetSavedRegion(bootInfo);
    int isService = bootInfo[0];
    isService = (unsigned char)(isService == 1);
    if (isService==1) { DebugPrintf("wake test mode\n"); service=1; }
    AmOptions opts;
    memset(&opts,0,24);
    int mode;
    int serviceArg = (int)isService; /* the cast keeps this a copy of its own */
    int enabled = mode = 1;
    opts.coinA=99;
    opts.coinB=99;
    opts.numCoin=enabled;
    opts.clearCoin=enabled;
    if (isService) mode=2;
    if (AcLib_Init(serviceArg, mode, &opts) == 0) {
        component=(GXRenderModeObj *)AmBoot_GetRenderMode((~AmJvs_GetBaseStatus()>>5)&1);
        AmInfo *state=AmSys_GetInfo();
        AmCoin_SetCreditMax(255);
        g_bootState=*state;
    }
    SceneFlow_InitCleanupList();
    SceneFlow_SetCleanupTag(0);
    g_frameHooks.begin=0;
    g_frameHooks.end=0;
    void *hi=OSGetArenaHi();
    OSSetArenaLo(OSInitAlloc(OSGetArenaLo(),hi,2));
    g_memoryManagerReady=1;
    HSD_SetInitParameter(0,0x40000);
    HSD_SetInitParameter(1,2);
    g_cardRwAvailable=0;
    g_cameraAvailable=0;
    g_cameraOff=1;
    g_cardRwOff=1;
    g_cardRwCheckFailed=0;
    g_cameraCheckFailed=0;
    HSD_InitComponent(component);
    VIWaitForRetrace(); VIWaitForRetrace();
    g_bootTimer=new BootTimer;
    while (!AmSys_IsStarted()) {
        Stopwatch wait;
        wait.Start();
        while ((wait.ElapsedSeconds() >= SAFE) == 0) {}
        RefreshBootState();
    }
    GameBoot_Init();
    PlayStats_LoadOrInitForBoot();
    clGame_GetOrCreate();
    if (g_backupData.card.dispenserEmpty==1) Sci2Card_SetDispenserEmpty();
    BackupData *config=&g_backupData;
    CardRwAvailable_Set(config->options.cardRwAvailable);
    CameraAvailable_Set(1);
    CardRwOff_Set(config->options.cardRw ? 0 : 1);
    if (config->options.camera) g_cameraOff = 0;
    else g_cameraOff = 1;
    InputMgr_Init();
    StrPcb_EnsureInstance();
    /* The cast keeps the address in a register instead of folding it into
     * each load. */
    BackupData *calibration = (BackupData *)&g_backupData;
    clInputJAMMA::SetSteeringCalibration(calibration->steerCalib);
    clInputJAMMA::SetAccelCalibration(calibration->accelCalib);
    clInputJAMMA::SetBrakeCalibration(calibration->brakeCalib);
    StrPcb_GetInstance()->SetPositionTarget((short)calibration->posCalib);
    StrPcb_GetInstance()->SetIntensityMode(config->options.steeringPower);
    ClSound_InitSoundSystem();
    clSound_setSystemVolume((unsigned char)((g_backupData.sound.volume<<7)/15));
    ClSound_SetGameVolume((unsigned char)((g_backupData.sound.volume<<7)/15));
    clSound_setAttractVolume((unsigned char)((g_backupData.sound.attractVolume<<7)/15));
    ClStream_SetBus0Volume(g_backupData.sound.soundMode);
    ClStream_SetBus1Volume(g_backupData.sound.soundOption);
    Sci2Card_Singleton_GetOrCreate(0);
    HSD_VISetBlack(0);
    if (!g_bootTextBuffer) {
        g_bootTextBuffer=new BootTextBuffer;
        g_bootTextCols=640/g_bootTextBuffer->width+1;
        g_bootTextRows=480/g_bootTextBuffer->height;
        g_bootTextCells=g_bootTextCols*g_bootTextRows;
        g_bootTextChars=new char[g_bootTextCells];
        memset(g_bootTextChars,0,g_bootTextCells);
    }
    TextRenderer_GetInstance();
    int effect=g_backupData.options.cabinet-1;
    StrPcb_GetInstance()->BeginCabinetIdOutput(effect);
    StrPcb_GetInstance()->DrainInputBuffer();
    if (service==1) {
        *serviceMode=1;
        DebugPrintf("enter test mode\n");
        SpriteHandle_InitSystem();
        return;
    }
    if ((~AmJvs_GetBaseStatus())&1) {
        g_cardRwAvailable=0;
        g_cardRwOff=1;
        g_cameraAvailable=0;
        g_cameraOff=1;
        g_bootDeviceCheck=0;
        DebugPrintf("no device check\n");
    } else g_bootDeviceCheck=1;
    SpriteHandle_InitSystem();
    if (g_bootDeviceCheck==1) {
        unsigned char card=1, other=1;
        if (!g_cardRwAvailable || g_cardRwOff==1) card=0;
        if (!g_cameraAvailable || g_cameraOff==1) other=0;
        g_bootCheckManager=new BootCheckManager(g_backupData.options.steeringPower!=0,card,other);
        int state=g_bootCheckManager->Tick();
        while (state==2) {
            Frame_Begin();
            g_bootCheckManager->RenderOverlay();
            Frame_PostDraw_BackupBuffer();
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            state=g_bootCheckManager->Tick();
            if (ServiceButton_Handler()==1) {
                DebugPrintf("wakeup:: jump to test mode\n");
                state=3;
            }
        }
        if (state==3) Game_Shutdown();
    }
    delete g_bootCheckManager;
    g_bootCheckManager=0;
    SpriteHandle_ResetAll();
    DebugPrintf("dvd location adrs %08x\n",DVDGetFSTLocation());
    for (;;) {
        AmInfo state=*AmSys_GetInfo();
        if (state.netVer[0] && state.netVer[1]) break;
        Stopwatch wait;
        wait.Start();
        while ((wait.ElapsedSeconds() >= SAFE) == 0) {}
        RefreshBootState();
    }
    AcSock_CloseAll(); AmSrv_LinkARequest106(); TCPConn_InitBuffers(); PCBComm_Init();
    SetBootColor(g_frameClearColor);
    BootPCBCheck_Init();
    while (BootPCBCheck_Poll()) {
        Frame_Begin();
        BootPCBCheck_Display();
        Frame_PostDraw_BackupBuffer();
        Timer_Decrement(); PCBComm_Process(1,1);
        Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
        if (ServiceButton_Handler()==1) Game_Shutdown();
    }
    BootPCBCheck_Exit();
    if (!g_backupData.options.debugDisplay) {
        SetSyncTarget(SYNC_BOOT_NOTICE);
        BootNotice notice;
        while (!notice.Done()) {
            Frame_Begin();
            notice.Draw();
            for (int i=0;i<8;++i) SpriteHandle_DrawSingleLayer(i);
            Frame_PostDraw_BackupBuffer();
            Timer_Decrement(); PCBComm_Process(1,1);
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
        }
    }
}

/* Shuts every system down and reboots with 1 in the boot region (the last
 * 256 bytes of the arena), which BootDispatcher reads back as a wake into
 * test mode. */
extern "C" void Game_Shutdown(void)
{
    GXDrawDone();
    PcbComm_Shutdown();
    FreeMediaBuffers();
    delete g_bootCheckManager;
    g_bootCheckManager=0;
    Sci2Card_Shutdown();
    ClSound_Shutdown();
    InputMgr_Shutdown();
    StrPcb_Shutdown();
    if (g_bootTextBuffer) delete g_bootTextBuffer;
    g_bootTextBuffer=0;
    delete[] g_bootTextChars;
    g_bootTextChars=0;
    PlayStats_ShutdownStub();
    Backup_Shutdown();
    delete teSingleton<clGame>::ms_instance;
    teSingleton<clGame>::ms_instance=0;
    AcLib_Shutdown();
    char *tail=(char *)OSGetArenaHi()-256;
    memset(tail,0,256);
    *(int *)tail=1;
    AmBoot_Reboot(0,tail);
}

extern "C" void Frame_Begin(void)
{
    if (g_frameHooks.begin) g_frameHooks.begin->Exec();
    HSD_StartRender(0);
}

/* Ends the frame's 3D drawing, runs the end-of-frame hook and, when
 * enabled, copies the 640 x 480 frame into g_backupBufferTexture (RGB565). */
extern "C" void Frame_PostDraw_BackupBuffer(void)
{
    HSD_EndRender();
    SpriteHandlePool_GC();
    if (g_frameHooks.end) g_frameHooks.end->Exec();
    if (g_backupBufferCopyEnabled==1) {
        ScopedTimer timer(METRIC_BACKUPBUFFER);
        if ((unsigned int)g_backupBufferTexture & 31) {
            DebugPrintf(sBackupBufferAlignError);
            return;
        }
        if (GXGetTexBufferSize(640,480,4,0,0)>0x96000) {
            DebugPrintf(sBackupBufferSizeError);
            return;
        }
        GXSetTexCopySrc(0,0,640,480);
        GXSetTexCopyDst(640,480,GX_TF_RGB565,0);
        GXCopyTex(g_backupBufferTexture,0);
    }
}

/* Ends a frame: the board serials when the boot stats overlay is on, then
 * the draw wait, the Z probes, the copy to the XFB and the retrace. */
extern "C" void Frame_PostDrawOverlay(void)
{
    if (g_bootStatsOverlay==1) {
        OverlayText(1,12,28,"MAIN  BD ID %s",g_bootState.serial);
        OverlayText(1,12,29,"MEDIA BD ID %s",g_bootState.mbSerial);
    }
    GXDrawDone();
    ZProbe_SampleAll();
    SetBootColor(g_frameClearColor);
    HSD_VICopyXFBAsync(0);
    HSD_VIDrawDoneXFBAll();
    VIWaitForRetrace();
    GXInvalidateTexAll();
}

/* The per-frame updates before the scene: the card reader (when present
 * and on), the boot state, input, the cabinet outputs, sound, the delayed
 * backup write and frame counters (FrameUpdate) and the coins. */
extern "C" void Frame_UpdatePerFrameState(void)
{
    struct Sci2Card *card = Sci2Card_Singleton_Get();
    if (card) {
        unsigned char active;
        if (!g_cardRwAvailable) active=0;
        else if (g_cardRwOff==1) active=0;
        else active=1;
        if (active==1) card->Tick();
    }
    RefreshBootState();
    InputManager *input=GetInputManager();
    if (input) input->TickAndDispatch();
    struct StrPcb *pcb=StrPcb_GetInstance();
    if (pcb) pcb->OutputTick();
    ClSound_Update();
    FrameUpdate();
    CreditMgr_PollInsertAndPlay(0);
}

/* Its 0.0f is the pool entry 0x806D22A0, inside this file's pool. */
extern "C" GXTexObj *BackupBuffer_InitAsTexture(void) {
    GXInitTexObj(&g_backupBufferTexObj, g_backupBufferTexture, 0x280, 0x1E0, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&g_backupBufferTexObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    return &g_backupBufferTexObj;
}

/* ASSUMED: a function the linker dropped. The file's pool has the profile
 * timer's constants (1000000.0f and the tick conversion double) in front of the
 * 0.0f of BackupBuffer_InitAsTexture, and the first surviving function with
 * a ScopedTimer (Frame_PostDraw_BackupBuffer) comes after it. A timed
 * function generated here explains that order; a dropped function leaves no
 * code and no exception table. Its name and body are not known. */
extern "C" void BackupBuffer_Unused(void) {
    ScopedTimer timer(METRIC_BACKUPBUFFER);
}

/* Sets frame hook `idx` (0 = begin, 1 = end) and returns the old one. */
extern "C" clCallback *Frame_SetHook(int idx, clCallback *hook) {
    clCallback *old = (&g_frameHooks.begin)[idx];
    (&g_frameHooks.begin)[idx] = hook;
    return old;
}

/* The service button: with the test switch held it runs the service menu and
 * reboots; alone it lets six frames pass and reports 1. Defined in front of
 * the frame functions, so what it shares with them are the inline bodies
 * above. */
extern "C" unsigned char ServiceButton_Handler() {
    if (g_currentSceneState==SYNC_SERVICE_MENU) return 0;
    if (g_serviceMenuOpen==1) return 0;
    struct Sci2Card *card = Sci2Card_Singleton_Get();
    if (card && !card->IsIdleOrExhausted()) return 0;
    if (GetInputManager()->GetPlayer(0)->IsHeld(INPUT_SERVICE)) {
        if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_TEST)) {
            AcLib_DisableCoinInput();
            clTestMode *menu=new clTestMode(11);
            SetSyncTarget(SYNC_SERVICE_MENU);
            while (menu->pageId!=0x20) {
                Timer_Decrement();
                PCBComm_Process(1,1);
                Frame_PostDrawOverlay();
                Frame_UpdatePerFrameState();
                menu->Update();
                menu->Draw();
            }
            delete menu;
            Game_Shutdown();
            return 0;
        }
    } else if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_TEST)) {
        SetSyncTarget(SYNC_SERVICE_MENU);
        for (int i=0;i<6;i++) {
            Timer_Decrement();
            PCBComm_Process(1,1);
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
        }
        return 1;
    }
    return 0;
}

extern "C" void ServiceMenuOpen_Set(unsigned char value) {
    g_serviceMenuOpen = value;
}

unsigned char ServiceMenuOpen_Get(void) {
    return g_serviceMenuOpen;
}

void *BootStateStruct_Get(void) {
    return &g_bootState;
}

unsigned char CardRwAvailable_Get(void) {
    return g_cardRwAvailable;
}

unsigned char CardRwOff_Get(void) {
    return g_cardRwOff;
}

void CardRwAvailable_Set(unsigned char enable) {
    g_cardRwAvailable = enable;
    if (enable == 0) {
        g_cardRwOff = 1;
    }
}

/* Set when the boot card reader check fails; nothing reads it. */
extern "C" void CardRwCheckFailed_Set(unsigned char value) {
    g_cardRwCheckFailed = value;
}

void CardRwOff_Set(int value) {
    g_cardRwOff = g_cardRwAvailable != 0 ? value : 1;
}

unsigned char CameraAvailable_Get(void) {
    return g_cameraAvailable;
}

unsigned char CameraOff_Get(void) {
    return g_cameraOff;
}

void CameraAvailable_Set(unsigned char enable) {
    g_cameraAvailable = enable;
    if (enable == 0) {
        g_cameraOff = 1;
    }
}

/* Set when the boot camera check times out; nothing reads it. */
extern "C" void CameraCheckFailed_Set(unsigned char value) {
    g_cameraCheckFailed = value;
}

void CameraOff_Set(int value) {
    if (g_cameraAvailable != 0) {
        g_cameraOff = value;
    }
}

unsigned char CardRw_IsOn(void) {
    if (g_cardRwAvailable == 0) {
        return 0;
    }
    return g_cardRwOff != 1;
}

extern "C" unsigned char BootDeviceCheck_Get(void) {
    return g_bootDeviceCheck;
}

/* The frame end (ServiceButton_Handler) copies this colour into
 * HSD_VIData before HSD_VICopyXFBAsync: the clear colour of the next frame. */
void Frame_SetClearColor(int r, int g, int b, int a) {
    g_frameClearColor.r = r;
    g_frameClearColor.g = g;
    g_frameClearColor.b = b;
    g_frameClearColor.a = a;
}
