#ifndef GAME_CARDCREATE_PAGE_H
#define GAME_CARDCREATE_PAGE_H

/* Functions of CardCreate_Page.cpp that other units call: the service menu's
 * card-face prints, with the full flow and as a test. */
extern "C" {
void Sci2Card_StartFullCardFace(void);
void Sci2Card_StartTestCardFace(void);
}

#endif /* GAME_CARDCREATE_PAGE_H */
