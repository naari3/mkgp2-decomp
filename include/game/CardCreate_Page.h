#ifndef GAME_CARDCREATE_PAGE_H
#define GAME_CARDCREATE_PAGE_H

/* Functions of CardCreate_Page.cpp that other units call: the service menu's
 * card receipts, with the full flow and as a test. */
#ifdef __cplusplus
extern "C" {
#endif
void Sci2Card_StartFullReceipt(void);
void Sci2Card_StartTestReceipt(void);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CARDCREATE_PAGE_H */
