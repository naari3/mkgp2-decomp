#ifndef GAME_NOKONOKO_NOKONOKO_H
#define GAME_NOKONOKO_NOKONOKO_H

/* game/nokonoko/NokoNoko.c: the Koopa Troopas of the Noko Noko challenge.
 * The challenge (clCGameDK.cpp) passes its own vector type as void * and
 * tests the FindNearest and CheckHitAndKill results as a byte, so
 * NokoNoko.c (which returns int and takes Vec *) keeps its own
 * definitions. The class is game/types/NokoNoko.h. */

#ifdef __cplusplus
extern "C" {
#endif

void NokoNoko_Init(float speed);
void NokoNoko_Shutdown(void);
void NokoNoko_UpdateAll(void);
void NokoNoko_Render(void);
void NokoNoko_StopAllAlive(void);
int NokoNoko_CountDefeated(void);
unsigned char NokoNoko_FindNearest(void *pos, void *out);
unsigned char NokoNoko_CheckHitAndKill(void *pos, void *hit, float radius);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NOKONOKO_NOKONOKO_H */
