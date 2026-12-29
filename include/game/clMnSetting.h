#ifndef GAME_CLMNSETTING_H
#define GAME_CLMNSETTING_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clInputInterface;
struct clMnSetting;

extern "C" {

int MenuInput_GetDir(clInputInterface *input);
struct clMnSetting *clMnSetting_GetInstance(void);
void clMnSetting_Destroy(void);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern const int g_countdownFrames;
extern const int g_mnFadeFrames;
extern const int g_mnProceedButtons[2];
extern const float g_pedalPromptX;
extern const float g_pedalPromptY;
extern const int g_namCamMenuTime, g_namCamMenuTimeShort;
extern const int g_namCamSkipTime, g_namCamReviewTime;
}

#include "game/Debug.h"
#include "game/CupRoundTable.h"
#include "game/clYokome.h"

/*
 * clMnSetting (RTTI): the singleton that carries the menu choices of the
 * card mode (clMnSetting_GetInstance, game/clMnSetting.cpp) on top of the
 * card's unlock state (clMnCardInfo).
 */
typedef unsigned char u8;

/* x8, xc and the arrays a1..f4 and x134: only Init writes them (some
 * entries 1, how many depending on the card reader's state); no code in
 * the binary reads them, so they keep placeholder names. */
struct clMnCardInfo {
    virtual ~clMnCardInfo() {}
    int checkCount;
    int x8;
    u8 xc;
    u8 a1[6]; u8 b1[6]; u8 e1[6]; u8 c1[6][4]; u8 d1[6][4]; u8 f1[6][4];
    u8 a2[6]; u8 b2[6]; u8 c2[6][4]; u8 d2[6][4];
    u8 a3[6]; u8 b3[6]; u8 c3[6][4]; u8 d3[6][4];
    u8 a4[6]; u8 b4[6]; u8 c4[6][4]; u8 d4[6][4]; u8 f4[6][4];
    int x134[6];
    char pad14c[0xC];
    short name[6];          /* the card name, copied out by CopyName */
    int chara;
    clMnCardInfo() { Init(); }
    void Init();
    void CopyName(void *dst);
    void Reset();
    void IncCardCheckCount();
};
struct clMnSetting : clMnCardInfo {
    int role;
    int mode; /* enum GameMode; VS when the PCBs are linked */
    int roundIndex;
    int cup;
    int longRound;
    int reverse;
    int variant;
    int pad184;
    int items[3];
    unsigned char standalone;  /* clMnSystem skips the link and runs as role 0 */
    unsigned char flag195;
    unsigned char flag196;
    unsigned char classChosen; /* the GP menu took the class from the card */
    int GetMode() const { return mode; }
    int GetChara() const { return chara; }
    clMnSetting() : standalone(0), flag195(0), flag196(0), classChosen(0) {
        DebugPrintf("clMnSetting _ct\n");
        CupRoundTable::GetInstance();
        JobRunner_GetInstance();
        role = 0;
        mode = 0;
        roundIndex = 0;
        cup = 1;
        longRound = 0;
        reverse = 0;
        variant = 0;
        items[0] = 0x2B;
        items[1] = 0x2D;
        items[2] = 0x32;
    }
    virtual ~clMnSetting();
    void SetCup(int value);  /* defined in UISeHelpers.cpp */
};

#endif /* GAME_CLMNSETTING_H */
