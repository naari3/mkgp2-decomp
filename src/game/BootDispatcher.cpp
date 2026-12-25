/* Unit setting: #pragma opt_propagation off for the whole file. The target matches with it
 * applied to every function here, so it was most likely the original
 * build option for this file rather than a per-function trick. */
#pragma opt_propagation off
/* The boot file, 0x8002CFB8..0x8002F9B4. It starts with the frame flag
 * accessors (once VBlank.c: their bytes stand between the boot variables in
 * .sbss, so they are this file's), then ServiceButton_Handler.cpp, Camera.c
 * and BackupBuffer_InitAsTexture.c. */
#define BOOTDISPATCHER_OWNER
#include "game/BootDispatcher.h"
#include "game/GameIds.h"
#include "game/clstream/ClStream.h"
#include "game/StrPcbDevice.h"
#include "game/clsound/ClSound.h"
#include "game/types/size_t.h"
#include <dolphin/gx/GXEnum.h>
/* Needed: without it the unit's code comes out a different size and every
 * address after it moves (tried 12-25, lane 1). */
#pragma inline_max_size(10000)
#include "game/BootDispatcher_private.h"
#include "game/TestMenuPage.h"
#include "game/SpriteHandle.h"
#include "game/types/clTestMode.h"
#include "game/types/GXTexObj.h"

