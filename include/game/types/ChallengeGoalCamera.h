#ifndef GAME_TYPES_CHALLENGEGOALCAMERA_H
#define GAME_TYPES_CHALLENGEGOALCAMERA_H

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

#endif /* GAME_TYPES_CHALLENGEGOALCAMERA_H */
