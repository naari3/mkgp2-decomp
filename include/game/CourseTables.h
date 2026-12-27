#ifndef GAME_COURSETABLES_H
#define GAME_COURSETABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ShowXform;
struct ItemClassColor;

#ifdef __cplusplus
extern "C" {
#endif

int Chara_GetIconId(int chara);
const char *Chara_GetName(int id, int lang);
int Cup_GetModelResource(int cup, int mode);
const char *Cup_GetName(int id, int lang);
const char *Course_GetChallengeText(int course, int kind, int lang);
struct ItemClassColor *ItemClass_GetColor(int id);
#ifndef COURSETABLES_OWNER /* the callers' view; CourseTables.c defines it differently */
struct ShowXform *Item_GetDisplayXform(int item);
#endif

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern void *g_langTextFallback;
extern const char *g_langTexts[0xA0][2];
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

const char *Course_GetName(int id, int kind, int lang);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COURSETABLES_H */
