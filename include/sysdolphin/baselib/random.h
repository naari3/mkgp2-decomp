#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_RANDOM_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_RANDOM_H

/* Data and functions of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern int *HSD_RandSeedPtr;
float HSD_Randf(void);
int HSD_Randi(int range);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_RANDOM_H */
