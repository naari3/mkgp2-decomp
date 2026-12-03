extern "C" {
extern void GXDrawDone(void);
extern void PcbComm_Shutdown(void);
extern void FreeMediaBuffers(void);
extern void CardTaskManager_Dtor(void *self, int free_flag);
extern void Sci2Card_Shutdown(void);
extern void ClSound_Shutdown(void);
extern void InputMgr_Shutdown(void);
extern void StrPcb_Shutdown(void);
extern void MemoryManager_TimedFree(void *ptr);
extern void MemoryManager_Free(void *ptr);
extern void PlayStats_ShutdownStub(void);
extern void Backup_Shutdown(void);
extern void AcLib_Shutdown(void);
extern void *OSGetArenaHi(void);
extern void *memset(void *dst, int value, unsigned int size);
extern void AmBoot_Reboot(int, void *);

extern void *g_cardTaskManager;
extern void *g_bootTextChars;
extern void *g_bootTextBuffer;
extern void *g_clGameInstance;
}

/* C++ object with a virtual deleting dtor in vtable slot 0 (+8). */
struct ShutdownObj {
    virtual void Destroy(int free_flag);
};

extern "C" {

void Game_Shutdown(void)
{
    char *arena_tail;

    GXDrawDone();
    PcbComm_Shutdown();
    FreeMediaBuffers();
    CardTaskManager_Dtor(g_cardTaskManager, 1);
    g_cardTaskManager = 0;
    Sci2Card_Shutdown();
    ClSound_Shutdown();
    InputMgr_Shutdown();
    StrPcb_Shutdown();

    if (g_bootTextBuffer != 0) {
        MemoryManager_TimedFree(g_bootTextBuffer);
    }

    g_bootTextBuffer = 0;
    MemoryManager_Free(g_bootTextChars);
    g_bootTextChars = 0;
    PlayStats_ShutdownStub();
    Backup_Shutdown();

    /* A C++ virtual call: the object stays in r3 and both vtable loads go through r12. */
    if (g_clGameInstance != 0) {
        ((ShutdownObj *)g_clGameInstance)->Destroy(1);
    }

    g_clGameInstance = 0;
    AcLib_Shutdown();

    arena_tail = (char *)OSGetArenaHi() - 0x100;
    memset(arena_tail, 0, 0x100);
    *(int *)arena_tail = 1;
    AmBoot_Reboot(0, arena_tail);
}

}
