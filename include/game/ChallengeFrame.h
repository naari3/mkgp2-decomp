#ifndef GAME_CHALLENGEFRAME_H
#define GAME_CHALLENGEFRAME_H

/* Steps that the challenge games (clCGame*) share in their frame. In their
 * own header so that only their users carry the inlines. */

#include "game/HudManager.h"
#include "game/HudPartMask.h"
#include "game/TransitionEffect.h"
#include "game/RaceClock.h"
#include "game/clDrawManager.h"
#include "game/SceneDrawInline.h"
#include "game/types/clCamera.h"
#include "game/types/clCarObject.h"
#include "game/types/clDrawManager.h"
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

/* The start of the course's drawing: the draw buckets cleared, with nothing
 * drawn past 2000 units, then the transparent list and the fog. */
static inline void Challenge_BeginScene(clCamera *&scene)
{
    teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
    teSingleton<clDrawManager>::GetInstance()->SetMaxClipZ(2000.0f);
    Scene_DrawTransparentAndFog(&scene);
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

/* The kart rolls on without the player, at `scale` of its speed. */
static inline void Challenge_CoastKart(clCarObject *&car, float scale)
{
    car->ApplyInput(0.0f, 0.0f, 0.0f, 1);
    car->SetSpeedScale(scale);
    car->FrameUpdate(0);
}

#endif /* GAME_CHALLENGEFRAME_H */
