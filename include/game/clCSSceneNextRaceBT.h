#ifndef GAME_CLCSSCENENEXTRACEBT_H
#define GAME_CLCSSCENENEXTRACEBT_H

/* The battle next-race scene's factory (clCSSceneNextRaceBT.cpp); it returns the new scene as the
 * scene interface. */

struct clSceneInterface;

#ifdef __cplusplus
extern "C" {
#endif

struct clSceneInterface *clCSSceneNextRaceBT_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCSSCENENEXTRACEBT_H */
