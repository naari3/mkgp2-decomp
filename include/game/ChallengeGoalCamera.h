#ifndef GAME_CHALLENGEGOALCAMERA_H
#define GAME_CHALLENGEGOALCAMERA_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

struct ChallengeGoalCamera;
struct clCamera;
/* mtx: the kart's root matrix (KartDriver::GetKartRootMtx), 3x4 floats. */
void ChallengeGoalCamera_Update(struct ChallengeGoalCamera *self, struct clCamera *cam, float (*mtx)[4]);

}

#endif /* GAME_CHALLENGEGOALCAMERA_H */