extern "C" {
#include "game/MemoryManager_Alloc.h"
#include "game/Debug.h"
#include "game/Profiler.h"
#include "game/types/CardTaskManager.h"
void BootStateStruct_RefreshIfDue();
#include "dolphin/base/PPCArch.h"
void AmBoot_GetSavedRegion(void *); /* triforce/amboot.h with the definition's declaration did not replace this here (tried 12-25) */
int AcLib_Init(int, int, BootError *);
unsigned int AmJvs_GetBaseStatus();
void *AmBoot_GetRenderMode(int); /* triforce/amboot.h with the definition's declaration did not replace this here (tried 12-25) */
#include "triforce/amcoin.h"
/* kept local: with triforce/amsys.h in place of the local copies this unit does not build */
BootState *AmSys_GetInfo();
int AmSys_IsStarted();
#include "game/acLib.h"
#include "game/SceneFlow.h"
#include "game/SceneFlow.h"
void *OSGetArenaHi(); /* dolphin/os.h clashes with this unit's own GXTexObj */
void *OSGetArenaLo(); /* dolphin/os.h clashes with this unit's own GXTexObj */
#include "dolphin/os/OSAlloc.h"
void OSSetArenaLo(void *); /* dolphin/os.h clashes with this unit's own GXTexObj */
void HSD_SetInitParameter(int, ...); /* sysdolphin/baselib/initialize.h with the definition's declaration did not replace this here (tried 12-25) */
void HSD_InitComponent(void *); /* sysdolphin/baselib/initialize.h with the definition's declaration did not replace this here (tried 12-25) */
void VIWaitForRetrace(); /* dolphin/vi/vifuncs.h clashes with this unit's own GXTexObj */
#include "game/Backup.h"
#include "game/PlayStats.h"
void RaceContext_EnsureSingleton(void);
void Sci2Card_FlagReceiptTestEnable(void);
#include "game/InputMgr.h"
#include "game/clInputJAMMA.h"
#include "game/types/InputManager.h"
void Sci2Card_Singleton_GetOrCreate(int);
void HSD_VISetBlack(int); /* sysdolphin/baselib/video.h with the definition's declaration did not replace this here (tried 12-25) */
#include "game/TextRenderer_Draw.h"
void SpriteHandle_InitSystem(void);


#include "sysdolphin/baselib/initialize.h"
/* dolphin/gx/GXTexture.h clashes with this unit's own GXTexObj */
unsigned int GXGetTexBufferSize(int,int,int,int,int);
void GXSetTexCopySrc(int,int,int,int);
void GXSetTexCopyDst(int,int,int,int);
void GXCopyTex(void *, int);
void GXDrawDone();
#include "game/types/ZProbe.h"
void HSD_VICopyXFBAsync(int); /* sysdolphin/baselib/video.h with the definition's declaration did not replace this here (tried 12-25) */
void HSD_VIDrawDoneXFBAll(); /* sysdolphin/baselib/video.h with the definition's declaration did not replace this here (tried 12-25) */
/* dolphin/gx/GXTexture.h clashes with this unit's own GXTexObj */
void GXInvalidateTexAll();
#include "game/Sci2Card.h"
void Sci2Card_Tick(struct Sci2Card *);
#include "game/CreditMgr.h"
unsigned char ServiceButton_Handler();
#include "game/Sci2Card_Status.h"
/* dolphin/gx/GXTexture.h clashes with this unit's own GXTexObj */
void GXInitTexObj(GXTexObj *, void *, unsigned short, unsigned short, int, int, int, unsigned char);
void GXInitTexObjLOD(GXTexObj *, int, int, float, float, float, unsigned char, unsigned char, int);
#include "game/clGame.h"
#include "game/types/clGame.h"
#include "game/TCPConn.h"
void Sci2Card_Shutdown(void);
void AmBoot_Reboot(int,void *); /* triforce/amboot.h with the definition's declaration did not replace this here (tried 12-25) */
void *DVDGetFSTLocation(); /* with dolphin/dvd.h the code changes */
#include "triforce/acsocket.h"
void AmSrv_LinkARequest106(); /* triforce/amsrv.h with the definition's declaration did not replace this here (tried 12-25) */
void BootPCBCheck_Init(void);
void BootPCBCheck_Display(void);
unsigned char BootPCBCheck_Poll(void);
#include "game/PCBCheck.h"
#include "game/DisplayContext.h"
extern void (*g_dvdLoadCallback)();


/* The file's zero data, in address order (.bss 0x804FE060, .sbss 0x806D0F88). */
GXTexObj g_backupBufferTexObj;
/* One 640x480 RGB565 frame. */
char g_backupBufferTexture[640 * 480 * 2];
BootState g_bootState;

/* ASSUMED: the up angle of the flash overlay's camera and its init guard, a
 * function-local `static float angle = 90.0f;` like the three camera helpers
 * of TransitionEffect.c. Its only user is FlashFadeOverlay_Draw
 * (CardCreate_Page.cpp), but the two bytes stand at the head of this file's
 * .sbss, so the helper was probably an inline function of a shared header and
 * the linker kept this file's copy of its static. */
float g_flashUpAngle;
signed char g_flashUpAngleInit;
unsigned char g_serviceButtonExtra;
unsigned char g_bootStatsOverlay;
CardTaskManager *g_cardTaskManager;
unsigned char g_serviceEnable;
unsigned char vblank_flag;
unsigned char g_serviceLatchAux96;
unsigned char g_serviceLatchAux97;
unsigned char g_serviceValue;
unsigned char g_vblankValue;
BootTimer *g_bootTimer;
/* 0 when the boot skips the device check ("no device check"). */
unsigned char g_bootDeviceCheck;
unsigned char g_memoryManagerReady;
BootHooks g_frameHooks = { 0, 0 };
unsigned char g_backupBufferCopyEnabled = 1;
/* One frame, in seconds. */
#define SAFE (1.0f / 60.0f)
extern BootVI HSD_VIData;
BootColor g_frameClearColor = { 0, 0, 0, 0xFF };
extern char *g_bootTextChars;
extern unsigned int g_bootTextCols, g_bootTextRows, g_bootTextCells;

/* The frame end (Frame.c, ServiceButton_Handler) copies this colour into
 * HSD_VIData before HSD_VICopyXFBAsync: the clear colour of the next frame. */
void Frame_SetClearColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    g_frameClearColor.r = r;
    g_frameClearColor.g = g;
    g_frameClearColor.b = b;
    g_frameClearColor.a = a;
}

unsigned char BootConfigFlag_Get(void) {
    return g_bootDeviceCheck;
}

int ServiceLatch_CheckTriggered(void) {
    if (g_serviceEnable == 0) {
        return 0;
    }
    return g_serviceValue != 1;
}

