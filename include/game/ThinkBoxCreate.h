#ifndef GAME_THINKBOXCREATE_H
#define GAME_THINKBOXCREATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct AISystem;

#ifdef __cplusplus
extern "C" {
#endif

void AISystem_RenderAll(void *p, int flag);
void RankingMgr_UpdatePositions(struct AISystem *self);

float PseudoRandom_Next(void);
int PseudoRandom_NextIndex(void);
#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct PathManager;
extern struct PathManager *g_pathSystem;
#ifdef __cplusplus
}
#endif

#endif /* GAME_THINKBOXCREATE_H */
