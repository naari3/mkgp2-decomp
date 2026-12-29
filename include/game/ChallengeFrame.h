#ifndef GAME_CHALLENGEFRAME_H
#define GAME_CHALLENGEFRAME_H

/* Steps that the challenge games (clCGame*) share in their frame. In their
 * own header so that only their users carry the inlines. */

#include "game/HudManager.h"
#include "game/CourseEnvironment.h"
#include "game/clsound/ClSound.h"
#include "game/types/LakituStart.h"
#include "game/HudPartMask.h"
#include "game/TransitionEffect.h"
#include "game/RaceClock.h"
#include "game/clDrawManager.h"
#include "game/clGame.h"
#include "game/ChallengeGoalCamera.h"
#include "game/SceneDrawInline.h"
#include "game/types/clCGame.h"
#include "game/types/clCamera.h"
#include "game/types/clCarObject.h"
#include "game/types/KartDriver.h"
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

/* What lies over the course: its last pass, the iris and the camera shake. */
static inline void Challenge_DrawOverCourse(clMap *&course)
{
    course->RenderSubsystemPass4_Timed();
    Challenge_DrawScreenEffects();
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

/* Past the goal: the kart rolls on at `scale` of its speed and the goal
 * camera looks at it. */
static inline void Challenge_RollPastGoal(clCarObject *&car, float scale, ChallengeGoalCamera *&goalCamera,
                                          clCamera *&scene)
{
    Challenge_CoastKart(car, scale);
    goalCamera->Update(scene, car->GetDriver()->GetKartRootMtx());
}

/* One frame off the time left; when it runs out, the challenge is over
 * (`finished`), and the driver drops the item and loses. */
static inline void Challenge_CountDown(unsigned char &finished, clCarObject *&car)
{
    g_raceTimeRemaining -= 1.0f / 60.0f;
    if (g_raceTimeRemaining < 0.0f) {
        g_raceTimeRemaining = 0.0f;
        finished = 1;
        car->GetDriver()->ResetOnTimeout();
    }
}

/* What runs each frame around the kart: the sound listener, Lakitu's
 * countdown and the course. */
static inline void Challenge_UpdateSurroundings(LakituStart *&lakitu, clMap *&course)
{
    clSound::updateListenerFromCourseCamera();
    lakitu->UpdateCountdown();
    course->UpdateAndCullZones_Timed();
}

/* The kart, Lakitu over it and the course's objects. */
static inline void Challenge_DrawKartAndCourse(clCarObject *&car, LakituStart *&lakitu, clMap *&course)
{
    car->Render(0);
    lakitu->RenderJObjIfWithinRange();
    course->RenderObjects_Timed();
}

/* The first frame after a challenge against the clock: shows the result
 * with the seconds left and turns the camera around the kart. */
inline void clCGame::ShowTimedResult(HudManager *&hud, clCamera *&scene, unsigned char cleared)
{
    if (cleared) {
        hud->ShowChallengeResult(1, CalcResultText(1, 0), (int)g_raceTimeRemaining);
        scene->SetMode(CAMERA_ORBIT);
    } else {
        hud->ShowChallengeResult(0, CalcResultText(0, 0), (int)g_raceTimeRemaining);
        scene->SetMode(CAMERA_ORBIT);
    }
}

/* Saves the result and ends the race. */
inline void clCGame::EndRace(int coins, unsigned int won)
{
    SaveResult(coins, won);
    g_raceEnded = 1;
    g_lakituStartAnimDone = 0;
}

#endif /* GAME_CHALLENGEFRAME_H */
