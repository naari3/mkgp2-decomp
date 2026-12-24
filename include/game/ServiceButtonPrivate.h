#ifndef SERVICE_BUTTON_PRIVATE_H
#define SERVICE_BUTTON_PRIVATE_H
#include "game/types/size_t.h"
#include "game/StrPcbDevice.h"
#include "game/types/clInputInterface.h"
#include "game/types/clTestMode.h"
class ServiceOwned { public: virtual ~ServiceOwned(); };
struct ServiceVI { unsigned char pad[0x48]; unsigned char r,g,b,a; };
struct ServiceColor { unsigned char r,g,b,a; };
extern "C" {
extern int g_currentSceneState;
extern unsigned char g_serviceButtonExtra,g_bootStatsOverlay,g_serviceEnable,g_serviceValue;
extern struct CardTaskManager *g_cardTaskManager;
extern void *g_bootTextBuffer,*g_bootTextChars;
extern ServiceOwned *g_clGameInstance;
extern unsigned int *g_bootTimer;
extern ServiceVI HSD_VIData;
extern ServiceColor g_frameClearColor;
struct Sci2Card *Sci2Card_Singleton_Get(void);
struct Sci2Card;
unsigned char Sci2Card_IsIdleOrExhausted(struct Sci2Card *);
struct InputManager;
struct InputManager *GetInputManager(void);
clInputInterface *InputMgr_GetPlayer(struct InputManager *,int);
void AcLib_DisableCoinInput();
void SetSyncTarget(int);
void Timer_Decrement();
void PCBComm_Process(int,int);
void OverlayText(int,int,int,char *,...);
void GXDrawDone(); void ZProbe_SampleAll();
void HSD_VICopyXFBAsync(int); void HSD_VIDrawDoneXFBAll();
void VIWaitForRetrace(); void GXInvalidateTexAll();
void Sci2Card_Tick(struct Sci2Card *); void AcLib_Update();
unsigned int OSGetTick();
void ClSound_Update(); void FrameUpdate();
void CreditMgr_PollInsertAndPlay(int);
void PcbComm_Shutdown(); void FreeMediaBuffers();
void Sci2Card_Shutdown();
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
