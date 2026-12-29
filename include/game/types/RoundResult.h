#ifndef GAME_TYPES_ROUNDRESULT_H
#define GAME_TYPES_ROUNDRESULT_H

/*
 * clRsInfomation (the game's own name and spelling, from the log lines of its
 * constructor and destructor): what the race just finished leaves for the result, ending and
 * next-race scenes. One instance lives in the static buffer g_roundResultBuffer
 * (0x24 bytes); RoundResult_GetInstance builds it on first use and
 * RoundResult_Destroy clears it (game/RoundResult.cpp).
 *
 * ROUNDRESULT_IMPL: the constructor, destructor and the buffer's operator
 * new / delete, for game/RoundResult.cpp, which has what they use.
 */
typedef struct clRsInfomation clRsInfomation;
struct clRsInfomation {
    unsigned char rankImproved; /* 0x00 the cup rank went up (PlayerData::Record*Clear) */
    unsigned char firstClear;   /* 0x01 this course was completed for the first time */
    unsigned char hasNext;      /* 0x02 nextCup / nextRound are set */
    int nextCup;                /* 0x04 */
    int nextRound;              /* 0x08 */
    unsigned char challengeShown; /* 0x0C the accolade offered the coin challenge;
                                   RaceHudTransition then moves to cup + 8 */
    unsigned char showResult;   /* 0x0D clRsInfomation::UpdateShowResult */
    /* 0x0E, 0x0F: only the constructor writes them (no store in the game
     * reaches them), so clMnSystem's branch for a set flagE (play already
     * confirmed; flagF picks its first state) never runs. */
    unsigned char flagE;
    unsigned char flagF;
    unsigned char HasEnding() const { return ending >= 0; }
    int ending;                 /* 0x10 clCSSceneEnding index, -1 for none */
    unsigned char done;         /* 0x14 */
    int coins;                  /* 0x18 coins collected this round */
    int coinGoal;               /* 0x1C coins placed on the course */
    unsigned char challengeGoal; /* 0x20 NokoNokoChallenge's result; not reset */
#if defined(__cplusplus) && defined(ROUNDRESULT_IMPL)
    clRsInfomation() {
        rankImproved = 0;
        firstClear = 0;
        hasNext = 0;
        nextCup = -1;
        nextRound = -1;
        challengeShown = 0;
        showResult = 0;
        flagE = 0;
        flagF = 0;
        ending = -1;
        done = 0;
        coins = 0;
        coinGoal = 0;
        DebugPrintf("clRsInfomation : _ct.\n");
    }
    ~clRsInfomation() { DebugPrintf("clRsInfomation : _dt.\n"); }
    /* The one instance lives in g_roundResultBuffer. */
    static void *operator new(size_t) { void *p = g_roundResultBuffer; return p; }
    static void operator delete(void *);
#endif
#ifdef __cplusplus
    /* Set by the accolade when the next race is known. */
    void SetNext(int cup, int round) {
        hasNext = 1;
        nextCup = cup;
        nextRound = round;
    }
    void UpdateShowResult();
    int SelectCardMode();
#endif
};

void RoundResult_Destroy(void);
clRsInfomation *RoundResult_GetInstance(void);
#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_ROUNDRESULT_H */
