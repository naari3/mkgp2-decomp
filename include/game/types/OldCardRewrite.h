#ifndef GAME_TYPES_OLDCARDREWRITE_H
#define GAME_TYPES_OLDCARDREWRITE_H

/* OldCardRewrite (0x30): the step of the card flow (clFlowCard +0x24) for a
 * Mario Kart Arcade GP 1 card (version 0/1): it says so and asks whether to
 * rewrite the card as a GP 2 card, after which GP 1 can no longer use it.
 * The result scene's card menu (clRsCard) runs it too.
 * Its members are defined in game/flowcard/old_card_rewrite.hpp, which only
 * clFlowCard.cpp includes; other units call them out of line. */

#include "game/types/clFlowCard.h"   /* Own */
#include "game/flowcard/own.hpp"     /* OwnX */
#include "game/GetLangText.h"
#include <vector>

struct FlowPanel;
struct ChoicePanel;
struct CoinCounter;
namespace nsMenuUtil { struct clMenuNode; }

struct OldCardRewrite {
    /* Steps: wait for the panel, let the player rewrite the card or not
     * (CHOICE), show "data transferred" or eject the card, close. NOTICE
     * shows a message (cards off, or no new card for a used-up card); ERROR
     * an E5x code. */
    enum State {
        STATE_OPEN = 0,
        STATE_CHOICE = 1,
        STATE_ACCEPTED = 2,
        STATE_EJECT = 3,
        STATE_CLOSE = 4,
        STATE_DONE = 5,
        STATE_NOTICE = 6,
        STATE_ERROR = 7
    };
    int state;
    float timeLeft;
    Own<FlowPanel> msg;
    OwnX<ChoicePanel> panel;
    Own<CoinCounter> credit;
    std::vector<nsMenuUtil::clMenuNode *> nodes;
    unsigned char ok;
    unsigned char withItems;
    int errCode;
    const char *errTex;
    unsigned char unused2C; /* cleared by the constructor, never read */
    OldCardRewrite(unsigned char withItems);
    ~OldCardRewrite();
    bool EjectDone();
    void TickPanelOpen();
    void TickChoice();
    void TickAccepted();
    void Finish();
    void TickEject();
    void Update();
    void Draw();
    bool IsDone() { return state == STATE_DONE ? true : false; }
    void SetError(int code, int tex) {
        errCode = code;
        errTex = GetLangText(tex, -1);
        state = STATE_ERROR;
    }
};

#endif /* GAME_TYPES_OLDCARDREWRITE_H */