void VBlankValue_Set(unsigned char value) {
    if (vblank_flag != 0) {
        g_vblankValue = value;
    }
}

void ServiceLatchAux97_Set(unsigned char value) {
    g_serviceLatchAux97 = value;
}

void VBlankEnable_Set(unsigned char enable) {
    vblank_flag = enable;
    if (enable == 0) {
        g_vblankValue = 1;
    }
}

unsigned char VBlankValue_Get(void) {
    return g_vblankValue;
}

unsigned char GetVBlankFlag(void) {
    return vblank_flag;
}

void ServiceValue_Set(unsigned char value) {
    unsigned char v = 1;
    if (g_serviceEnable != 0) {
        v = value;
    }
    g_serviceValue = v;
}

void ServiceLatchAux96_Set(unsigned char value) {
    g_serviceLatchAux96 = value;
}

void ServiceEnable_Set(unsigned char enable) {
    g_serviceEnable = enable;
    if (enable == 0) {
        g_serviceValue = 1;
    }
}

unsigned char ServiceValue_Get(void) {
    return g_serviceValue;
}

unsigned char ServiceEnable_Get(void) {
    return g_serviceEnable;
}

void *BootStateStruct_Get(void) {
    return &g_bootState;
}

unsigned char ServiceButtonExtra_Get(void) {
    return g_serviceButtonExtra;
}

void ServiceButtonExtra_Set(unsigned char value) {
    g_serviceButtonExtra = value;
}

}

static const char *g_bootNoticeLines[10] = {
    "             NOTICE", "", " THIS GAME IS FOR USE EXCLUSIVELY", "IN JAPAN.",
    " THE SALE,EXPORT,USE OR OPERATION", "OF THIS GAME OUTSIDE OF JAPAN MAY", "BE  A VIOLATION OF INTERNATIONAL", "COPYRIGHT, TRADEMARK AND/OR OTHER",
    "RELATED LAWS SUBJECTING THE VIOL-", "ATOR TO LEGAL PENALTIES."
};
/* No code reads the next two tables or lbl_802E94FC below (no relocation
 * points at them); they keep address names because nothing tells what they
 * were. 802E908C looks like 18 speed curves of seven (distance, speed) points. */
static const float lbl_802E905C[4][3] = {{0.0f,0.0f,-300.0f},{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f},{1.0f,0.7f,0.9f}};
static const float lbl_802E908C[18][7][2] = {
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,66.66667f},{1000.0f,66.66667f},{2000.0f,66.66667f},{3000.0f,66.66667f},{4000.0f,66.66667f},{5000.0f,66.66667f}},
    {{0.0f,0.0f},{500.0f,83.333336f},{1000.0f,83.333336f},{2000.0f,83.333336f},{3000.0f,83.333336f},{4000.0f,83.333336f},{5000.0f,83.333336f}},
    {{0.0f,0.0f},{500.0f,83.333336f},{1000.0f,83.333336f},{2000.0f,83.333336f},{3000.0f,83.333336f},{4000.0f,83.333336f},{5000.0f,83.333336f}},
    {{0.0f,0.0f},{500.0f,83.333336f},{1000.0f,83.333336f},{2000.0f,83.333336f},{3000.0f,83.333336f},{4000.0f,83.333336f},{5000.0f,83.333336f}},
    {{0.0f,0.0f},{500.0f,83.333336f},{1000.0f,83.333336f},{2000.0f,83.333336f},{3000.0f,83.333336f},{4000.0f,83.333336f},{5000.0f,83.333336f}},
    {{0.0f,0.0f},{500.0f,83.333336f},{1000.0f,83.333336f},{2000.0f,83.333336f},{3000.0f,83.333336f},{4000.0f,83.333336f},{5000.0f,83.333336f}},
    {{0.0f,0.0f},{500.0f,83.333336f},{1000.0f,83.333336f},{2000.0f,83.333336f},{3000.0f,83.333336f},{4000.0f,83.333336f},{5000.0f,83.333336f}}
};
static const char lbl_802E947C[0x9] = "50cc URA";
static const char lbl_802E9488[0xA] = "100cc URA";
static const char lbl_802E9494[0xA] = "150cc URA";
static const char lbl_802E94A0[0xC] = "take RANDOM";
static const char lbl_802E94AC[0xA] = "take GOLD";
static const char lbl_802E94B8[0xE] = "LOCATION TEST";
static const char lbl_802E94C8[0xC] = "DONKEY KONG";
static const char lbl_802E94D4[0xB] = "Ms.PAC-MAN";
static const char lbl_802E94E0[0xE] = "Take Standard";
static const char lbl_802E94F0[0x9] = "Take All";
static const unsigned char lbl_802E94FC[0x10] = {1,42,0,10,1,1,1,1,2,1,1,1,1,1,1,1};
/* The two messages of Frame_PostDraw_BackupBuffer keep their names: as
 * literals they come out behind the "BD ID" strings of the overlay, whose
 * function is compiled first; the target has them ahead (docs/thread_tips.md). */
