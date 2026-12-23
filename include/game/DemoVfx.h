#ifndef GAME_DEMOVFX_H
#define GAME_DEMOVFX_H

/* game/DemoVfx.cpp: the screen-space particle layer of the boss Koopa coin
 * game and its attract demo (clCGameKP.cpp, clCGameDemoKP.cpp). The callers
 * pass the layer as void *, so DemoVfx.cpp keeps its typed definitions. */

#ifdef __cplusplus
extern "C" {
#endif

void DemoVfx_Draw(void *self);
void DemoVfx_Update(void *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DEMOVFX_H */
