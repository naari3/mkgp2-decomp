#ifndef GAME_CHALLENGEDRIVE_H
#define GAME_CHALLENGEDRIVE_H

/* How a challenge game (clCGame*) drives its kart each frame. */

#include "game/ChallengeInput.h"
#include "game/clGame.h"
#include "game/types/clCGame.h"
#include "game/types/clCamera.h"
#include "game/types/clCarObject.h"
#include "game/types/InputPlayer.h"

/* Whether the kart is held on its brake: the race is on and the player does
 * nothing. */
static inline bool Challenge_HoldsBrake(float accel, float brake)
{
    return Input_IsIdle(accel, brake) && IsRaceStarted();
}

/* How far the player steps on the accelerator; with automatic acceleration
 * the kart drives by itself. */
static inline float Challenge_Accelerator(clInputInterface *input)
{
    return g_autoAccelerate == 0 ? input->GetAccelerator() : 0.8f;
}

/* The player drives the kart, and the camera follows it. */
inline void clCGame::DriveKart(clInputInterface *input, clCarObject *&car, clCamera *&scene)
{
    float brake;
    float accel = Challenge_Accelerator(input);
    brake = input->GetBrake();
    if (HandleBrakeInput(Challenge_HoldsBrake(accel, brake)) == 1) {
        accel = 1.0f;
    }
    car->ApplyInput(input->GetSteering(), accel, brake, IsRaceStarted());
    car->FrameUpdate(0);
    car->UpdateCamera(scene, 0);
}

#endif /* GAME_CHALLENGEDRIVE_H */
