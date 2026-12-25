#ifndef GAME_CONTINUESCENE_H
#define GAME_CONTINUESCENE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CoinCounter;
struct clSceneInterface;

#ifdef __cplusplus
extern "C" {
#endif

void CoinCounter_Draw(struct CoinCounter *p);
void CoinCounter_Show(struct CoinCounter *p);
void CoinCounter_Update(struct CoinCounter *p);
/* The continue scene's factory; it returns the new scene as the scene interface. */
struct clSceneInterface *clRsContinue00_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CONTINUESCENE_H */
