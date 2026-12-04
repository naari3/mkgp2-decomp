/* The boot file, 0x8002D0B0..0x8002F9B4. Its own functions are
 * ServiceButton_Handler, SetActiveCamera and BackupBuffer_InitAsTexture; the
 * frame functions and BootDispatcher come from two included files, which
 * with -sym on puts their code behind this file's (docs/thread_tips.md,
 * "Boot TU, second part"). */
#include "game/types/size_t.h"
#pragma inline_max_size(10000)
#include "game/BootDispatcher_private.h"
#include "game/TestMenuPage.h"
#include "game/types/ServiceMenu.h"
#include "game/types/GXTexObj.h"

extern "C" {
unsigned long OSGetTick(void);
void Profiler_RecordFrame(int, float);
void *Alloc(unsigned long);
void MemoryManager_TimedFree(void *);
void MemoryManager_Free(void *);
void *memset(void *, int, unsigned long);
void DebugPrintf(const char *, ...);
void OverlayText(int, int, int, const char *, ...);
void BootStateStruct_RefreshIfDue();
unsigned int PPCMfhid0();
void PPCMthid0(unsigned int);
void AmBoot_GetSavedRegion(void *);
int AcLib_Init(int, int, BootError *);
unsigned int AmJvs_GetBaseStatus();
void *AmBoot_GetRenderMode(int);
void AmCoin_SetCreditMax(int);
BootState *AmSys_GetInfo();
int AmSys_IsStarted();
void AcLib_Update();
void SceneFlow_InitCleanupList();
void SceneFlow_SetCleanupTag(int);
void *OSGetArenaHi();
void *OSGetArenaLo();
void *OSInitAlloc(void *, void *, int);
void OSSetArenaLo(void *);
void HSD_SetInitParameter(int, ...);
void HSD_InitComponent(void *);
void VIWaitForRetrace();
void GameBoot_Init();
void PlayStats_LoadOrInitForBoot();
void RaceContext_EnsureSingleton();
void Sci2Card_FlagReceiptTestEnable();
void InputMgr_Init();
void StrPcb_EnsureInstance();
void JvsInput_SetSteeringCalibration(int);
void JvsInput_SetAccelCalibration(int);
void JvsInput_SetBrakeCalibration(int);
void *StrPcb_GetInstance();
void StrPcb_SetPositionTarget(void *, short);
void StrPcb_SetIntensityMode(void *, int);
void ClSound_InitSoundSystem();
void clSound_setSystemVolume(unsigned char);
void ClSound_SetGameVolume(unsigned char);
void clSound_setAttractVolume(unsigned char);
void ClStream_SetBus0Volume(unsigned char);
void ClStream_SetBus1Volume(unsigned char);
void Sci2Card_Singleton_GetOrCreate(int);
void HSD_VISetBlack(int);
void *AllocArray(unsigned int);
void TextRenderer_GetInstance();
void StrPcb_BeginEffect(void *, int);
void StrPcb_DrainInputBuffer(void *);
void SpriteHandle_InitSystem();
int CardTaskManager_Tick(void *);
void CardTaskManager_RenderOverlay(void *);
void CardTaskManager_Dtor(void *, int);
void HSD_StartRender(int);
void fn_802D47E8();
void SpriteHandlePool_GC();
unsigned int GXGetTexBufferSize(int,int,int,int,int);
void GXSetTexCopySrc(int,int,int,int);
void GXSetTexCopyDst(int,int,int,int);
void GXCopyTex(void *, int);
void GXDrawDone();
void ZProbe_SampleAll();
void HSD_VICopyXFBAsync(int);
void HSD_VIDrawDoneXFBAll();
void GXInvalidateTexAll();
void *Sci2Card_Singleton_Get();
void Sci2Card_Tick(void *);
void *GetInputManager();
void InputObj_TickAndDispatch(void *);
void StrPcb_OutputTick(void *);
void ClSound_Update();
void FrameUpdate();
void CreditMgr_PollInsertAndPlay(int);
unsigned char ServiceButton_Handler();
unsigned char Sci2Card_IsIdleOrExhausted(void *);
void AcLib_DisableCoinInput();
void GXInitTexObj(GXTexObj *, void *, unsigned short, unsigned short, int, int, int, unsigned char);
void GXInitTexObjLOD(GXTexObj *, int, int, float, float, float, unsigned char, unsigned char, int);
extern int g_currentSceneState;
extern unsigned char g_serviceButtonExtra;
extern GXTexObj g_backupBufferTexObj;
void PcbComm_Shutdown();
void FreeMediaBuffers();
void Sci2Card_Shutdown();
void ClSound_Shutdown();
void InputMgr_Shutdown();
void StrPcb_Shutdown();
void PlayStats_ShutdownStub();
void Backup_Shutdown();
void AcLib_Shutdown();
void AmBoot_Reboot(int,void *);
void SpriteHandle_ResetAll();
void *DVDGetFSTLocation();
void AcSock_CloseAll();
void AmSrv_LinkARequest106();
void InitGlobalTimer();
void PCBComm_Init();
void BootPCBCheck_Init();
void BootPCBCheck_Display();
unsigned char BootPCBCheck_Poll();
void Timer_Decrement();
void PCBComm_Process(int,int);
int BootNotice_CheckEnterCondition();
void SetSyncTarget(int);
void DisplayContext_Flush(void *);
void SpriteHandle_DrawSingleLayer(int);
void DisplayContext_Dtor(void *,int);
extern void (*g_dvdLoadCallback)();

extern BootState g_bootState;
extern BackupData g_backupData;
extern BootHooks g_frameHooks;
extern unsigned char g_memoryManagerReady, g_serviceEnable, vblank_flag;
extern unsigned char g_vblankValue, g_serviceValue, g_serviceLatchAux96, g_serviceLatchAux97;
extern unsigned char Boot_bss_806D0FA0, g_bootStatsOverlay, g_backupBufferCopyEnabled;
extern BootTimer *g_bootTimer;
extern char g_backupBufferTexture[];
extern BootVI HSD_VIData;
extern BootColor g_frameClearColor;
extern void *g_cardTaskManager, *g_displayContext, *g_clGameInstance;
extern char *g_bootTextChars;
extern unsigned int g_bootTextCols, g_bootTextRows, g_bootTextCells;

}

