#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_INITIALIZE_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_INITIALIZE_H

#ifdef __cplusplus
extern "C" {
#endif

void HSD_EndRender(void);
void HSD_StartRender(int);
int HSD_SetInitParameter(int param, ...);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_INITIALIZE_H */
