#ifndef GAME_CLCSSCENENEXTRACEGP_H
#define GAME_CLCSSCENENEXTRACEGP_H

/* The grand prix next-race scene's factory (clCSSceneNextRaceGP.cpp); it returns the new scene as the
 * scene interface. */

struct clSceneInterface;

#ifdef __cplusplus
extern "C" {
#endif

struct clSceneInterface *clCSSceneNextRaceGP_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCSSCENENEXTRACEGP_H */
