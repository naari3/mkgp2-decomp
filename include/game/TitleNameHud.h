#ifndef GAME_TITLENAMEHUD_H
#define GAME_TITLENAMEHUD_H

/*
 * Player title name HUD part @ 0x802529C8..0x80253294 (vtable __vt__12clTitleDisp2).
 *
 * Shows a badge (resource 0xBC7, or 0xBC7 + display buffer in mode 2)
 * followed by one glyph sprite per character of the player's title name.
 * The glyph codes come from laying the name out in a temporary TextManager.
 */

#include "game/FlowScene.h"
#include "game/types/PlayerData.h"

#include "game/types/Vec2.h"


/* Stack TextManager built by TexMgr_Init; glyph codes start at +0x24. */
#include "game/types/TextManager.h"

class clRankLog;

extern "C" {
extern clRankLog *g_rankLog;
void ResCtrl_Clear(ResCtrl *ctrl);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
}

static inline clRankLog *GetRankLog() {
    return g_rankLog == 0 ? (clRankLog *)0 : g_rankLog;
}

#include "game/types/HudPart.h"

#include "game/types/TitleNameHud.h"

#endif
