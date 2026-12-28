#ifndef GAME_CHALLENGESETUP_H
#define GAME_CHALLENGESETUP_H

#include "game/HudManager.h"
#include "game/types/clCamera.h"

/* Two steps of the setup that the challenge scenes (clCGame*) share. */

/* Open the camera's view by 10 degrees. */
static inline void ChallengeGame_WidenView(clCamera **scene)
{
    float aspect, fov;
    (*scene)->GetPerspective(&fov, &aspect);
    fov += 10.0f;
    (*scene)->SetPerspective(fov, aspect);
}

/* The challenge HUD: the timer and the three overlays without a use. */
static inline void ChallengeGame_CreateHud(HudManager **hud)
{
    *hud = new HudManager(0);
    (*hud)->RegisterOverlay(HUD_TIMER, 0);
    (*hud)->RegisterOverlay(HUD_UNUSED_17, 0);
    (*hud)->RegisterOverlay(HUD_UNUSED_18, 0);
    (*hud)->RegisterOverlay(HUD_UNUSED_14, 0);
}

#endif
