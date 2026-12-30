#ifndef GAME_TYPES_CLFLOWROUND_H
#define GAME_TYPES_CLFLOWROUND_H

#include "game/types/clFlowProcess.h"
#include "game/types/FlowTileState.h"
#include "game/types/ResCtrl.h"

struct Sprite;
struct ReverseMark;

/* One round tile: its animation state (SetTileState), which tile art
 * it shows (0 cleared, 1 next to play, 2 locked), the step and frame of the
 * current animation, and its sprite. */
struct RoundSlot {
    int state;
    int variant;
    int step;
    int frame;
    Sprite *spr;
    void Free();
};

/* The round select flow of a cup: a tile per round, cleared, next or locked
 * (clFlowRound.cpp). */
struct clFlowRound : clFlowProcess {
    /* phase: Update's steps; nextPhase moves to the next one. */
    enum Phase {
        PHASE_OPEN = 0,
        PHASE_SELECT = 1,
        PHASE_DECIDED = 2,
        PHASE_CLOSE = 3
    };
    int round;
    int unlocked;
    char padC[0x1C - 0xC];
    int phase;           /* 0x1C */
    unsigned char nextPhase; /* 0x20: advance the phase next frame */
    int phaseTimer;      /* 0x24: frames in this phase */
    Sprite *roundLine;     /* tab_ROUNDsel_line.bin at (275, 211), deleted once a round is chosen */
    RoundSlot slots[4];
    int nextScene;
    int titleState;         /* FlowBannerState, of title */
    int titleIndex;
    Sprite *title;          /* the round title (s_roundTitle) */
    unsigned char timerOn;
    float timeLeft;
    ResCtrl cupPanel;       /* cup picture, by how far the cup is cleared */
    Sprite *challengeMsg;  /* ani_ROUNDsel_msg_chok.bin at (575, 266), only when the fourth round is unlocked */
    Sprite *guide;          /* the guide bar (sprite 0x1DD, as clFlow's), message 0x1AE4 */
    ResCtrl modePanel;      /* mode 1 only (0x15F4); RES_BLANK otherwise */
    enum Rounds { ROUNDS_NORMAL, ROUNDS_URA };
    unsigned char mode;     /* ROUNDS_URA: the URA rounds (g_roundIndex 4-7) */
    float cupBannerAlpha;
    float courseAlpha;
    float roundLabelAlpha;
    Sprite *arrowLeft;
    Sprite *arrowRight;
    unsigned char showArrowLeft;
    unsigned char showArrowRight;
    ReverseMark *reverseMark; /* mode 1 only */
    clFlowRound();
    virtual ~clFlowRound();
    virtual int Update();
    void CloseTitle();
    void MoveSelection();
    void UpdateReverseMark();
    void ResetState();
    void PickFirstRound(int base);
    void ShowCupPanel();
    void CreateGuide();
    void CreateArrows();
    void FadeOut();
    void TickTitle();
    virtual void Draw();
    int SetTileState(int index, int state);
    void SetTitle(int idx);
private:
    /* Ordinary functions that automatic inlining expands into their only
     * callers (clFlowRound.cpp, "ASSUMED function boundaries"). */
    void PlaceArrows();
    void CreateTitle();
    int CheckDecide();
    void UpdateTile(int index);
    void CreateTile(int index, int base, float dy, float scale);
};

#endif
