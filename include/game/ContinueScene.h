#ifndef GAME_CONTINUESCENE_H
#define GAME_CONTINUESCENE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CoinCounter;
struct clSceneInterface;

extern "C" {

/* The continue scene's factory; it returns the new scene as the scene interface. */
struct clSceneInterface *clRsContinue00_Create(void);

}

#endif /* GAME_CONTINUESCENE_H */
