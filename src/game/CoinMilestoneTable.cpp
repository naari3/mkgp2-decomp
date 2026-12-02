/*
 * 0x80216568..0x80218B5C: post-race coin reward calculation, the
 * coin/milestone table lookups and setup, a row of text sprites and the
 * "insert card" prompt tasks.
 */

#include "game/CoinMilestone.h"
#include "game/FadeLogo.h"
/* --- owned .data 0x804EDB40..0x804EDB90 (tools/own_data.py) --- */
extern "C" char lbl_803C44C4[];
extern "C" char lbl_803C44D0[];
extern "C" char lbl_803C44E0[];
extern "C" char lbl_803C44EC[];
extern "C" char lbl_803C44F8[];
extern "C" char lbl_803C4504[];
extern "C" char lbl_803C4510[];
extern "C" char lbl_803C451C[];
extern "C" char lbl_806DAE98[];
extern "C" char lbl_806DAEA0[];
extern "C" char lbl_806DAEA8[];
#pragma force_active on
extern "C" const char * lbl_804EDB40[10][2] = { (const char *)&lbl_803C44C4, (const char *)&lbl_806DAE98, (const char *)&lbl_803C44D0, (const char *)&lbl_806DAE98, (const char *)&lbl_806DAEA0, (const char *)&lbl_806DAE98, (const char *)&lbl_803C44E0, (const char *)&lbl_806DAE98, (const char *)&lbl_803C44EC, (const char *)&lbl_806DAE98, (const char *)&lbl_806DAEA8, (const char *)&lbl_806DAE98, (const char *)&lbl_803C44F8, (const char *)&lbl_806DAE98, (const char *)&lbl_803C4504, (const char *)&lbl_806DAE98, (const char *)&lbl_803C4510, (const char *)&lbl_806DAE98, (const char *)&lbl_803C451C, (const char *)&lbl_806DAE98 };
#pragma force_active reset
extern "C" 
#include "game/types/CoinTimeTable.h"

/*
 * Coin reward tables inside the rodata pool at CalcEarnedCoins_rodata_803C3F50. The original
 * TU owned them as static const arrays (addressed off the pool base), so
 * CalcEarnedCoins does not match until that rodata is split into this TU.
 */
typedef struct CoinRodata {
    char pad000[0x408];
    int winBonus[3];
    int positionGP[4][4];
    int positionVS[3][4];
    int timeBonusA[4];
    int timeBonusB[4];
    int perfectBonus[3];
    float parTime[8][2];
    char pad530[0x7DC - 0x530];
    CoinTimeTable timesFwd;
    char pad8DC[0xAFC - 0x8DC];
    CoinTimeTable timesRev;
} CoinRodata;

extern const CoinRodata CalcEarnedCoins_rodata_803C3F50;
#define kWinBonus (rd->winBonus)
#define kPositionGP (rd->positionGP)
#define kPositionVS (rd->positionVS)
#define kTimeBonusA (rd->timeBonusA)
#define kTimeBonusB (rd->timeBonusB)
#define kPerfectBonus (rd->perfectBonus)
#define kParTime (rd->parTime)
#define kTimesFwd (rd->timesFwd)
#define kTimesRev (rd->timesRev)

#include "game/types/RaceResult.h"

#include "game/types/RankSlot.h"

#include "game/types/PlayerData.h"

extern "C" {

extern const int lbl_803C4440[13];
extern const int lbl_803C4474[10];
extern const int lbl_803C449C[10];

extern PlayerData g_playerData;
extern int g_extraCoinsToAdd;
extern int g_coinMilageBeforeRace;
extern int extraBattleBonus;
extern int battleBonus;
extern int positionBonus;
extern int winBonus;
extern int baseCoins;
extern int g_earnedCoins;
extern int g_ccClass;
extern int g_gameMode;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern unsigned char g_raceEnded;
extern float g_totalRaceTime;
extern int lbl_806D1ACC;
extern const float lbl_806DAEB0;
extern const float lbl_806DAEB4;
extern const float lbl_806DAEB8;

int GetCoinMilage(void *playerData);
RaceResult *RoundResult_GetInstance(void);
RankSlot *RankSlot_GetByIndex(int i);
int isJapanese(void);

int CoinTicket_GetAnimId(int i) {
    return lbl_803C449C[i];
}

const char *CoinTicket_GetText(int i) {
    return lbl_804EDB40[i][isJapanese()];
}

int CoinMilestone_GetChara(int i) {
    return lbl_803C4440[i];
}

int CoinMilestone_GetTicket(int i) {
    return lbl_803C4474[i];
}

int CoinMilestone_FindIndex(int mileage) {
    int i;
    for (i = 0; i < 93; i++) {
        if (mileage < g_coinMilestones[i].threshold) {
            return i;
        }
    }
    return -1;
}

CoinMilestone *CoinMilestone_Get(int i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 93) {
        return 0;
    }
    return &g_coinMilestones[i];
}

