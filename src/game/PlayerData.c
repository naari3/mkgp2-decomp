#include "game/types/text_word.h"
/* ---- PlayerData_SetMissGp.c ---- */
void PlayerData_SetMissGp(char *self) {
    if (*(unsigned char *)(self + 0x19A) == 0) {
        *(unsigned char *)(self + 0x19A) = 1;
    }
}

/* ---- PlayerData_RecordRoundClear.c ---- */
#pragma push
#pragma use_lmw_stmw on
#include "game/PlayerDataProgressPrivate.h"
extern int g_pendingEnding;
extern PlayerData g_playerData;
extern unsigned char g_allCupsComplete[3];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern void PlayStats_IncAllCupsCleared3rdMilestone(void);
extern void PlayStats_IncAllCupsClearedFinalMilestone(void);

static inline int CompletionStage(void) {
    int stage = 0;
    int count = 0;
    int i;
    for (i = 0; i < 8; i++) {
        int rank = g_playerData.cupRank[g_ccClass][i];
        if (rank >= 4) count++;
    }
    if (count == 8) stage = 1;
    count = 0;
    for (i = 0; i < 8; i++) {
        int rank = g_playerData.cupRank[g_ccClass][i];
        if (rank >= 9) count++;
    }
    if (count == 8) stage = 2;
    return stage;
}
static inline unsigned char RankReached(PlayerData *p, int cc, int cup) {
    int rank;
    if (cc < 0 || cc > 2) return 0;
    if (cup < 1 || cup >= 17) return 0;
    if (cup >= 9) cup -= 9; else cup -= 1;
    rank = p->cupRank[(unsigned int)cc][cup];
    if (rank >= 4) return 1;
    return 0;
}
static inline unsigned char AllCupsComplete(PlayerData *self, int cc) {
    unsigned char all = 1;
    int cup;
    for (cup = 1; cup <= 8; cup++) {
        if (cup != 6 && RankReached(self, cc, cup) == 0) { all = 0; break; }
    }
    return all;
}
void PlayerData_RecordRoundClear(PlayerData *self, int cup, int round, unsigned char update) {
    g_pendingEnding = -1;
    if (update) {
        PlayerData old = *self;
        int award = -1;
        int cc = g_ccClass;
        if (round <= 3) {
            if (self->cupRank[cc][cup] < round + 1) self->cupRank[cc][cup] = round + 1;
        } else {
            if (self->cupRank[cc][cup] < round + 2) self->cupRank[cc][cup] = round + 2;
        }
        if (old.cupRank[cc][cup] != self->cupRank[cc][cup]) {
            RoundResult *status = RoundResult_GetInstance();
            status->rankImproved = 1;
            if (cc == 1) award = 2;
            else if (cc == 2) award = 4;
            else award = 0;
            if ((signed char)g_backupData.region == 2 ||
                ((signed char)g_backupData.region == 1 && g_backupData.cardRw == 0)) {
                if (round == 3) {
                    if (CompletionStage() == 1) PlayStats_IncAllCupsCleared3rdMilestone();
                } else if (round == 7) {
                    award++;
                    if (CompletionStage() == 2) PlayStats_IncAllCupsClearedFinalMilestone();
                } else award = -1;
            } else if (cup + 1 == 6) {
                if (round == 3) PlayStats_IncAllCupsCleared3rdMilestone();
                else if (round == 7) {
                    PlayStats_IncAllCupsClearedFinalMilestone();
                    award++;
                } else award = -1;
            } else award = -1;
        }
        if (award >= 0) {
            g_pendingEnding = award;
            RoundResult_GetInstance()->ending = award;
        }
        if (AllCupsComplete(self, cc) == 1) g_allCupsComplete[cc] = 1;
        self->lastClearCupClass = cc;
        self->lastClearCupUra = round >= 4;
    }
}
#pragma pop

/* ---- PlayerData_RefreshAllCupsComplete.c ---- */
#include "game/PlayerDataProgressPrivate.h"
extern unsigned char g_allCupsComplete[3];
/* Same test as RankReached above without the unsigned index of the class
 * row; the two readers were compiled from different spellings. */
