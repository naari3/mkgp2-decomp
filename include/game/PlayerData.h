#ifndef GAME_PLAYERDATA_H
#define GAME_PLAYERDATA_H

/* game/card2.cpp, the player record: the functions other units call and
 * the card field tables, and the PlayerData class. */

#include "game/types/BitpackEntry.h"

struct PlayerData;

extern "C" {

int GetCoinMilage(struct PlayerData *p);

/* The card record schemas: the version header and the 0x49 fields of the
 * whole record (card2.cpp packs and unpacks the card with them). */
extern BitpackEntry g_cardVersionBitFields[3];
extern BitpackEntry g_cardFieldLayout[73];

}

/* The save record a card holds (0x1DC bytes). card_unpack fills it from a
 * version 2 card; the tag names in the comments are the card fields it reads
 * (PlayerData::FromLegacyCard converts an older card, LegacyCardData.h).
 * Keep the member count at 42 or below and leave padding unnamed: a C++
 * copy of a struct with more than 42 members becomes an out-of-line
 * __as call, and named padding would be copied too. CardRW_DataRepair_Page
 * and the card-face print and backup paths copy the whole record. */
enum PlayerDataSize {
    PLAYERDATA_ITEM_COUNT = 0x79,  /* unlockFlags entries, the card's item list */
    PLAYERDATA_EXTRA_COUNT = 0x69, /* extraFlags entries (GET-ITEM-LIST) */
    PLAYERDATA_NO_LAST_ITEM = 0x7F, /* lastGetItem with no item */
    PLAYERDATA_CARD_PLAYS = 50     /* playsLeft of a newly written card */
};

/* PlayerData::cardState: the card's format version, read from the card
 * (PlayerData_ReadCardVersion). PlayerData_LoadFromCard unpacks CURRENT with
 * the bit-packed layout and the two older versions through
 * LegacyCardData::Unpack. */
/* PlayerData::cupRank: how far the player has come in a cup, counted in
 * rounds: round r (0-3) is cleared at r + 1, the reverse (URA) rounds 4-7
 * at r + 2, so the cup is CLEARED at 5 and its URA side at 10. */
enum CupRankProgress {
    CUPRANK_NONE = 0,
    CUPRANK_CLEARED = 5,
    CUPRANK_URA_CLEARED = 10
};

enum PlayerCardVersion {
    CARDVER_LEGACY_0 = 0,
    CARDVER_LEGACY_1 = 1,
    CARDVER_CURRENT = 2
};

