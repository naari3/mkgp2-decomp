#ifndef GAME_CALCSOUNDDIRECTION_H
#define GAME_CALCSOUNDDIRECTION_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartDriver;
struct PathManager;

#ifdef __cplusplus
extern "C" {
#endif

float CalcSoundDirection(struct KartDriver *render, struct PathManager *path, float *steer, int flag);
void CourseBgm_Free(void);
void CourseBgm_Load(void);
void SoundDirection_DebugDraw(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CALCSOUNDDIRECTION_H */