static const char sBackupBufferAlignError[0x2C] = "clLibrary::backupBuffer error align no 32b\n";
static const char sBackupBufferSizeError[0x30] = "clLibrary::backupBuffer error buffer size over\n";

#ifdef __MWERKS__
#include "game/types/operator_new.h"
#else
inline void *operator new(size_t n) { return Alloc(n); }
inline void operator delete(void *p) { MemoryManager_TimedFree(p); }
#endif

#include "game/types/ScopedTimer.h"
#include "game/BootDispatcher_classes.h"
struct BootTextBuffer {
    unsigned int field0, field4, field8, fieldC, width, height;
    BootTextBuffer() { field4=0; field8=0; width=11; height=14; field0=0; }
};
extern "C" BootTextBuffer *g_bootTextBuffer;

static inline unsigned char BootState_IsDue(void)
{
    BootTimer *timer = g_bootTimer;
    if ((float)((OSGetTick() - timer->lastTick) * 8 /
                (*(unsigned int *)0x800000F8 / 4 / 125000)) /
            1e+06f >= SAFE) {
        return 1;
    }
    return 0;
}

static inline void RefreshBootState() {
    AcLib_Update();
    BootState *src=AmSys_GetInfo();
    BootTimer *timer=g_bootTimer;
    g_bootState=*src;
    timer->lastTick=OSGetTick();
}
static inline void SetBootColor(BootColor color) {
    HSD_VIData.color=color;
}

static inline void UpdatePerFrameState()
{
    struct Sci2Card *card = Sci2Card_Singleton_Get();
    if (card) {
        unsigned char active;
        if (!g_serviceEnable) active=0;
        else if (g_serviceValue==1) active=0;
        else active=1;
        if (active==1) Sci2Card_Tick(card);
    }
    RefreshBootState();
    InputManager *input=GetInputManager();
    if (input) input->TickAndDispatch();
    struct StrPcb *pcb=StrPcb_GetInstance();
    if (pcb) StrPcb_OutputTick(pcb);
    ClSound_Update();
    FrameUpdate();
    CreditMgr_PollInsertAndPlay(0);
}

static inline void PostDrawOverlay()
{
    if (g_bootStatsOverlay==1) {
        OverlayText(1,12,28,"MAIN  BD ID %s",&g_bootState.serial);
        OverlayText(1,12,29,"MEDIA BD ID %s",&g_bootState.mbSerial);
    }
    GXDrawDone();
    ZProbe_SampleAll();
    SetBootColor(g_frameClearColor);
    HSD_VICopyXFBAsync(0);
    HSD_VIDrawDoneXFBAll();
    VIWaitForRetrace();
    GXInvalidateTexAll();
}