typedef struct PlayerData PlayerData;
struct UnlockRemap;
struct PlayerData {
    /* 0x000 */ unsigned short name[6]; /* NAME, six UTF-16 units */
    /* 0x00C */ unsigned char volume; /* VOLUME, 0..4, default 2 (clSound::cardVolumeLevel maps it to a stream volume) */
    /* 0x00D */ unsigned char lastGetItem; /* LAST-GET-ITEM, an item index, PLAYERDATA_NO_LAST_ITEM for none */
    /* 0x00E */ unsigned short wins; /* WINS */
    /* 0x010 */ unsigned short losses; /* LOSE */
    /* 0x014 */ unsigned int raceTime; /* TA-RECORD-TA */
    /* 0x018 */ unsigned char cup; /* TA-RECORD-STG */
    /* 0x019 */ unsigned char longRound; /* TA-RECORD-CRS */
    /* 0x01A */ unsigned char reverse; /* TA-RECORD-DIR */
    /* 0x01C */ int ccClass; /* TA-RECORD-CLASS */
    /* 0x020 */ int character; /* TA-RECORD-CHARA */
    /* 0x024 */ int kart; /* TA-RECORD-KART */
    /* 0x028 */ unsigned char completed[2][8][4]; /* [cc - 1][cup][reverse * 2 + long]; [1] is GHOST-xx */
    /* 0x068 */ unsigned char visited[2][8][4]; /* [1] is WIN-GHOST-xx */
    /* 0x0A8 */ unsigned char unlockFlags[PLAYERDATA_ITEM_COUNT];
    /* 0x121 */ unsigned char extraFlags[PLAYERDATA_EXTRA_COUNT]; /* GET-ITEM-LIST */
    /* 0x18C */ int selected[3]; /* ITEMPACK-1 */
    /* 0x198 */ signed char playsLeft; /* REMAIN: a written card starts with 50; shown on the card check page */
    /* 0x199 */ unsigned char update; /* UPDATE: set when a save starts */
    /* 0x19A */ unsigned char missGp; /* MISS-GP */
    /* 0x19B */ unsigned char title; /* TITLE (decoded by TitleDecode) */
    /* 0x19C */ unsigned char titleParam; /* TITLE-PARAM, default 0xFF */
    /* 0x19D */ bool camera; /* CAMERA-TAG: NamCam photo on, default 1 */
    /* 0x19E */ unsigned char live; /* LIVE-TAG: voice stream on, default 1 */
    /* 0x19F */ unsigned char cardUse; /* the game runs with a card (g_cardUse, SetCardUse) */
    /* 0x1A0 */ unsigned char locTestCard; /* a location test card (the card texts say so; the test menu shows "THIS CARD IS A SPECIAL CARD"): its data is not saved and the card flows offer a renewal (slot 4). LegacyCardData::Unpack sets it for a version 0 card only with publish 1, and its one caller (card2.cpp) passes 0: in the running game a version 0 card is renewed as slot 3 with this still 0 (docs/notes/guessed_names.md) */
    /* 0x1A4 */ unsigned int country; /* COUNTRY, isEnglishVersion() at reset */
    /* 0x1A8 */ unsigned char allItems; /* set when every item is unlocked */
    /* 0x1AC */ int playCount; /* PLAYCOUNT-TAG */
    /* 0x1B0 */ unsigned char writeLocTest; /* PlayerData::Construct's locTest (the card-create pages' LOC TEST row): no plays left, no rewards; the next write saves the card as version 0, a location test card, and clears it */
    /* 0x1B1 */ unsigned char titleName; /* third TitleDecode output */
    /* 0x1B4 */ int coinMilage; /* COIN_MILAGE_TAG */
    /* 0x1B8 */ signed char lastCharacter; /* LAST_CHARA_TAG: the character last played (enum CharacterId) */
    /* 0x1B9 */ signed char lastKart; /* LAST_KART_TAG: the kart variant last played (g_kartVariant, 0..3; the card keeps bit 0) */
    /* 0x1BA */ unsigned char cupRank[3][8]; /* RESULT-GP-50/100/150-xx */
    /* 0x1D4 */ unsigned int lastClearCupClass; /* LAST-CLEAR-CUP-CLASS-TAG */
    /* 0x1D8 */ unsigned char lastClearCupUra; /* LAST-CLEAR-CUP-URA-TAG (round >= 4) */
    /* 0x1D9 */ signed char cardState; /* card format version (PlayerData_LoadFromCard: 2 = current, 0/1 = legacy) */
    /* 0x1DA */ signed char streak; /* RANKIN-TAG */
    void MarkCourseCompleted();
    void MarkCourseVisited();
    void Construct(int character, int count, int clears100, int clears150,
                   unsigned char used, unsigned char gold, unsigned char locTest,
                   int wins, int mileage, unsigned char allItems);
    void RefreshAllCupsComplete(); /* sets g_allCupsComplete[cc] for each class now complete */
    void RecordRoundClear(int cup, int round, unsigned char update);
    void SetMissGp();
    void GrantSpecialItems(unsigned char goldTarai, unsigned char goldKoura, unsigned char goldBanana, int unused);
    void IncPlayCount(); /* up to 50 */
    void SetLastCharacter(int character); /* out of range (0..12) stores 0 */
    void IncStreak(); /* up to 31 */
    int GetCupRank(int cc, int cup);
    /* 150cc: the cup's round 3 (round 7 with ura set) is cleared */
    unsigned char IsCupCleared150(int cup, int ura);
    unsigned char FromLegacyCard(struct LegacyCardData *card);
    /* A new card: no name, ranks or extras, the first 14 items unlocked,
     * volume 2, NamCam and live voice on; updateCardUse 1 also reports the
     * cleared card-use flag. */
    void Reset(unsigned char updateCardUse);
    void GrantItem(int id, unsigned char select);
    unsigned char HasExtraItem(); /* any of extraFlags[0..2] */
    int CountItems();
    int GetItemTotal(); /* how many items there are, counted as CountItems counts */
    bool HasAllItems();
    int CardRes(int i);
    unsigned char AllCupsCleared(int cc);
    int CountUnlocked();
    int CheckRemap(const UnlockRemap *r, int id);
    int Resolve(int idx);
    /* the ItemId unlock slot idx stands for (0 out of range) */
    int ResolveUnlockedIdByIndex(int idx);
    unsigned char RankReached(int cc, int cup);
    unsigned char AllCupsComplete(int cc);
    unsigned char RankReachedSigned(int cc, int cup);
    unsigned char AllCupsCompleteSigned(int cc);
    void CountPairOnce(int a, int b, int &n);
    int ExcludePairs(int n);
    /* The cup itself is cleared (CUPRANK_CLEARED, or CUPRANK_URA_CLEARED
     * with ura set), which PlayerData_RecordCupClear sets. */
    unsigned char RoundCupIsCompleted(int cc, int cup, int ura);
    /* round of the current cup and class is cleared: the round screens
     * offer the cleared rounds and the first one after them. */
    unsigned char IsRoundCleared(int round);
    /* round of cup in class cc is cleared */
    unsigned char HasClearedRound(int cc, int cup, int round);
    unsigned char HasItem(int id, unsigned char aliases = 0);
    void SetLastKart(int kart);      /* lastKart, 0 outside 0..3 */
    void AddCoinMilage(int coins);   /* capped at 99999 */
};

typedef char PlayerData_size_check[sizeof(PlayerData) == 0x1DC ? 1 : -1];

/* The record of the card in play (clGame.cpp). */
extern "C" {
extern PlayerData g_playerData;
extern PlayerData g_playerDataBackup; /* a saved copy of g_playerData */
}

#endif /* GAME_PLAYERDATA_H */