/* The milestone table (type 0..4, param = index within the type). Its
 * entries are constructed, so the compiler fills it from the unit's static
 * initializer. */
CoinMilestone g_coinMilestones[93] = {
    CoinMilestone(30, 3, 0),
    CoinMilestone(70, 0, 0),
    CoinMilestone(110, 1, 0),
    CoinMilestone(150, 3, 1),
    CoinMilestone(190, 1, 1),
    CoinMilestone(230, 1, 2),
    CoinMilestone(270, 3, 2),
    CoinMilestone(310, 0, 1),
    CoinMilestone(350, 1, 3),
    CoinMilestone(390, 3, 3),
    CoinMilestone(430, 1, 4),
    CoinMilestone(470, 1, 5),
    CoinMilestone(510, 3, 4),
    CoinMilestone(550, 0, 2),
    CoinMilestone(590, 1, 6),
    CoinMilestone(630, 3, 5),
    CoinMilestone(670, 1, 7),
    CoinMilestone(710, 1, 8),
    CoinMilestone(750, 3, 6),
    CoinMilestone(790, 0, 3),
    CoinMilestone(830, 1, 9),
    CoinMilestone(870, 3, 7),
    CoinMilestone(910, 1, 10),
    CoinMilestone(950, 1, 11),
    CoinMilestone(990, 3, 8),
    CoinMilestone(1030, 0, 4),
    CoinMilestone(1070, 1, 12),
    CoinMilestone(1110, 3, 9),
    CoinMilestone(1150, 1, 13),
    CoinMilestone(1190, 1, 14),
    CoinMilestone(1230, 3, 10),
    CoinMilestone(1270, 0, 5),
    CoinMilestone(1310, 1, 15),
    CoinMilestone(1350, 3, 11),
    CoinMilestone(1390, 1, 16),
    CoinMilestone(1430, 1, 17),
    CoinMilestone(1470, 3, 12),
    CoinMilestone(1510, 0, 6),
    CoinMilestone(1550, 1, 18),
    CoinMilestone(1590, 4, 0),
    CoinMilestone(1630, 1, 19),
    CoinMilestone(1670, 1, 20),
    CoinMilestone(1710, 4, 1),
    CoinMilestone(1750, 0, 7),
    CoinMilestone(1790, 1, 21),
    CoinMilestone(1830, 4, 2),
    CoinMilestone(1870, 1, 22),
    CoinMilestone(1910, 1, 23),
    CoinMilestone(1950, 4, 3),
    CoinMilestone(1990, 0, 8),
    CoinMilestone(2030, 1, 24),
    CoinMilestone(2070, 4, 4),
    CoinMilestone(2110, 1, 25),
    CoinMilestone(2150, 1, 26),
    CoinMilestone(2190, 4, 5),
    CoinMilestone(2230, 0, 9),
    CoinMilestone(2270, 1, 27),
    CoinMilestone(2310, 4, 6),
    CoinMilestone(2350, 1, 28),
    CoinMilestone(2390, 1, 29),
    CoinMilestone(2430, 4, 7),
    CoinMilestone(2470, 1, 30),
    CoinMilestone(2510, 1, 31),
    CoinMilestone(2550, 4, 8),
    CoinMilestone(2590, 1, 32),
    CoinMilestone(2630, 1, 33),
    CoinMilestone(2670, 4, 9),
    CoinMilestone(2710, 1, 34),
    CoinMilestone(2750, 1, 35),
    CoinMilestone(2790, 4, 10),
    CoinMilestone(2830, 1, 36),
    CoinMilestone(2870, 1, 37),
    CoinMilestone(2910, 4, 11),
    CoinMilestone(2950, 1, 38),
    CoinMilestone(2990, 1, 39),
    CoinMilestone(3030, 4, 12),
    CoinMilestone(3070, 1, 40),
    CoinMilestone(3110, 1, 41),
    CoinMilestone(3150, 1, 42),
    CoinMilestone(3190, 1, 43),
    CoinMilestone(3230, 1, 44),
    CoinMilestone(3270, 1, 45),
    CoinMilestone(3310, 1, 46),
    CoinMilestone(3350, 1, 47),
    CoinMilestone(3390, 1, 48),
    CoinMilestone(3430, 1, 49),
    CoinMilestone(3470, 1, 50),
    CoinMilestone(3510, 1, 51),
    CoinMilestone(3550, 1, 52),
    CoinMilestone(3590, 1, 53),
    CoinMilestone(3630, 1, 54),
    CoinMilestone(3670, 1, 55),
    CoinMilestone(4000, 2, 0),
};

} /* extern "C" */
