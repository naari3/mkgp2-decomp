#ifndef SERVICE_BUTTON_PRIVATE_H
#define SERVICE_BUTTON_PRIVATE_H
#include "game/types/size_t.h"
#include "game/types/clInputInterface.h"
class ServiceMenu {
public:
    ServiceMenu(int);
    virtual void Tick(); virtual void Draw(); virtual ~ServiceMenu();
    unsigned char pad04[12];
    int pageId;
    unsigned char pad14[0x278];
};
class ServiceOwned { public: virtual ~ServiceOwned(); };
struct ServiceMode {
    unsigned short v0,v2,v4,v6;
    struct Pair { unsigned int a,b; } v8;
    unsigned char v10,v11;
    unsigned short v12,v14,v16;
    unsigned int v18[5],v2C[5],v40[7],v5C;
};
struct ServiceVI { unsigned char pad[0x48]; unsigned char r,g,b,a; };
struct ServiceColor { unsigned char r,g,b,a; };
extern "C" {
extern int g_currentSceneState;
extern unsigned char g_serviceButtonExtra,g_bootStatsOverlay,g_serviceEnable,g_serviceValue;
extern void *g_cardTaskManager,*g_bootTextBuffer,*g_bootTextChars;
extern ServiceOwned *g_clGameInstance;
extern unsigned int *g_bootTimer;
extern ServiceMode g_bootState;
extern ServiceVI HSD_VIData;
extern ServiceColor g_frameClearColor;
extern char lbl_802E9568[],lbl_802E9578[];
void *Sci2Card_Singleton_Get();
unsigned char Sci2Card_IsIdleOrExhausted(void *);
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *,int);
void AcLib_DisableCoinInput();
void SetSyncTarget(int);
void Timer_Decrement();
void PCBComm_Process(int,int);
void OverlayText(int,int,int,char *,...);
void GXDrawDone(); void ZProbe_SampleAll();
void HSD_VICopyXFBAsync(int); void HSD_VIDrawDoneXFBAll();
void VIWaitForRetrace(); void GXInvalidateTexAll();
void Sci2Card_Tick(void *); void AcLib_Update();
ServiceMode *AmSys_GetInfo(); unsigned int OSGetTick();
void InputObj_TickAndDispatch(void *); void *StrPcb_GetInstance();
void StrPcb_OutputTick(void *); void ClSound_Update(); void FrameUpdate();
void CreditMgr_PollInsertAndPlay(int);
void PcbComm_Shutdown(); void FreeMediaBuffers();
void CardTaskManager_Dtor(void *,int); void Sci2Card_Shutdown();
void ClSound_Shutdown(); void InputMgr_Shutdown(); void StrPcb_Shutdown();
void MemoryManager_TimedFree(void *); void MemoryManager_Free(void *);
void PlayStats_ShutdownStub(); void Backup_Shutdown(); void AcLib_Shutdown();
void *OSGetArenaHi(); void *memset(void *,int,unsigned long);
void AmBoot_Reboot(int,void *);
}
void *operator new(size_t);
void operator delete(void *);
#endif
