#ifndef GAME_HUDRESULTFLOWPRIVATE_H
#define GAME_HUDRESULTFLOWPRIVATE_H
#include "game/HudFlowPrivate.h"
struct HudResultFlow : HudRoot { HudResultFlow(); };
extern "C" {
extern void *__vt__14clResultType01[];
HudChild *clCSSceneAccoladeTA_Create();
HudChild *clRsContinueTA_Create();
void CalcEarnedCoins();
}
#endif