static inline unsigned char RankReachedSigned(PlayerData *p, int cc, int cup) {
    if (cc < 0 || cc > 2) return 0;
    if (cup < 1 || cup >= 17) return 0;
    if (cup >= 9) cup -= 9; else cup -= 1;
    { int rank = p->cupRank[cc][cup];
    if (rank >= 4) return 1; }
    return 0;
}
static inline unsigned char AllCupsCompleteSigned(PlayerData *self, int cc) {
    unsigned char all = 1;
    int cup;
    for (cup = 1; cup <= 8; cup++) {
        if (cup != 6 && RankReachedSigned(self, cc, cup) == 0) { all = 0; break; }
    }
    return all;
}
void PlayerData_RefreshAllCupsComplete(PlayerData *self) {
    int cc;
    for (cc = 0; cc < 3; cc++) {
        if (AllCupsCompleteSigned(self, cc) == 1) g_allCupsComplete[cc] = 1;
    }
}

/* ---- PlayerData_HasItem.c ---- */
#pragma push
#pragma use_lmw_stmw on
#include "game/types/UnlockRemap.h"
extern int kItemBaseIdTable[];
extern UnlockRemap kItemUnlockRemap[3];

static inline int CheckRemap(unsigned char *self, UnlockRemap *r, int id) {
    if (r->baseId == id && self[r->flagIdx + 0x121] == 1) {
        return r->resultId;
    }
    return -1;
}

static inline int Resolve(unsigned char *self, int idx) {
    int id;
    int i;
    int r;
    UnlockRemap *remap;

    if (idx < 0 || (unsigned int)idx >= 0x79) {
        return 0;
    }
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = CheckRemap(self, remap, id);
        if (r >= 0) {
            id = r;
            break;
        }
    }
    return id;
}

extern int ItemAlias_DestToSource(int, signed char *);
unsigned char PlayerData_HasItem(unsigned char *self, int id, unsigned char aliases) {
    signed char idAlias = 0;
    int source = ItemAlias_DestToSource((unsigned char)id, &idAlias);
    int i;
    for (i = 0; i < 0x79; i++) {
        if (self[i + 0xA8] == 1) {
            int item = Resolve(self, i);
            unsigned char found = 0;
            if (aliases == 0) {
                if (id == item) found = 1;
            } else {
                signed char itemAlias = 0;
                int itemSource = ItemAlias_DestToSource((unsigned char)item, &itemAlias);
                if (itemSource == source) {
                    if (itemAlias == 1 && idAlias == 0) found = 1;
                    else if (itemAlias == 0 && idAlias == 0) found = 1;
                    else if (itemAlias == 1 && idAlias == 1) found = 1;
                }
                if (id == 0x3F && itemSource == 0x3D) found = 1;
                if (id == 0x3A && itemSource == 0x39) found = 1;
                if (id == 0x33 && itemSource == 0x32) found = 1;
            }
            if (found == 1) return 1;
        }
    }
    return 0;
}
#pragma pop

/* ---- PlayerData_Construct.c ---- */
#pragma push
#pragma use_lmw_stmw on
#include "game/PlayerDataConstructPrivate.h"
#include "game/CoinMilestone.h"
/* --- owned .rodata 0x8039D8C0..0x8039D9A4 (tools/own_data.py) --- */
const char data_8049B530_rodata_8039D8C0[12] = "ｍａｒｉｏ";
const char data_8049B530_rodata_8039D8CC[12] = "ｌｕｉｇｉ";
const char data_8049B530_rodata_8039D8D8[12] = "ｗａｒｉｏ";
const char data_8049B530_rodata_8039D8E4[12] = "ｐｅａｃｈ";
const char data_8049B530_rodata_8039D8F0[12] = "ｋｉｎｇ";
const char data_8049B530_rodata_8039D8FC[12] = "きのぴお";
const char data_8049B530_rodata_8039D908[12] = "ｔｏａｄ";
const char data_8049B530_rodata_8039D914[12] = "どんきー";
const char data_8049B530_rodata_8039D920[12] = "よっしー";
const char data_8049B530_rodata_8039D92C[12] = "ｙｏｓｈｉ";
const char data_8049B530_rodata_8039D938[12] = "ぱっくまん";
const char data_8049B530_rodata_8039D944[12] = "みずまっく";
const char data_8049B530_rodata_8039D950[12] = "Ｍｓ．ｐ";
const char data_8049B530_rodata_8039D95C[12] = "あかべい";
const char data_8049B530_rodata_8039D968[12] = "わるいーじ";
const char data_8049B530_rodata_8039D974[12] = "ｗａｌｕ";
const char data_8049B530_rodata_8039D980[12] = "まめっち";
const char data_8049B530_rodata_8039D98C[24] = "ｍａｍｅ";
/* The card field tags and the result tags of the card layout, the rest of
 * the unit's .rodata (from autodata/rodata_8039D9A4.c). Several are read by
 * nothing; force_active keeps them, as the original link did. */
