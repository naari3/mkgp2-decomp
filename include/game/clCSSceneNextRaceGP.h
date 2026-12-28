#ifndef GAME_CLCSSCENENEXTRACEGP_H
#define GAME_CLCSSCENENEXTRACEGP_H

/* The grand prix next-race scene's factory (clCSSceneNextRaceGP.cpp); it returns the new scene as the
 * scene interface. */

struct clSceneInterface;

extern "C" {

struct clSceneInterface *clCSSceneNextRaceGP_Create(void);

}

#endif /* GAME_CLCSSCENENEXTRACEGP_H */
