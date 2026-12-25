#ifndef GAME_SPRITEGROUPCREATE_H
#define GAME_SPRITEGROUPCREATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char IsCardValid(void);
void SpriteGroup_CreateOrInit(void *out, const int *resource, int mode, float x, float y);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char VsBonus_IsEnabled(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SPRITEGROUPCREATE_H */