#pragma force_active on
const char lbl_8039D9A4[] = "APP-CODE";
const char lbl_8039D9B0[] = "CHECKSUM";
const char lbl_8039D9BC[] = "CAMERA-TAG";
const char lbl_8039D9C8[] = "LAST_CHARA_TAG";
const char lbl_8039D9D8[] = "LAST_KART_TAG";
const char lbl_8039D9E8[] = "TITLE-PARAM";
const char lbl_8039D9F4[] = "GET-ITEM-LIST";
const char lbl_8039DA04[] = "LAST-GET-ITEM";
const char lbl_8039DA14[] = "COIN_MILAGE_TAG";
const char lbl_8039DA24[] = "ITEMPACK-1";
const char lbl_8039DA30[] = "RESULT-GP-50-MR";
const char lbl_8039DA40[] = "RESULT-GP-50-DK";
const char lbl_8039DA50[] = "RESULT-GP-50-WC";
const char lbl_8039DA60[] = "RESULT-GP-50-PC";
const char lbl_8039DA70[] = "RESULT-GP-50-KP";
const char lbl_8039DA80[] = "RESULT-GP-50-RB";
const char lbl_8039DA90[] = "RESULT-GP-50-YI";
const char lbl_8039DAA0[] = "RESULT-GP-50-DN";
const char lbl_8039DAB0[] = "RESULT-GP-100-MR";
const char lbl_8039DAC4[] = "RESULT-GP-100-DK";
const char lbl_8039DAD8[] = "RESULT-GP-100-WC";
const char lbl_8039DAEC[] = "RESULT-GP-100-PC";
const char lbl_8039DB00[] = "RESULT-GP-100-KP";
const char lbl_8039DB14[] = "RESULT-GP-100-RB";
const char lbl_8039DB28[] = "RESULT-GP-100-YI";
const char lbl_8039DB3C[] = "RESULT-GP-100-DN";
const char lbl_8039DB50[] = "RESULT-GP-150-MR";
const char lbl_8039DB64[] = "RESULT-GP-150-DK";
const char lbl_8039DB78[] = "RESULT-GP-150-WC";
const char lbl_8039DB8C[] = "RESULT-GP-150-PC";
const char lbl_8039DBA0[] = "RESULT-GP-150-KP";
const char lbl_8039DBB4[] = "RESULT-GP-150-RB";
const char lbl_8039DBC8[] = "RESULT-GP-150-YI";
const char lbl_8039DBDC[] = "RESULT-GP-150-DN";
const char lbl_8039DBF0[] = "GHOST-MR";
const char lbl_8039DBFC[] = "GHOST-DK";
const char lbl_8039DC08[] = "GHOST-WC";
const char lbl_8039DC14[] = "GHOST-PC";
const char lbl_8039DC20[] = "GHOST-KP";
const char lbl_8039DC2C[] = "GHOST-RB";
const char lbl_8039DC38[] = "GHOST-YI";
const char lbl_8039DC44[] = "GHOST-DN";
const char lbl_8039DC50[] = "WIN-GHOST-MR";
const char lbl_8039DC60[] = "WIN-GHOST-DK";
const char lbl_8039DC70[] = "WIN-GHOST-WC";
const char lbl_8039DC80[] = "WIN-GHOST-PC";
const char lbl_8039DC90[] = "WIN-GHOST-KP";
const char lbl_8039DCA0[] = "WIN-GHOST-RB";
const char lbl_8039DCB0[] = "WIN-GHOST-YI";
const char lbl_8039DCC0[] = "WIN-GHOST-DN";
const char lbl_8039DCD0[] = "PLAYCOUNT-TAG";
const char lbl_8039DCE0[] = "TA-RECORD-TA";
const char lbl_8039DCF0[] = "TA-RECORD-STG";
const char lbl_8039DD00[] = "TA-RECORD-CRS";
const char lbl_8039DD10[] = "TA-RECORD-DIR";
const char lbl_8039DD20[] = "TITLE-PARAM2";
const char lbl_8039DD30[] = "TA-RECORD-CLASS";
const char lbl_8039DD40[] = "TA-RECORD-CHARA";
const char lbl_8039DD50[] = "TA-RECORD-KART";
const char lbl_8039DD60[] = "LAST-CLEAR-CUP-CLASS-TAG";
const char lbl_8039DD7C[] = "LAST-CLEAR-CUP-URA-TAG";
const char lbl_8039DD94[] = "LIVE-TAG";
const char lbl_8039DDA0[] = "RANKIN-TAG";
const char lbl_8039DDAC[] = "RESULT-GP-MR";
const char lbl_8039DDBC[] = "RESULT-GP-DK";
const char lbl_8039DDCC[] = "RESULT-GP-WC";
const char lbl_8039DDDC[] = "RESULT-GP-PC";
const char lbl_8039DDEC[] = "RESULT-GP-KP";
const char lbl_8039DDFC[] = "RESULT-GP-RB";
void *const lbl_8039DE0C[22] = {
    (void *)&lbl_8039DDAC,
    (void *)&lbl_8039DDBC,
    (void *)&lbl_8039DDCC,
    (void *)&lbl_8039DDDC,
    (void *)&lbl_8039DDEC,
    (void *)&lbl_8039DDFC,
    (void *)&lbl_8039DBF0,
    (void *)&lbl_8039DBFC,
    (void *)&lbl_8039DC08,
    (void *)&lbl_8039DC14,
    (void *)&lbl_8039DC20,
    (void *)&lbl_8039DC2C,
    (void *)&lbl_8039DC38,
    (void *)&lbl_8039DC44,
    (void *)&lbl_8039DC50,
    (void *)&lbl_8039DC60,
    (void *)&lbl_8039DC70,
    (void *)&lbl_8039DC80,
    (void *)&lbl_8039DC90,
    (void *)&lbl_8039DCA0,
    (void *)&lbl_8039DCB0,
    (void *)&lbl_8039DCC0
};
const char lbl_8039DE64[] = "ITEMPACK-2";
const char lbl_8039DE70[] = "RESULT-CG-MR";
const char lbl_8039DE80[] = "RESULT-CG-DK";
const char lbl_8039DE90[] = "RESULT-CG-WC";
const char lbl_8039DEA0[] = "RESULT-CG-PC";
const char lbl_8039DEB0[] = "RESULT-CG-KP";
const char lbl_8039DEC0[] = "RESULT-CG-RB";
void *const lbl_8039DED0[6] = {
    (void *)&lbl_8039DE70,
    (void *)&lbl_8039DE80,
    (void *)&lbl_8039DE90,
    (void *)&lbl_8039DEA0,
    (void *)&lbl_8039DEB0,
    (void *)&lbl_8039DEC0
};
const char lbl_8039DEE8[] = "BATTLE-WIN-MR-TAG";
const char lbl_8039DEFC[] = "BATTLE-LOSE-MR-TAG";
const char lbl_8039DF10[] = "BATTLE-WIN-DK-TAG";
const char lbl_8039DF24[] = "BATTLE-LOSE-DK-TAG";
const char lbl_8039DF38[] = "BATTLE-WIN-WC-TAG";
const char lbl_8039DF4C[] = "BATTLE-LOSE-WC-TAG";
const char lbl_8039DF60[] = "BATTLE-WIN-PC-TAG";
const char lbl_8039DF74[] = "BATTLE-LOSE-PC-TAG";
const char lbl_8039DF88[] = "BATTLE-WIN-KP-TAG";
const char lbl_8039DF9C[] = "BATTLE-LOSE-KP-TAG";
const char lbl_8039DFB0[] = "BATTLE-WIN-RB-TAG";
const char lbl_8039DFC4[] = "BATTLE-LOSE-RB-TAG";
void *const lbl_8039DFD8[36] = {
    (void *)&lbl_8039DEE8,
    (void *)&lbl_8039DEFC,
    (void *)&lbl_8039DF10,
    (void *)&lbl_8039DF24,
    (void *)&lbl_8039DF38,
    (void *)&lbl_8039DF4C,
    (void *)&lbl_8039DF60,
    (void *)&lbl_8039DF74,
    (void *)&lbl_8039DF88,
    (void *)&lbl_8039DF9C,
    (void *)&lbl_8039DFB0,
    (void *)&lbl_8039DFC4,
    (void *)&lbl_8039DA30,
    (void *)&lbl_8039DA40,
    (void *)&lbl_8039DA50,
    (void *)&lbl_8039DA60,
    (void *)&lbl_8039DA70,
    (void *)&lbl_8039DA80,
    (void *)&lbl_8039DA90,
    (void *)&lbl_8039DAA0,
    (void *)&lbl_8039DAB0,
    (void *)&lbl_8039DAC4,
    (void *)&lbl_8039DAD8,
    (void *)&lbl_8039DAEC,
    (void *)&lbl_8039DB00,
    (void *)&lbl_8039DB14,
    (void *)&lbl_8039DB28,
    (void *)&lbl_8039DB3C,
    (void *)&lbl_8039DB50,
    (void *)&lbl_8039DB64,
    (void *)&lbl_8039DB78,
    (void *)&lbl_8039DB8C,
    (void *)&lbl_8039DBA0,
    (void *)&lbl_8039DBB4,
    (void *)&lbl_8039DBC8,
    (void *)&lbl_8039DBDC
};
const char lbl_8039E068[] = "bad name string\n";
const char lbl_8039E07C[] = "checksum calc %d backup %d\n";
const char lbl_8039E098[] = "check sum error\n";
const char lbl_8039E0AC[] = "app code ";
const char lbl_8039E0B8[] = "version %d\n";
const char lbl_8039E0C4[] = "******** card unpack **********\n";
const char lbl_8039E0E8[] = "memory null\n";
const char lbl_8039E0F8[] = "_gamecard.unpack is failed\n";
const char lbl_8039E114[] = "convertR2 is failed\n";
const char lbl_8039E12C[] = "convert!!\n";
const char lbl_8039E138[] = "no card data\n";
const char lbl_8039E148[] = "card memory %d(byte) %d(bit) remain %d(bit)\n";
const char lbl_8039E178[] = "******** card pack **********\n";
const char lbl_8039E198[] = "card memory %d(byte) %d(bit)\n";
const char lbl_8039E1B8[] = "over card memory %d\n";
const char lbl_8039E1D0[] = "name           : ";
const char lbl_8039E1E4[] = "volume         : %d\n";
const char lbl_8039E1FC[] = "wins           : %d\n";
const char lbl_8039E214[] = "lose           : %d\n";
const char lbl_8039E22C[] = "ta_record      : %d\n";
const char lbl_8039E244[] = "ta_recStg      : %d\n";
const char lbl_8039E25C[] = "ta_recCrs      : %d\n";
const char lbl_8039E274[] = "ta_recDir      : %d\n";
const char lbl_8039E28C[] = "ta_recClass    : %d\n";
const char lbl_8039E2A4[] = "ta_recChara    : %d\n";
const char lbl_8039E2BC[] = "ta_recKart     : %d\n";
const char lbl_8039E2D4[] = "play_count     : %d\n";
const char lbl_8039E2EC[] = "used           : %d\n";
const char lbl_8039E304[] = "update         : %d\n";
const char lbl_8039E31C[] = "miss_gp        : %d\n";
const char lbl_8039E334[] = "title_id       : %d\n";
const char lbl_8039E34C[] = "title_param    : %d\n";
const char lbl_8039E364[] = "title_name     : %d\n";
const char lbl_8039E37C[] = "chara          : %d\n";
const char lbl_8039E394[] = "kart           : %d\n";
const char lbl_8039E3AC[] = "camera_use     : %d\n";
const char lbl_8039E3C4[] = "in_flag        : %d\n";
const char lbl_8039E3DC[] = "location       : %d\n";
const char lbl_8039E3F4[] = "coin_milage    : %d\n";
const char lbl_8039E40C[] = "last_get_item  : %d\n";
const char lbl_8039E424[] = "itempack       : %d, %d, %d\n";
const char lbl_8039E444[] = "所持アイテム数 : %d\n";
const char lbl_8039E45C[] = "保存アイテム数 : %d\n";
const char lbl_8039E474[] = "results(stage%02d) : %d, %d, %d\n";
const char lbl_8039E498[] = "ghost[%d][%02d] - win : %d - %d\n";
const char lbl_8039E4BC[] = "MilageMax!! - game/card2.cpp %d\n";
const char lbl_8039E4E0[] = "GetMilageItem: %d - game/card2.cpp %d\n";

