#ifndef GAME_CHALLENGESETUP_H
#define GAME_CHALLENGESETUP_H

#include "game/HudManager.h"
#include "game/clGame.h"
#include "game/RaceSelection.h"
#include "game/types/ChallengeGoalCamera.h"
#include "game/clGameMain.h"
#include "game/types/clCamera.h"
#include "game/types/clShadow.h"
#include "game/types/CourseEnvironment.h"
#include "game/types/KartModelFiles.h"
#include "game/types/LakituStart.h"
#include "sysdolphin/baselib/lobj.h"

/* Steps of the setup that the challenge scenes (clCGame*) share. */

/* The course, its lights and the shadow under the karts. */
static inline void ChallengeGame_CreateCourse(CourseEnvironment *&environment, HSD_LObj *&lights, clShadow *&shadow)
{
    environment = new CourseEnvironment;
    lights = HSD_LObjLoadDesc(GetCourseLightDesc());
    shadow = new clShadow(1000.0f, 0.1f, 0x100, 0x100, lights);
}

/* Lakitu with the start signal, `x` to the side, the course camera of the
 * player's character and the camera for the goal. */
static inline void ChallengeGame_CreateCameras(LakituStart *&lakitu, clCamera *&scene, ChallengeGoalCamera *&goalCamera,
                                               float x)
{
    lakitu = new LakituStart("jyugemu_start.dat", 0, x);
    scene = new clCamera(GetKartModelNameEntry(g_characterId)->full);
    goalCamera = new ChallengeGoalCamera;
}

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
    (*hud)->RegisterOverlay(HUD_TIMER);
    (*hud)->RegisterOverlay(HUD_UNUSED_17);
    (*hud)->RegisterOverlay(HUD_UNUSED_18);
    (*hud)->RegisterOverlay(HUD_UNUSED_14);
}

#endif
