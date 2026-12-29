#ifndef GAME_CHALLENGEDRIVE_H
#define GAME_CHALLENGEDRIVE_H

/* How a challenge game (clCGame*) drives its kart each frame. */

#include "game/ChallengeInput.h"
#include "game/RaceClock.h"
#include "game/clGame.h"
#include "game/types/clCGame.h"
#include "game/types/clCamera.h"
#include "game/types/clCarObject.h"
#include "game/types/InputPlayer.h"

/* Whether the kart is held on its brake: the race is on and the player does
 * nothing. */
static inline bool Challenge_HoldsBrake(float accel, float brake)
{
    bool holding = false;
    if (Input_IsIdle(accel, brake) && IsRaceStarted()) {
        holding = true;
    }
    return holding;
}

/* The player drives the kart, and the camera follows it. */
static inline void Challenge_DriveKart(clCGame *game, clInputInterface *input, clCarObject *&car, clCamera *&scene)
{
    float brake;
    float accel;
    if (g_autoAccelerate == 0) {
        accel = input->GetAccelerator();
    } else {
        accel = 0.8f;
    }
    brake = input->GetBrake();
    if (game->HandleBrakeInput(Challenge_HoldsBrake(accel, brake)) == 1) {
        accel = 1.0f;
    }
    car->ApplyInput(input->GetSteering(), accel, brake, IsRaceStarted());
    car->FrameUpdate(0);
    car->UpdateCamera(scene, 0);
}

#endif /* GAME_CHALLENGEDRIVE_H */
