#ifndef GAME_SCENEROLETRANSITIONS_H
#define GAME_SCENEROLETRANSITIONS_H

/* The continue scenes' factories (SceneRoleTransitions.cpp) that other
 * units call; each returns its new scene as the scene interface. */

struct clSceneInterface;

#ifdef __cplusplus
extern "C" {
#endif

struct clSceneInterface *clRsContinueTA_Create(void);
struct clSceneInterface *clRsContinueBT_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENEROLETRANSITIONS_H */
