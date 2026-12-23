#ifndef GAME_COINSYSTEM_H
#define GAME_COINSYSTEM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CoinRows_DrawTimed(void);
struct CoinSpawn;
int CoinSystem_Init(struct CoinSpawn *table, int mode);
void CoinSystem_Shutdown(void);
void CoinSystem_TimedUpdate(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COINSYSTEM_H */
