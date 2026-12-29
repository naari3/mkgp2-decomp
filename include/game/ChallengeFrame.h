#ifndef GAME_CHALLENGEFRAME_H
#define GAME_CHALLENGEFRAME_H

/* Steps that the challenge games (clCGame*) share in their frame. In their
 * own header so that only their users carry the inlines. */

#include "game/HudManager.h"
#include "game/HudPartMask.h"
#include "game/TransitionEffect.h"
#include "game/RaceClock.h"
#include "game/types/clCarObject.h"
#include "game/types/clScreenEffect.h"
#include "game/types/teSingleton.h"
#include "sysdolphin/baselib/state.h"

/* Shows the time left and the kart's speed, and runs the HUD's frame. */
static inline void Challenge_UpdateHud(HudManager *&hud, clCarObject *&car)
{
    hud->SetTimeLeft(g_raceTimeRemaining);
    hud->SetSpeedPercent(100.0f * car->GetSpeedRatio());
    hud->SetKartSpeed(car->GetCurrentSpeed());
    hud->FrameUpdate();
}

/* The iris and the camera shake, over the drawn course. */
static inline void Challenge_DrawScreenEffects()
{
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
}

/* The end of the frame: the HUD, and the fade over everything. */
static inline void Challenge_DrawHudAndFade(HudManager *&hud)
{
    hud->DrawMasked(g_hudPartMask16);
    hud->DrawAll();
    teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FADE);
    HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
}

#endif /* GAME_CHALLENGEFRAME_H */
