#ifndef GAME_COURSETABLES_H
#define GAME_COURSETABLES_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct stCSItemData;
struct ItemClassColor;

extern "C" {

int Chara_GetIconId(int chara);
const char *Chara_GetName(int id, int lang);
int Cup_GetModelResource(int cup, int mode);
const char *Cup_GetName(int id, int lang);
const char *Course_GetChallengeText(int course, int kind, int lang);
struct ItemClassColor *ItemClass_GetColor(int id);
struct stCSItemData *Item_GetDisplayXform(int item);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern const char *g_langTextFallback;
extern const char *g_langTexts[0xA0][2];
const char *Course_GetName(int id, int kind, int lang);
int Cup_GetSpriteResource(int course, int kind, int variant);
const char *Round_GetName(int id, int lang);

}

#endif /* GAME_COURSETABLES_H */
