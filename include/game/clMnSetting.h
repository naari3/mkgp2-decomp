#ifndef GAME_CLMNSETTING_H
#define GAME_CLMNSETTING_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct InputPlayer;

#ifdef __cplusplus
extern "C" {
#endif

int MenuInput_GetDir(struct InputPlayer *input);
clMnSetting *clMnSetting_GetInstance(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNSETTING_H */
