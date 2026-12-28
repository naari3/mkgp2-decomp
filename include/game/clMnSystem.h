#ifndef GAME_CLMNSYSTEM_H
#define GAME_CLMNSYSTEM_H

/* The menu system's factory (clMnSystem.cpp); it returns the new scene as
 * the scene interface. */

struct clSceneInterface;

extern "C" {

struct clSceneInterface *clMnSystem_Create(void);

}

#endif /* GAME_CLMNSYSTEM_H */
