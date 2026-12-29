#ifndef GAME_CHALLENGEGOALCAMERA_H
#define GAME_CHALLENGEGOALCAMERA_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

struct ChallengeGoalCamera;
struct clCamera;
/* mtx: the kart's root matrix (KartDriver::GetKartRootMtx), 3x4 floats. */

}

struct clCamera;

struct clACamera;

/* The camera the mini-games cut to at the goal: an animated clACamera
 * (ChallengeGoalCamera::Update ticks it and loads it into GX). */
struct ChallengeGoalCamera {
    clACamera *scene;
    float t;
    ChallengeGoalCamera();
    ~ChallengeGoalCamera();

    void Update(clCamera *cam, float (*mtx)[4]);
};

#endif /* GAME_CHALLENGEGOALCAMERA_H */
