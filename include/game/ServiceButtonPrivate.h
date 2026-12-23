#ifndef SERVICE_BUTTON_PRIVATE_H
#define SERVICE_BUTTON_PRIVATE_H
#include "game/types/size_t.h"
#include "game/types/clInputInterface.h"
#include "game/types/ServiceMenu.h"
class ServiceOwned { public: virtual ~ServiceOwned(); };
struct ServiceVI { unsigned char pad[0x48]; unsigned char r,g,b,a; };
struct ServiceColor { unsigned char r,g,b,a; };
extern "C" {
extern int g_currentSceneState;
extern unsigned char g_serviceButtonExtra,g_bootStatsOverlay,g_serviceEnable,g_serviceValue;
extern void *g_cardTaskManager,*g_bootTextBuffer,*g_bootTextChars;
extern ServiceOwned *g_clGameInstance;
extern unsigned int *g_bootTimer;
extern ServiceVI HSD_VIData;
extern ServiceColor g_frameClearColor;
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
unsigned int OSGetTick();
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
extern "C++" {
void *operator new(size_t);
void operator delete(void *);
}
#endif
