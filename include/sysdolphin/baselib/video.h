#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_VIDEO_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_VIDEO_H

/* Declarations of sysdolphin's video.c functions that game units call
 * (the definitions' types; typedefs written as the builtins they name). */

#ifdef __cplusplus
extern "C" {
#endif
void HSD_VICopyXFBAsync(int rpass);
void HSD_VIDrawDoneXFBAll(void);
void HSD_VISetBlack(int black);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_VIDEO_H */
