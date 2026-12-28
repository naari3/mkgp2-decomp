#ifndef GAME_CLCSSCENEACCOLADETA_H
#define GAME_CLCSSCENEACCOLADETA_H

/* The scene's factory; it returns the new scene as the scene interface. */
struct clSceneInterface;
extern "C" {
struct clSceneInterface *clCSSceneAccoladeTA_Create(void);
}

#endif /* GAME_CLCSSCENEACCOLADETA_H */
