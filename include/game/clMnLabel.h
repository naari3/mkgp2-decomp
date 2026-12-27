#ifndef GAME_CLMNLABEL_H
#define GAME_CLMNLABEL_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void clMnLabelManager_Draw(void);
int clMnLabel_Select(int sel);
int clMnLabel_Add(int cur);
void clMnLabelManager_Update(void);
void clMnLabelManager_Free(void);
void clMnLabelManager_Load(int layer);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct clMnTaskManager;
extern int g_labelLayer;
extern struct clMnTaskManager *g_labelTasks;
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNLABEL_H */