/* .data 0x8049B608..0x8049BB30: the default player names and the card field
 * layout PlayerDataCard.cpp reads. The tags of 8 bytes or less live in .sdata2
 * just before PlayerDataCard's pool (autodata/sdata2_806DA080.c); the tables
 * may belong to one unit with PlayerDataCard.cpp, but PlayerData_AllCupsCleared3rd
 * between them is built with another compiler. */
extern char clFlowBtPlease_data_806CFE88[];
extern char __RTTI__Q214nsFlowBtPlease13clPlayerPlate[];
extern char clJobRunner_RTTI_806CFE98[];
extern char __RTTI__13clFlashViewer[];
extern char clJobRunner_RTTI_806CFEAC[];
extern char __RTTI__14clSpriteViewer[];
extern char data_8049B530_data_806CFEC0[];
extern char __RTTI__10clFlowKart[];
extern char clFlowProcess_RTTI_806CFED8[];
extern char __RTTI__12clFlowFigure[];
extern char __RTTI__12clAdjustment[];
extern char lbl_806DA080[];
extern char lbl_806DA088[];
extern char lbl_806DA090[];
extern char lbl_806DA098[];
extern char lbl_806DA0A0[];
extern char lbl_806DA0A8[];
extern char lbl_806DA0B0[];
extern char lbl_806DA0B8[];
extern char lbl_806DA0C0[];
extern char lbl_806DA0C8[];
extern char lbl_806DA0D0[];
extern char lbl_806DA0D8[];
extern char lbl_806DA0E0[];
extern char lbl_806DA0E8[];
extern char lbl_806DA0F0[];
extern char lbl_806DA0F8[];
extern char lbl_806DA100[];
extern char lbl_806DA108[];
const char *g_defaultPlayerNames[13][2] = {
    (char *)&lbl_806DA080,
    (char *)&data_8049B530_rodata_8039D8C0,
    (char *)&lbl_806DA088,
    (char *)&data_8049B530_rodata_8039D8CC,
    (char *)&lbl_806DA090,
    (char *)&data_8049B530_rodata_8039D8D8,
    (char *)&lbl_806DA098,
    (char *)&data_8049B530_rodata_8039D8E4,
    (char *)&lbl_806DA0A0,
    (char *)&data_8049B530_rodata_8039D8F0,
    (char *)&data_8049B530_rodata_8039D8FC,
    (char *)&data_8049B530_rodata_8039D908,
    (char *)&data_8049B530_rodata_8039D914,
    (char *)&lbl_806DA0A8,
    (char *)&data_8049B530_rodata_8039D920,
    (char *)&data_8049B530_rodata_8039D92C,
    (char *)&data_8049B530_rodata_8039D938,
    (char *)&lbl_806DA0B0,
    (char *)&data_8049B530_rodata_8039D944,
    (char *)&data_8049B530_rodata_8039D950,
    (char *)&data_8049B530_rodata_8039D95C,
    (char *)&lbl_806DA0B8,
    (char *)&data_8049B530_rodata_8039D968,
    (char *)&data_8049B530_rodata_8039D974,
    (char *)&data_8049B530_rodata_8039D980,
    (char *)&data_8049B530_rodata_8039D98C
};
void *g_cardVersionBitFields[12] = {
    (void *)&lbl_8039D9A4,
    (void *)0x8,
    (void *)0x3,
    0,
    (void *)&lbl_8039D9B0,
    (void *)0x8,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0C0,
    (void *)0x3,
    (void *)0x1,
    0
};
void *g_cardFieldLayout[292] = {
    (void *)&lbl_8039D9A4,
    (void *)0x8,
    (void *)0x3,
    0,
    (void *)&lbl_8039D9B0,
    (void *)0x8,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0C0,
    (void *)0x3,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0C8,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_8039D9BC,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0D0,
    (void *)0x6,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0D8,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0E0,
    (void *)0x8,
    (void *)0x5,
    0,
    (void *)&lbl_8039D9C8,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039D9D8,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0E8,
    (void *)0xA,
    (void *)0x1,
    0,
    (void *)&lbl_8039D9E8,
    (void *)0x3,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0F0,
    (void *)0x3,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0F8,
    (void *)0xA,
    (void *)0x1,
    0,
    (void *)&lbl_806DA100,
    (void *)0xA,
    (void *)0x1,
    0,
    (void *)&lbl_8039D9F4,
    (void *)0x1,
    (void *)0x69,
    0,
    (void *)&lbl_8039DA04,
    (void *)0x7,
    (void *)0x1,
    0,
    (void *)&lbl_8039DA14,
    (void *)0x11,
    (void *)0x1,
    0,
    (void *)&lbl_8039DA24,
    (void *)0x7,
    (void *)0x3,
    0,
    (void *)&lbl_8039DA30,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DA40,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DA50,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DA60,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DA70,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DA80,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DA90,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DAA0,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DAB0,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DAC4,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DAD8,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DAEC,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DB00,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DB14,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DB28,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DB3C,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DB50,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DB64,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DB78,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DB8C,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DBA0,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DBB4,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DBC8,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DBDC,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DBF0,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DBFC,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC08,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC14,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC20,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC2C,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC38,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC44,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC50,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC60,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC70,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC80,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DC90,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DCA0,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DCB0,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_8039DCC0,
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_806DA108,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_8039DCD0,
    (void *)0x6,
    (void *)0x1,
    0,
    (void *)&lbl_8039DCE0,
    (void *)0x13,
    (void *)0x1,
    0,
    (void *)&lbl_8039DCF0,
    (void *)0x3,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD00,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD10,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD20,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD30,
    (void *)0x2,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD40,
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD50,
    (void *)0x2,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD60,
    (void *)0x2,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD7C,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_8039DD94,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_8039DDA0,
    (void *)0x1,
    (void *)0x5,
    0
};
#pragma force_active reset
extern int isJapanese(void);
extern char *strcpy(char *, const char *);
extern int rand(void);
extern const char *g_defaultPlayerNames[][2];
extern PlayerData g_playerData;
extern int g_roundIndex;
extern void CardReward_RollRandomItem(void);
extern void CardReward_Pick(int, int);
extern int CardReward_GetItem(void);
extern void PlayerData_GrantItem(void *, int, unsigned char);
extern int CoinMilestone_FindIndex(int);
extern CoinMilestone *CoinMilestone_Get(int);
extern int CardReward_PickForCategory(int);
extern int CardReward_GetPicked(void);
extern void DebugPrintf(const char *, ...);
extern const ConstructPool PlayerData_GrantItem_rodata_8039C718;

