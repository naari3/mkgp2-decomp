#ifndef GAME_HUDRESULTFLOWPRIVATE_H
#define GAME_HUDRESULTFLOWPRIVATE_H
#include "game/HudFlowPrivate.h"
struct HudResultFlow : HudRoot { HudResultFlow(); };
extern "C" {
extern void *__vt__14clResultType01[];
HudChild *fn_8021E0C0();
HudChild *clRsContinueTA_Create();
void CalcEarnedCoins();
}
#endif
