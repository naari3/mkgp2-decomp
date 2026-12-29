#ifndef SERVICE_BUTTON_PRIVATE_H
#define SERVICE_BUTTON_PRIVATE_H

#include "game/Sci2Card.h"
#include "game/types/size_t.h"
#include "game/StrPcbDevice.h"
#include "game/types/BootColor.h"
#include "game/InputMgr.h"
#include "game/clGame.h"
#include "game/types/operator_new.h"

#include <dolphin/vi/vifuncs.h>
#include <dolphin/gx/GXManage.h>
#include <dolphin/gx/GXTexture.h>
extern "C" {
extern unsigned char g_serviceMenuOpen,g_bootStatsOverlay,g_cardRwAvailable,g_cardRwOff;
extern struct BootCheckManager *g_bootCheckManager;
extern struct BootTimer *g_bootTimer;
extern BootColor g_frameClearColor;
struct InputManager;
unsigned int OSGetTick();
void ClSound_Update(); void FrameUpdate();
void ClSound_Shutdown(); void InputMgr_Shutdown(); void StrPcb_Shutdown();

void *OSGetArenaHi();
int AmBoot_Reboot(unsigned long mode, void* save);
}
extern "C++" {
}
#endif
