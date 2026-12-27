#ifndef GAME_NOKONOKO_NOKONOKO_H
#define GAME_NOKONOKO_NOKONOKO_H

/* game/nokonoko/NokoNoko.cpp: the Koopa Troopas of the Noko Noko challenge.
 * The challenge (clCGameDK.cpp) passes its own vector type as void * and
 * tests the FindNearest and CheckHitAndKill results as a byte, so
 * NokoNoko.cpp (which returns int and takes Vec *) keeps its own
 * definitions. The class is game/types/NokoNoko.h. */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void NokoNoko_Init(float speed);
void NokoNoko_Shutdown(void);
void NokoNoko_UpdateAll(void);
void NokoNoko_Render(void);
void NokoNoko_StopAllAlive(void);
int NokoNoko_CountDefeated(void);
/* Defined returning int (NokoNoko.cpp); clCGameDK's target masks the
 * result to a byte, so its callers see unsigned char. */
unsigned char NokoNoko_FindNearest(const struct Vec *pos, struct Vec *out);
unsigned char NokoNoko_CheckHitAndKill(struct Vec *pos, struct Vec *out, float radius);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NOKONOKO_NOKONOKO_H */
