#ifndef GAME_TYPES_CLFLOWCUP_H
#define GAME_TYPES_CLFLOWCUP_H

/* The cup select flow (game/clFlowCup.cpp; TickSlot animates its
 * cup icons, RefreshUnlocks refreshes the rounds). */
#include "game/sprite/Sprite.h"
#include "game/types/clFlowProcess.h"
#include "game/types/FlowTileState.h"

/* One cup icon: its animation state machine (TickSlot). */
struct CupSlot {
    int state;
    int phase; /* of TILE_CHOSEN */
    enum ChosenPhase { CHOSEN_RAISE, CHOSEN_MOVE, CHOSEN_DONE };
    int ticks;
    Sprite *sprite;
    void Free();
};

/* roundState: what a round's marker shows; picks one of its sprites. */
enum RoundMarkState {
    ROUND_MARK_HIDDEN = -1, /* locked: no marker */
    ROUND_MARK_NEXT = 0,    /* the round to unlock next */
    ROUND_MARK_OPEN = 1     /* an unlocked round */
};

/* The sprites of a round marker, by RoundMarkState. */
struct RoundMark {
    Sprite *sprites[2];
};

/* g_cupIconIds: icon label/sub anim params and the icon position. */
struct CupIcon {
    short label;
    short sub;
    float x;
    float y;
};

/* The cup select flow: the cup icons, the rounds each cup has unlocked, and
 * the pick (clFlowCup.cpp). */
class clFlowCup : public clFlowProcess {
public:
    /* state: Update's steps; `advance` moves to the next one. */
    enum State {
        STATE_OPEN = 0,      /* the cup tiles come in */
        STATE_SELECT = 1,
        STATE_DECIDED = 2,
        STATE_CLOSE = 3,
        STATE_PAGE_TURN = 4  /* switch between the two cup pages, then STATE_SELECT */
    };
    int cursor; /* the highlighted cup tile of the page, 0..7 */
    int nextScene;
    int state;
    unsigned char advance;
    int timer;
    Sprite *pageBack;     /* page back: anim 0x185, 0x18F on page 1 (names from the anims) */
    Sprite *message;
    CupSlot slots[9];
    Sprite *banner;       /* the cup banner (g_cupBannerIds) */
    int bannerState;      /* FlowBannerState */
    int unlockedRounds;   /* rounds open on this page (RefreshUnlocks) */
    int bannerSel;
    unsigned char showPageBack; /* pageBack created (frame 40 of the intro) */
    int roundState[4];    /* RoundMarkState per round */
    float timeLeft;
    RoundMark marks[4];
    Sprite *pageTitle;    /* anim 0x184, 0x18E on page 1 */
    Sprite *pageCaption;  /* anim 0x1DD, 0x1C7 on page 1 */
    short *labelParam;    /* anim params of `message`: the laurel and the trophy */
    short *valueParam;
    Sprite *arrowLeft;
    Sprite *arrowRight;
    unsigned char showArrowLeft;
    unsigned char showArrowRight;
    float markAlpha;
    /* mode: the cup page shown; the second needs every cup cleared in 3rd or better. */
    enum Page { PAGE_FIRST, PAGE_SECOND };
    unsigned char mode;
    float frameSlideX;
    float cupSlideX;
    Sprite *icons[9];
    Sprite *switchBack;   /* the same three, played when the page flips */
    Sprite *switchTitle;
    Sprite *switchCaption;
    unsigned char lastCupOpen;       /* the eighth cup icon is shown on page 0 / page 1 */
    unsigned char lastCupOpenSecond;

    clFlowCup();
    void ResetSlots();
    virtual ~clFlowCup();
    virtual int Update();
    void ShowPageTitle();
    void ResetState();
    void CreateRoundMarks();
    void CreatePage();
    void TickPageTurn();
    void CreatePageBack();
    void FinishPageTurn();
    void PlaceIcons();
    void SlideCaption();
    void StartSelection();
    void MoveCursor();
    void CheckDecide();
    void TickDecided();
    void TickBanner();
    virtual void Draw();
    void DrawChosenCup();
    void TurnPage(int mode, int cursor);
    int SetTileState(int index, int state);
    unsigned char TickSlot(int index);
    void RefreshUnlocks(int round);
    void RefreshLaurel();
    void DrawSide();
    void SetMarkAlpha(float a);
    void ShowCupBanner(int sel);
    void UpdateSides();
    int GetRound();
    void ShowTile(CupSlot *slot, int index, int anim, float dy);
private:
    /* Ordinary functions automatic inlining expands into their callers
     * (clFlowCup.cpp, "Plain helpers"). */
    void CreateBanner();
    void CountDown();
    void StopTimer();
};

#endif /* GAME_TYPES_CLFLOWCUP_H */
