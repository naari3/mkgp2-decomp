#ifndef SERVICE_BUTTON_PRIVATE_H
#define SERVICE_BUTTON_PRIVATE_H
#include "game/types/size_t.h"
#include "game/StrPcbDevice.h"
#include "game/types/clInputInterface.h"
#include "game/types/clTestMode.h"
#include <dolphin/vi/vifuncs.h>
#include <dolphin/gx/GXManage.h>
#include <dolphin/gx/GXTexture.h>
#include "game/types/BootColor.h"
extern "C" {
extern unsigned char g_serviceMenuOpen,g_bootStatsOverlay,g_cardRwAvailable,g_cardRwOff;
extern struct CardTaskManager *g_cardTaskManager;
extern unsigned int *g_bootTimer;
extern BootColor g_frameClearColor;
struct Sci2Card *Sci2Card_Singleton_Get(void);
#include "game/Sci2Card_Status.h"
struct InputManager;
struct InputManager *GetInputManager(void);
#include "game/InputMgr.h"
void AcLib_DisableCoinInput();
#include "game/clGame.h"
void Timer_Decrement();
int PCBComm_Process(unsigned char receive, unsigned char send);
void OverlayText(int layer, int x, int y, const char *fmt, ...);
void ZProbe_SampleAll();
void HSD_VICopyXFBAsync(int); void HSD_VIDrawDoneXFBAll();
void Sci2Card_Tick(struct Sci2Card *); void AcLib_Update();
unsigned int OSGetTick();
void ClSound_Update(); void FrameUpdate();
#include "game/CreditMgr.h"
int PcbComm_Shutdown(void); void FreeMediaBuffers();
void Sci2Card_Shutdown();
void ClSound_Shutdown(); void InputMgr_Shutdown(); void StrPcb_Shutdown();
void MemoryManager_TimedFree(void *); void MemoryManager_Free(void *);
void PlayStats_ShutdownStub(); void Backup_Shutdown(); void AcLib_Shutdown();
void *OSGetArenaHi();
int AmBoot_Reboot(unsigned long mode, void* save);
}
extern "C++" {
void *operator new(size_t);
void operator delete(void *);
}
#endif