extern "C" const char lbl_802E8F48[0x14] = "             NOTICE";
static const char lbl_802E8F5C[0x22] = " THIS GAME IS FOR USE EXCLUSIVELY";
static const char lbl_802E8F80[0xA] = "IN JAPAN.";
static const char lbl_802E8F8C[0x22] = " THE SALE,EXPORT,USE OR OPERATION";
static const char lbl_802E8FB0[0x22] = "OF THIS GAME OUTSIDE OF JAPAN MAY";
static const char lbl_802E8FD4[0x21] = "BE  A VIOLATION OF INTERNATIONAL";
static const char lbl_802E8FF8[0x22] = "COPYRIGHT, TRADEMARK AND/OR OTHER";
static const char lbl_802E901C[0x22] = "RELATED LAWS SUBJECTING THE VIOL-";
static const char lbl_802E9040[0x19] = "ATOR TO LEGAL PENALTIES.";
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
static const char lbl_802E950C[0x2C] = "clLibrary::backupBuffer error align no 32b\n";
static const char lbl_802E9538[0x30] = "clLibrary::backupBuffer error buffer size over\n";
extern "C" const char lbl_802E9568[0xF] = "MAIN  BD ID %s";
extern "C" const char lbl_802E9578[0xF] = "MEDIA BD ID %s";
static const char lbl_802E9588[0x10] = "wake test mode\n";
static const char lbl_802E9598[0x11] = "enter test mode\n";
static const char lbl_802E95AC[0x11] = "no device check\n";
static const char lbl_802E95C0[0x1C] = "wakeup:: jump to test mode\n";
static const char lbl_802E95DC[0x18] = "dvd location adrs %08x\n";
static const char lbl_802E95F4[0x26] = "------------------------------------\n";
static const char lbl_802E961C[0x18] = "all   %d[kb] %f[Mb] %s\n";
static const char lbl_802E9634[0xE] = "max   %d[kb]\n";
static const char lbl_802E9644[0xA] = "block %d\n";
static const char lbl_802E9650[0x14] = "lv %d id %d msg:%s\n";
/* Three strings nothing in the linked program uses. */
static const char lbl_802E9664[0x18] = "all alloc memory %d[kb]";
static const char lbl_802E967C[0x18] = "max alloc memory %d[kb]";
static const char lbl_802E9694[0x14] = "memory block     %d";

static const char *g_bootNoticeLines[10] = {
    lbl_802E8F48, "", lbl_802E8F5C, lbl_802E8F80,
    lbl_802E8F8C, lbl_802E8FB0, lbl_802E8FD4, lbl_802E8FF8,
    lbl_802E901C, lbl_802E9040
};

#ifdef __MWERKS__
void *operator new(size_t);
void operator delete(void *);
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
struct BootShutdownObject { virtual void Destroy(int); };

static inline unsigned char BootState_IsDue(void)
{
    BootTimer *timer = g_bootTimer;
    if ((float)((OSGetTick() - timer->lastTick) * 8 /
                (*(unsigned int *)0x800000F8 / 4 / 125000)) /
            1e+06f >= (1.0f / 60.0f)) {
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

#include "game/BootDispatcher_frame.h"

static inline void ServiceFrame() {
    Timer_Decrement();
    PCBComm_Process(1,1);
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
}

/* The service button: with the test switch held it runs the service menu and
 * reboots; alone it lets six frames pass and reports 1. */
extern "C" unsigned char ServiceButton_Handler() {
    if (g_currentSceneState==0x35) return 0;
    if (g_serviceButtonExtra==1) return 0;
    void *card=Sci2Card_Singleton_Get();
    if (card && !Sci2Card_IsIdleOrExhausted(card)) return 0;
    if (InputMgr_GetPlayer(GetInputManager(),0)->IsHeld(0x800)) {
        if (InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x1000)) {
            AcLib_DisableCoinInput();
            ServiceMenu *menu=new ServiceMenu(11);
            SetSyncTarget(0x35);
            while (menu->pageId!=0x20) {
                ServiceFrame(); menu->Tick(); menu->Draw();
            }
            delete menu;
            Game_Shutdown();
            return 0;
        }
    } else if (InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x1000)) {
        SetSyncTarget(0x35);
        for (int i=0;i<6;i++) ServiceFrame();
        return 1;
    }
    return 0;
}

/* Sets frame hook `idx` (0 = begin, 1 = end) and returns the old one. */
extern "C" BootHook *SetActiveCamera(int idx, BootHook *hook) {
    BootHook *old = (&g_frameHooks.begin)[idx];
    (&g_frameHooks.begin)[idx] = hook;
    return old;
}

extern "C" GXTexObj *BackupBuffer_InitAsTexture(void) {
    GXInitTexObj(&g_backupBufferTexObj, g_backupBufferTexture, 0x280, 0x1E0, 4, 0, 0, 0);
    GXInitTexObjLOD(&g_backupBufferTexObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    return &g_backupBufferTexObj;
}

#include "game/BootDispatcher_main.h"
