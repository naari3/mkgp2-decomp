#ifndef GAME_CHALLENGEGOALCAMERA_H
#define GAME_CHALLENGEGOALCAMERA_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct ChallengeGoalCamera;
struct clCamera;
/* mtx: the kart's root matrix (KartDriver_GetKartRootMtx), 3x4 floats. */
void ChallengeGoalCamera_Update(struct ChallengeGoalCamera *self, struct clCamera *cam, const float *mtx);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CHALLENGEGOALCAMERA_H */
