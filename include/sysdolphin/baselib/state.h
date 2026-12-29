#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_STATE_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_STATE_H

/* Functions of baselib/state.c that the game calls. */

#ifdef __cplusplus
extern "C" {
#endif

/* The groups HSD_StateInvalidate forgets (names of doldecomp/melee's
 * baselib/state.h, except EVERY_GROUP: the seven bits written out). */
#define HSD_STATE_ALL (-1)
#define HSD_STATE_PRIMITIVE 0x1
#define HSD_STATE_VTX_ATTR 0x2
#define HSD_STATE_COLOR_CHANNEL 0x4
#define HSD_STATE_TEV_STAGE 0x8
#define HSD_STATE_TEV_REGISTER 0x10
#define HSD_STATE_TEX_COORD_GEN 0x20
#define HSD_STATE_RENDER_MODE 0x40
#define HSD_STATE_EVERY_GROUP 0x7F
void HSD_StateInvalidate(int mask);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_STATE_H */
