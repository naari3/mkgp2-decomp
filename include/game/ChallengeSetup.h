#ifndef GAME_CHALLENGESETUP_H
#define GAME_CHALLENGESETUP_H

#include "sound/SoundChannels.h"
#include "game/TransitionEffect.h"
#include "game/SceneDrawList.h"
#include "game/clRom.h"
#include "game/clDrawManager.h"
#include "game/HsdRefInline.h"
#include "game/HudManager.h"
#include "game/clGame.h"
#include "game/RaceClock.h"
#include "game/PreloadEffectResources.h"
#include "game/MiniGame.h"
#include "game/RaceBeginInline.h"
#include "game/RaceGameSetup.h"
#include "game/RaceSelection.h"
#include "game/ChallengeGoalCamera.h"
#include "game/clGameMain.h"
#include "game/types/RaceContextArray.h"
#include "game/types/clCamera.h"
#include "game/types/clCarObject.h"
#include "game/types/clShadow.h"
#include "game/CourseEnvironment.h"
#include "game/types/KartModelFiles.h"
#include "game/types/LakituStart.h"
#include "sysdolphin/baselib/lobj.h"

/* Steps of the setup that the challenge scenes (clCGame*) share. */

/* The course, its lights and the shadow under the karts, then the race
 * itself (RaceGame_StartWithCamera). */
static inline void ChallengeGame_CreateCourse(clMap *&environment, HSD_LObj *&lights, clShadow *&shadow)
{
    environment = new clMap;
    lights = HSD_LObjLoadDesc(GetCourseLightDesc());
    shadow = new clShadow(1000.0f, 0.1f, 0x100, 0x100, lights);
    RaceGame_StartWithCamera(&shadow);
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

/* Deletes what ChallengeGame_CreateCourse made. */
static inline void ChallengeGame_DeleteCourse(clMap *&environment, HSD_LObj *&lights, clShadow *&shadow)
{
    g_raceShadow = 0;
    if (shadow != 0) {
        delete shadow;
    }
    if (lights != 0) {
        HsdRef_Unref(lights);
    }
    delete environment;
}

/* Deletes what ChallengeGame_CreateCameras made. */
static inline void ChallengeGame_DeleteCameras(LakituStart *&lakitu, clCamera *&scene, ChallengeGoalCamera *&goalCamera)
{
    delete scene;
    delete lakitu;
    delete goalCamera;
}

/* Deletes the kart, no longer the player's. */
static inline void ChallengeGame_DeleteKart(clCarObject *&car)
{
    SetPlayerCarObject(0);
    delete car;
}

/* The end of the setup of the view: the wider camera and the HUD. */
static inline void ChallengeGame_FinishView(clCamera **scene, HudManager **hud)
{
    ProcessSystemTick(0);
    ChallengeGame_WidenView(scene);
    ChallengeGame_CreateHud(hud);
}

/* The player's kart at its place, facing along the course's start; path is
 * the clCarObject constructor's pathId. */
static inline void ChallengeGame_CreateKart(clCarObject *&car, Vec &pos, int path)
{
    car = new clCarObject(GetDisplayBufferIndex(), GetChara(), pos.x, pos.z, GetCourseStartYaw(), 0, 0, 1, path, 0, 0);
    car->SetPosition(&pos);
    car->GetDriver()->EnableEffects();
    SetPlayerCarObject(car);
}

/* The kart is the one played on this cabinet, with its effects. */
static inline void ChallengeGame_MakeLocalKart(clCarObject *&car)
{
    car->GetDriver()->EnableEffects();
    car->GetDriver()->SetLocalPlayer();
}

/* The race begins, with the game's own time limit. */
static inline void ChallengeGame_BeginTimed(clCamera *&scene)
{
    RaceGame_BeginWithCamera(scene);
    g_raceTimeRemaining = MiniGame_GetTimerValue();
}

/* The same, with the effects it needs loaded: a FXSET_* and those of every
 * race. */
static inline void ChallengeGame_BeginWithEffects(clCamera *&scene, int effectSet)
{
    ChallengeGame_BeginTimed(scene);
    PreloadEffectResources(effectSet);
    PreloadRaceEffects();
}

#endif
