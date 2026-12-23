#ifndef GAME_COURSETABLES_H
#define GAME_COURSETABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ShowXform;

#ifdef __cplusplus
extern "C" {
#endif

int Chara_GetIconId(int chara);
const char *Chara_GetName(int id, int lang);
int Cup_GetModelResource(int cup, int mode);
const char *Cup_GetName(int id, int lang);
float *ItemClass_GetColor(int a);
struct ShowXform *Item_GetDisplayXform(int item);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COURSETABLES_H */
