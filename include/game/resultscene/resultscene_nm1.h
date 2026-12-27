#ifndef GAME_RESULTSCENE_RESULTSCENE_NM1_H
#define GAME_RESULTSCENE_RESULTSCENE_NM1_H

/* The functions of resultscene/resultscene_nm1.cpp that other units call,
 * as they are defined there. */

struct clSceneInterface;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char has_title_changed();
struct clSceneInterface *clCSSceneGetTitle_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RESULTSCENE_RESULTSCENE_NM1_H */
