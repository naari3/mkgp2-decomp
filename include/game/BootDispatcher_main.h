/* Included at the end of src/game/BootDispatcher.cpp: BootDispatcher and the
 * functions behind it, 0x8002DD58..0x8002F910 (see BootDispatcher_frame.h). */
#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
static inline int BootOptionDisabled(unsigned char option) {
    return option == 0;
}
C_REGION_END
#pragma cplusplus reset

#pragma push
#pragma opt_propagation off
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
    if (isService==1) { DebugPrintf(lbl_802E9588); service=1; }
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
    if (g_backupData.receiptTest==1) Sci2Card_FlagReceiptTestEnable();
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
    JvsInput_SetSteeringCalibration(calibration->steerCalib);
    JvsInput_SetAccelCalibration(calibration->accelCalib);
    JvsInput_SetBrakeCalibration(calibration->brakeCalib);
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
        DebugPrintf(lbl_802E9598);
        SpriteHandle_InitSystem();
        return;
    }
    if ((~AmJvs_GetBaseStatus())&1) {
        g_serviceEnable=0;
        g_serviceValue=1;
        vblank_flag=0;
        g_vblankValue=1;
        Boot_bss_806D0FA0=0;
        DebugPrintf(lbl_802E95AC);
    } else Boot_bss_806D0FA0=1;
    SpriteHandle_InitSystem();
    if (Boot_bss_806D0FA0==1) {
        int card=1, other=1;
        if (!g_serviceEnable || g_serviceValue==1) card=0;
        if (!vblank_flag || g_vblankValue==1) other=0;
        g_cardTaskManager=new BootCardManager(g_backupData.steeringPower!=0,card,other);
        int state=CardTaskManager_Tick(g_cardTaskManager);
        while (state==2) {
            Frame_Begin();
            CardTaskManager_RenderOverlay(g_cardTaskManager);
            Frame_PostDraw_BackupBuffer();
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            state=CardTaskManager_Tick(g_cardTaskManager);
            if (ServiceButton_Handler()==1) {
                DebugPrintf(lbl_802E95C0);
                state=3;
            }
        }
        if (state==3) Game_Shutdown();
    }
    CardTaskManager_Dtor(g_cardTaskManager,1);
    g_cardTaskManager=0;
    SpriteHandle_ResetAll();
    DebugPrintf(lbl_802E95DC,DVDGetFSTLocation());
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
#pragma pop

/* Keep this block here: a declaration behind BootDispatcher makes the
 * compiler emit the queued destructors of BootNotice and BootWait now, which
 * is where their exception tables are (docs/thread_tips.md). */
extern "C" {
void MemoryHeap_GetStats(void *heap, int *total, int *used, int *count);
extern void *__OSCurrHeap;
extern int BootStateStruct_RefreshIfDue_bss_806D0FA4;
extern signed char g_bootTimerInitialized;
}

extern "C" void BootStateStruct_RefreshIfDue(void)
{
    if (!g_bootTimerInitialized) {
        BootStateStruct_RefreshIfDue_bss_806D0FA4 = 0;
        g_bootTimerInitialized = 1;
    }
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
    int total;
    int used;
    int count;

    DebugPrintf(lbl_802E95F4);
    MemoryHeap_GetStats(__OSCurrHeap, &total, &used, &count);
    total /= 1024;
    used /= 1024;
    DebugPrintf(lbl_802E961C, total, tag, (float)total / 1024.0f);
    DebugPrintf(lbl_802E9634, used);
    DebugPrintf(lbl_802E9644, count);
    return 0;
}

extern "C" int isJapanese(void)
{
    return 0;
}

extern "C" void DebugLog_LvIdMsg(int lv, int id, const char *msg)
{
    DebugPrintf(lbl_802E9650, lv, id, msg);
}
