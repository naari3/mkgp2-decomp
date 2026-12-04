/* Included by src/game/BootDispatcher.cpp in front of its own functions: the
 * per-frame functions and Game_Shutdown, 0x8002D7DC..0x8002DD58. With -sym on
 * the functions of an included file get a .text section of their own behind
 * the including file's code, which is where the target has them, while their
 * literals (1e6f and the tick conversion double of ScopedTimer) come first
 * in the pool. */
extern "C" void Frame_UpdatePerFrameState(void)
{
    void *card=Sci2Card_Singleton_Get();
    if (card) {
        unsigned char active;
        if (!g_serviceEnable) active=0;
        else if (g_serviceValue==1) active=0;
        else active=1;
        if (active==1) Sci2Card_Tick(card);
    }
    RefreshBootState();
    void *input=GetInputManager();
    if (input) InputObj_TickAndDispatch(input);
    void *pcb=StrPcb_GetInstance();
    if (pcb) StrPcb_OutputTick(pcb);
    ClSound_Update();
    FrameUpdate();
    CreditMgr_PollInsertAndPlay(0);
}

extern "C" void Frame_PostDrawOverlay(void)
{
    if (g_bootStatsOverlay==1) {
        OverlayText(1,12,28,lbl_802E9568,&g_bootState.f18);
        OverlayText(1,12,29,lbl_802E9578,&g_bootState.f2C);
    }
    GXDrawDone();
    ZProbe_SampleAll();
    SetBootColor(g_frameClearColor);
    HSD_VICopyXFBAsync(0);
    HSD_VIDrawDoneXFBAll();
    VIWaitForRetrace();
    GXInvalidateTexAll();
}

extern "C" void Frame_PostDraw_BackupBuffer(void)
{
    fn_802D47E8();
    SpriteHandlePool_GC();
    if (g_frameHooks.end) g_frameHooks.end->Tick();
    if (g_backupBufferCopyEnabled==1) {
        ScopedTimer timer(21);
        if ((unsigned int)g_backupBufferTexture & 31) {
            DebugPrintf(lbl_802E950C);
            return;
        }
        if (GXGetTexBufferSize(640,480,4,0,0)>0x96000) {
            DebugPrintf(lbl_802E9538);
            return;
        }
        GXSetTexCopySrc(0,0,640,480);
        GXSetTexCopyDst(640,480,4,0);
        GXCopyTex(g_backupBufferTexture,0);
    }
}

extern "C" void Frame_Begin(void)
{
    if (g_frameHooks.begin) g_frameHooks.begin->Tick();
    HSD_StartRender(0);
}

extern "C" void Game_Shutdown(void)
{
    GXDrawDone();
    PcbComm_Shutdown();
    FreeMediaBuffers();
    CardTaskManager_Dtor(g_cardTaskManager,1);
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
    if (g_clGameInstance) ((BootShutdownObject *)g_clGameInstance)->Destroy(1);
    g_clGameInstance=0;
    AcLib_Shutdown();
    char *tail=(char *)OSGetArenaHi()-256;
    memset(tail,0,256);
    *(int *)tail=1;
    AmBoot_Reboot(0,tail);
}

