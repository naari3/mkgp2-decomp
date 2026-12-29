#ifndef GAME_SCENEROLETRANSITIONS_H
#define GAME_SCENEROLETRANSITIONS_H

/* The continue scenes' factories (clRsContinue.cpp) that other
 * units call; each returns its new scene as the scene interface. */

struct clSceneInterface;

struct clSceneInterface *clRsContinueTA_Create(void);
struct clSceneInterface *clRsContinueBT_Create(void);
extern "C" {


}

#endif /* GAME_SCENEROLETRANSITIONS_H */
