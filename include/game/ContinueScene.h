#ifndef GAME_CONTINUESCENE_H
#define GAME_CONTINUESCENE_H

struct clSceneInterface;

extern "C" {

/* The continue scene's factory; it returns the new scene as the scene interface. */
struct clSceneInterface *clRsContinue00_Create(void);

}

#endif /* GAME_CONTINUESCENE_H */
