#ifndef GAME_ITEMSHOWCASE_H
#define GAME_ITEMSHOWCASE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void ItemShowcase_Draw(void *p);
unsigned char ItemShowcase_Update(void *overlay);
void ItemShowcase_dtor(void *overlay, int flag);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMSHOWCASE_H */
