#ifndef GAME_CLMNLABEL_H
#define GAME_CLMNLABEL_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

/* The labels clMnLabel_Select takes (kMnLabelResIds); the card menu's: */
enum MnLabel {
    MNLABEL_CHECK_CARD = 15,  /* "マリオカードのデータを確認します" (the card browser) */
    MNLABEL_RENEW_CARD = 16,  /* "マリオカードを更新しますか？" */
    MNLABEL_MAKE_CARD = 17,   /* "マリオカードを作りますか？" */
    MNLABEL_HAVE_CARD = 18    /* "マリオカードを持っていますか？" */
};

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