static inline void Shutdown()
{
    GXDrawDone();
    PcbComm_Shutdown();
    FreeMediaBuffers();
    delete g_cardTaskManager;
    g_cardTaskManager=0;
    Sci2Card_Shutdown();
    ClSound_Shutdown();
    InputMgr_Shutdown();
    StrPcb_Shutdown();
    if (g_bootTextBuffer) MemoryManager_TimedFree(g_bootTextBuffer);
    g_bootTextBuffer=0;
    MemoryManager_Free(g_bootTextChars);
    g_bootTextChars=0;
    PlayStats_ShutdownStub();
    Backup_Shutdown();
    delete g_clGameInstance;
    g_clGameInstance=0;
    AcLib_Shutdown();
    char *tail=(char *)OSGetArenaHi()-256;
    memset(tail,0,256);
    *(int *)tail=1;
    AmBoot_Reboot(0,tail);
}

static inline void ServiceFrame() {
    Timer_Decrement();
    PCBComm_Process(1,1);
    PostDrawOverlay();
    UpdatePerFrameState();
}

/* The service button: with the test switch held it runs the service menu and
 * reboots; alone it lets six frames pass and reports 1. Defined in front of
 * the frame functions, so what it shares with them are the inline bodies
 * above. */
extern "C" unsigned char ServiceButton_Handler() {
    if (g_currentSceneState==SYNC_SERVICE_MENU) return 0;
    if (g_serviceButtonExtra==1) return 0;
    struct Sci2Card *card = Sci2Card_Singleton_Get();
    if (card && !Sci2Card_IsIdleOrExhausted(card)) return 0;
    if (InputMgr_GetPlayer(GetInputManager(),0)->IsHeld(0x800)) {
        if (InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x1000)) {
            AcLib_DisableCoinInput();
            clTestMode *menu=new clTestMode(11);
            SetSyncTarget(SYNC_SERVICE_MENU);
            while (menu->pageId!=0x20) {
                ServiceFrame(); menu->Update(); menu->Draw();
            }
            delete menu;
            Shutdown();
            return 0;
        }
    } else if (InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x1000)) {
        SetSyncTarget(SYNC_SERVICE_MENU);
        for (int i=0;i<6;i++) ServiceFrame();
        return 1;
    }
    return 0;
}

/* Sets frame hook `idx` (0 = begin, 1 = end) and returns the old one. */
extern "C" clCallback *SetActiveCamera(int idx, clCallback *hook) {
    clCallback *old = (&g_frameHooks.begin)[idx];
    (&g_frameHooks.begin)[idx] = hook;
    return old;
}

/* ASSUMED: a function the linker dropped. The file's pool has the profile
 * timer's constants (1e6f and the tick conversion double) in front of the
 * 0.0f of BackupBuffer_InitAsTexture, and the first surviving function with
 * a ScopedTimer (Frame_PostDraw_BackupBuffer) comes after it. A timed
 * function generated here explains that order; a dropped function leaves no
 * code and no exception table. Its name and body are not known. */
extern "C" void BackupBuffer_Unused(void) {
    ScopedTimer timer(21);
}

