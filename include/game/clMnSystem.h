#ifndef GAME_CLMNSYSTEM_H
#define GAME_CLMNSYSTEM_H

/* The menu system's factory (clMnSystem.cpp); it returns the new scene as
 * the scene interface. */

struct clSceneInterface;

#ifdef __cplusplus
extern "C" {
#endif

struct clSceneInterface *clMnSystem_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNSYSTEM_H */
