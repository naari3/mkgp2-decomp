#ifndef GAME_CLMNLABEL_H
#define GAME_CLMNLABEL_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

void clMnLabelManager_Draw(void);
int clMnLabel_Select(int sel);
int clMnLabel_Add(int cur);
void clMnLabelManager_Update(void);
void clMnLabelManager_Free(void);
void clMnLabelManager_Load(int layer);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
struct clMnTaskManager;
extern int g_labelLayer;
extern struct clMnTaskManager *g_labelTasks;
}

#endif /* GAME_CLMNLABEL_H */