/* Its 0.0f is the pool entry 0x806D22A0, inside this file's pool. */
extern "C" GXTexObj *BackupBuffer_InitAsTexture(void) {
    GXInitTexObj(&g_backupBufferTexObj, g_backupBufferTexture, 0x280, 0x1E0, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&g_backupBufferTexObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    return &g_backupBufferTexObj;
}

extern "C" void Frame_UpdatePerFrameState(void)
{
    UpdatePerFrameState();
}

extern "C" void Frame_PostDrawOverlay(void)
{
    PostDrawOverlay();
}

extern "C" void Frame_PostDraw_BackupBuffer(void)
{
    HSD_EndRender();
    SpriteHandlePool_GC();
    if (g_frameHooks.end) g_frameHooks.end->Exec();
    if (g_backupBufferCopyEnabled==1) {
        ScopedTimer timer(21);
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

extern "C" void Frame_Begin(void)
{
    if (g_frameHooks.begin) g_frameHooks.begin->Exec();
    HSD_StartRender(0);
}

extern "C" void Game_Shutdown(void)
{
    Shutdown();
}

#pragma cplusplus off
#include "game/types/c_region.h"
#include "game/SpriteHandle.h"
C_REGION_BEGIN
static inline int BootOptionDisabled(unsigned char option) {
    return option == 0;
}
C_REGION_END
#pragma cplusplus reset

extern "C" void BootDispatcher(unsigned char *serviceMode)
{
    g_dvdLoadCallback=BootStateStruct_RefreshIfDue;
    unsigned int hid = PPCMfhid0();
    PPCMthid0(hid | 0x200);
    *serviceMode=0;
    unsigned char service=0;
    void *component=0;
    unsigned int bootInfo[64];
    AmBoot_GetSavedRegion(bootInfo);
    int isService = bootInfo[0];
    isService = (unsigned char)(isService == 1);
    if (isService==1) { DebugPrintf("wake test mode\n"); service=1; }
    BootError error;
    memset(&error,0,24);
    int mode = 1;
    int serviceArg = isService;
    error.code[0]=99;
    error.code[1]=99;
    error.code[2] = mode;
    error.enabled = mode;
    if (isService) mode=2;
    if (AcLib_Init(serviceArg, mode, &error) == 0) {
        component=AmBoot_GetRenderMode((~AmJvs_GetBaseStatus()>>5)&1);
        BootState *state=AmSys_GetInfo();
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
    g_serviceEnable=0;
    vblank_flag=0;
    g_vblankValue=1;
    g_serviceValue=1;
    g_serviceLatchAux96=0;
    g_serviceLatchAux97=0;
    HSD_InitComponent(component);
    VIWaitForRetrace(); VIWaitForRetrace();
    g_bootTimer=(BootTimer *)Alloc(4);
    while (!AmSys_IsStarted()) {
        BootWait wait;
        wait.Start();
        while (wait.Done() == 0) {}
        RefreshBootState();
    }
    GameBoot_Init();
    PlayStats_LoadOrInitForBoot();
    RaceContext_EnsureSingleton();
    if (g_backupData.card.receiptTest==1) Sci2Card_FlagReceiptTestEnable();
    BackupData *config=&g_backupData;
    unsigned char enabled=config->cardRwAvailable;
    g_serviceEnable=enabled;
    if (!enabled) g_serviceValue=1;
    vblank_flag=1;
    int disabled=BootOptionDisabled(config->cardRw);
    g_serviceValue=enabled ? disabled : 1;
    g_vblankValue=BootOptionDisabled(config->camera);
    InputMgr_Init();
    StrPcb_EnsureInstance();
    BackupData *calibration = &g_backupData;
    clInputJAMMA::SetSteeringCalibration(calibration->steerCalib);
    clInputJAMMA::SetAccelCalibration(calibration->accelCalib);
    clInputJAMMA::SetBrakeCalibration(calibration->brakeCalib);
    StrPcb_SetPositionTarget(StrPcb_GetInstance(),(short)calibration->posCalib);
    StrPcb_SetIntensityMode(StrPcb_GetInstance(),config->steeringPower);
    ClSound_InitSoundSystem();
    clSound_setSystemVolume((unsigned char)((g_backupData.volume<<7)/15));
    ClSound_SetGameVolume((unsigned char)((g_backupData.volume<<7)/15));
    clSound_setAttractVolume((unsigned char)((g_backupData.effectsVolume<<7)/15));
    ClStream_SetBus0Volume(g_backupData.soundMode);
    ClStream_SetBus1Volume(g_backupData.soundOption);
    Sci2Card_Singleton_GetOrCreate(0);
    HSD_VISetBlack(0);
    if (!g_bootTextBuffer) {
        g_bootTextBuffer=new BootTextBuffer;
        g_bootTextCols=640/g_bootTextBuffer->width+1;
        g_bootTextRows=480/g_bootTextBuffer->height;
        g_bootTextCells=g_bootTextCols*g_bootTextRows;
        g_bootTextChars=(char *)AllocArray(g_bootTextCells);
        memset(g_bootTextChars,0,g_bootTextCells);
    }
    TextRenderer_GetInstance();
    int effect=g_backupData.cabinet-1;
    StrPcb_BeginEffect(StrPcb_GetInstance(),effect);
    StrPcb_DrainInputBuffer(StrPcb_GetInstance());
    if (service==1) {
        *serviceMode=1;
        DebugPrintf("enter test mode\n");
        SpriteHandle_InitSystem();
        return;
    }
    if ((~AmJvs_GetBaseStatus())&1) {
        g_serviceEnable=0;
        g_serviceValue=1;
        vblank_flag=0;
        g_vblankValue=1;
        g_bootDeviceCheck=0;
        DebugPrintf("no device check\n");
    } else g_bootDeviceCheck=1;
    SpriteHandle_InitSystem();
    if (g_bootDeviceCheck==1) {
        unsigned char card=1, other=1;
        if (!g_serviceEnable || g_serviceValue==1) card=0;
        if (!vblank_flag || g_vblankValue==1) other=0;
        g_cardTaskManager=new CardTaskManager(g_backupData.steeringPower!=0,card,other);
        int state=g_cardTaskManager->Tick();
        while (state==2) {
            Frame_Begin();
            g_cardTaskManager->RenderOverlay();
            Frame_PostDraw_BackupBuffer();
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            state=g_cardTaskManager->Tick();
            if (ServiceButton_Handler()==1) {
                DebugPrintf("wakeup:: jump to test mode\n");
                state=3;
            }
        }
        if (state==3) Game_Shutdown();
    }
    delete g_cardTaskManager;
    g_cardTaskManager=0;
    SpriteHandle_ResetAll();
    DebugPrintf("dvd location adrs %08x\n",DVDGetFSTLocation());
    for (;;) {
        BootState state=*AmSys_GetInfo();
        if (((unsigned char *)&state)[0x14] && ((unsigned char *)&state)[0x15]) break;
        BootWait wait;
        wait.Start();
        while (wait.Done() == 0) {}
        RefreshBootState();
    }
    AcSock_CloseAll(); AmSrv_LinkARequest106(); InitGlobalTimer(); PCBComm_Init();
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
    BootNotice_CheckEnterCondition();
    if (!g_backupData.debugDisplay) {
        SetSyncTarget(55);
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

/* Keep this block here: a declaration behind BootDispatcher makes the
 * compiler emit the queued destructors of BootNotice and BootWait now, which
 * is where their exception tables are (docs/thread_tips.md). */
extern "C" {
#include "game/OSAlloc_Game.h"
}

/* ASSUMED: the initial value of the static below. The target sets the word
 * to 0 behind an init guard, and the word stands before the guard, which is
 * the layout of a scalar with a non-constant initialiser (an object with a
 * constructor puts the guard first). Nothing reads the word. */

extern "C" void BootStateStruct_RefreshIfDue(void)
{
    static int count = 0;
    if (BootState_IsDue() == 1) {
        BootTimer *timer;
        AcLib_Update();
        g_bootState = *AmSys_GetInfo();
        timer = g_bootTimer;
        timer->lastTick = OSGetTick();
    }
}

extern "C" int HeapStats_DumpForTag(const char *tag)
{
    long total;
    long used;
    long count;

    DebugPrintf("------------------------------------\n");
    MemoryHeap_GetStats(__OSCurrHeap, &total, &used, &count);
    total /= 1024;
    used /= 1024;
    DebugPrintf("all   %d[kb] %f[Mb] %s\n", total, tag, (float)total / 1024.0f);
    DebugPrintf("max   %d[kb]\n", used);
    DebugPrintf("block %d\n", count);
    return 0;
}

extern "C" int isJapanese(void)
{
    return 0;
}

extern "C" void DebugLog_LvIdMsg(int lv, int id, const char *msg)
{
    DebugPrintf("lv %d id %d msg:%s\n", lv, id, msg);
}

/* Three strings nothing in the linked program uses. */
static const char lbl_802E9664[0x18] = "all alloc memory %d[kb]";
static const char lbl_802E967C[0x18] = "max alloc memory %d[kb]";
static const char lbl_802E9694[0x14] = "memory block     %d";