static inline int RollRareItem(void) {
    return rand() % 20 == 0;
}

static inline void GrantMilageItem(int character, const ConstructPool *pool) {
    int item;
    CardReward_PickForCategory(character);
    item = CardReward_GetPicked();
    PlayerData_GrantItem(&g_playerData, item, 1);
    DebugPrintf(pool->grantMessage, item, 0x22B);
}

void PlayerData_Construct(PlayerData *self, int character, int count, int b, int c,
    unsigned char freePlay, unsigned char allRare, unsigned char special,
    int value, int coins, unsigned char allItems) {
    const ConstructPool *pool = &PlayerData_GrantItem_rodata_8039C718;
    strcpy((char *)self->name, g_defaultPlayerNames[character][isJapanese()]);
    self->wins = value;
    self->coinMilage = coins;
    self->special = special;
    if (freePlay == 1) self->playsLeft = 0;
    if (special == 1) self->playsLeft = 0;
    if (self->special != 1) {
        ThreeModes modes = pool->defaults;
        int cc;
        int mode;
        int cup;
        int round;
        int i;
        modes.modes[0] = count;
        modes.modes[1] = b;
        modes.modes[2] = c;
        for (cc = 0; cc < 3; cc++) {
            count = modes.modes[cc];
            if (count > 0) {
                g_ccClass = cc;
                for (mode = 0; mode < count; mode++) {
                    for (cup = 1; cup < 9; cup++) {
                        g_cupId = cup;
                        for (round = 0; round < 4; round++) {
                            int r = round;
                            if (mode == 1) r = round + 4;
                            g_roundIndex = r;
                            CardReward_RollRandomItem();
                            CardReward_Pick(cup, round);
                            PlayerData_GrantItem(self, CardReward_GetItem(), 1);
                        }
                        self->cupRank[cc][cup - 1] = mode == 0 ? 5 : 10;
                    }
                }
            }
        }
        if (allItems == 1) {
            for (i = 14; i <= 59; i++) self->unlockFlags[i] = 1;
            for (i = 3; i <= 48; i++) self->extraFlags[i] = 1;
        }
        if (allRare == 1) {
            self->extraFlags[0] = 1;
            self->extraFlags[1] = 1;
            self->extraFlags[2] = 1;
        } else {
            self->extraFlags[0] = RollRareItem() != 0;
            self->extraFlags[1] = RollRareItem() != 0;
            self->extraFlags[2] = RollRareItem() != 0;
        }
        {
            int maximum;
            int mileage;
            maximum = -1;
            for (mileage = 0; mileage < coins; mileage++) {
                int index = CoinMilestone_FindIndex(mileage);
                if (index < 0) {
                    DebugPrintf(pool->mileageError, 0x219);
                    return;
                }
                if (maximum < index) {
                    CoinMilestone *entry;
                    maximum = index;
                    entry = CoinMilestone_Get(index);
                    if (entry != 0 && entry->type == 1) {
                        GrantMilageItem(character, pool);
                    }
                }
            }
        }
    }
}
#pragma pop

