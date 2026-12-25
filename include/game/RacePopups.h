#ifndef GAME_RACEPOPUPS_H
#define GAME_RACEPOPUPS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clCTaskInterface;

#ifdef __cplusplus
extern "C" {
#endif

struct clCTaskInterface *clStartGo_Create(int layer, int id);
void clStartGo_Load(void);
void clStartGo_Unload(void);
struct clCTaskInterface *clStartNum_Create(int kind, int layer, int id);
void clStartNum_Load(void);
void clStartNum_Unload(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACEPOPUPS_H */