/* ---- PlayerData_Reset.c ---- */
#pragma push
#include "game/types/PlayerData.h"
extern int isJapanese(void);
extern void *memset(void *, int, unsigned long);
extern void SetCardVolumeFlagByte(unsigned char);
extern unsigned char g_allCupsComplete[3];

/* fakematch (trace, post-RA scheduler): natural code is a void function with three
 * direct g_allCupsComplete[n] = 0 stores. Returning the loop's base pointer adds a
 * `mr r3, base` to the last block; register allocation coalesces and deletes it,
 * which makes MWCC schedule that block again after allocation and gives the
 * target's epilogue order (lwz r31 / lwz r0 / lwz r30). regalloc_patterns 96. */
unsigned char *PlayerData_Reset(PlayerData *self, unsigned char updateVolume) {
    int i;
    unsigned char *p;
    int j;
    for (i = 0; i < 6; i++) self->name[i] = 0;
    for (i = 0; i < 0x79; i++) self->unlockFlags[i] = 0;
    for (j = 0; j < 0x69; j++) self->extraFlags[j] = 0;
    self->selected[0] = -1;
    self->selected[1] = -1;
    self->selected[2] = -1;
    self->country = isJapanese();
    self->playsLeft = 50;
    self->update = 0;
    self->volume = 2;
    memset(self, 0, 12);
    self->camera = 1;
    self->live = 1;
    self->variant = 0;
    self->kartVariant = 0;
    self->coinMilage = 0;
    self->lastClearCupClass = 0;
    self->lastClearCupUra = 0;
    self->cardState = 2;
    self->streak = 0;
    self->unlockFlags[0] = 1;
    self->unlockFlags[1] = 1;
    self->unlockFlags[2] = 1;
    self->unlockFlags[3] = 1;
    self->unlockFlags[4] = 1;
    self->unlockFlags[5] = 1;
    self->unlockFlags[6] = 1;
    self->unlockFlags[7] = 1;
    self->unlockFlags[8] = 1;
    self->unlockFlags[9] = 1;
    self->unlockFlags[10] = 1;
    self->unlockFlags[11] = 1;
    self->unlockFlags[12] = 1;
    self->unlockFlags[13] = 1;
    self->lastGetItem = 127;
    self->title = 0;
    self->titleParam = 255;
    self->titleName = 0;
    self->volumeFlag = 0;
    if (updateVolume == 1) SetCardVolumeFlagByte(self->volumeFlag);
    self->cupRank[0][0] = 0;
    self->cupRank[0][1] = 0;
    self->cupRank[0][2] = 0;
    self->cupRank[0][3] = 0;
    self->cupRank[0][4] = 0;
    self->cupRank[0][5] = 0;
    self->cupRank[0][6] = 0;
    self->cupRank[0][7] = 0;
    self->cupRank[1][0] = 0;
    self->cupRank[1][1] = 0;
    self->cupRank[1][2] = 0;
    self->cupRank[1][3] = 0;
    self->cupRank[1][4] = 0;
    self->cupRank[1][5] = 0;
    self->cupRank[1][6] = 0;
    self->cupRank[1][7] = 0;
    self->cupRank[2][0] = 0;
    self->cupRank[2][1] = 0;
    self->cupRank[2][2] = 0;
    self->cupRank[2][3] = 0;
    self->cupRank[2][4] = 0;
    self->cupRank[2][5] = 0;
    self->cupRank[2][6] = 0;
    self->cupRank[2][7] = 0;
    for (p = g_allCupsComplete, i = 0; i < 3; i++) p[i] = 0;
    self->playCount = 0;
    self->allItems = 0;
    self->special = 0;
    self->legacyCard = 0;
    return p;
}
#pragma pop
