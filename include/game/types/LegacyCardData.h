#ifndef GAME_TYPES_LEGACYCARDDATA_H
#define GAME_TYPES_LEGACYCARDDATA_H

/* The record a version 0/1 card unpacks into (0x1A0 bytes): PlayerData_LoadFromCard
 * resets it with InitDefaults, LegacyCardData::Unpack fills
 * it (CardSaveData_Parser, UnpackV1) and PlayerData::FromLegacyCard converts it into
 * PlayerData. Member names follow the card field names the parser reads
 * (the tag strings in CardSaveData_Parser's pool). Course order in the
 * [6] arrays is MR, DK, WC, PC, KP, RB. */
struct AliasRow;
typedef struct LegacyCardData {
    /* 0x000 */ unsigned short name[6]; /* NAME, five units and a terminator */
    /* 0x00C */ signed char chara; /* CHARA */
    /* 0x00D */ unsigned char volume; /* VOLUME, default 2 */
    /* 0x00E */ unsigned char lastGetItem; /* LAST-GET-ITEM, default 0xFF */
    /* 0x00F */ unsigned char gpResult[6][4]; /* RESULT-GP-xx */
    /* 0x027 */ unsigned char gpRule[6][4]; /* set by the GET-ITEM-LIST rules (group 1..6, slot) */
    /* 0x03F */ unsigned char pad03F;
    /* 0x040 */ int ura; /* URA: 1, 2, 3 unlock the later cup ranks */
    /* 0x044 */ int uraReset; /* set to ura by InitDefaults */
    /* 0x048 */ unsigned short wins; /* WINS */
    /* 0x04A */ unsigned short losses; /* LOSE */
    /* 0x04C */ unsigned int recordTa[4]; /* RECORD-TA */
    /* 0x05C */ unsigned char recordStg[4]; /* RECORD-STG */
    /* 0x060 */ unsigned char recordCrs[4]; /* RECORD-CRS */
    /* 0x064 */ unsigned char recordDir[4]; /* RECORD-DIR */
    /* 0x068 */ unsigned int recordClass[4]; /* RECORD-CLASS: 2, or 0 */
    /* 0x078 */ unsigned int taRecordTa; /* TA-RECORD-TA */
    /* 0x07C */ unsigned char taRecordStg; /* TA-RECORD-STG */
    /* 0x07D */ unsigned char taRecordCrs; /* TA-RECORD-CRS */
    /* 0x07E */ unsigned char taRecordDir; /* TA-RECORD-DIR */
    /* 0x07F */ unsigned char pad07F;
    /* 0x080 */ unsigned int taRecordClass; /* TA-RECORD-CLASS */
    /* 0x084 */ unsigned char ghost[6][4]; /* GHOST-xx */
    /* 0x09C */ unsigned char winGhost[6][4]; /* WIN-GHOST-xx */
    /* 0x0B4 */ unsigned char items[60]; /* item slots owned (rule categories) */
    /* 0x0F0 */ unsigned char getItemList[100]; /* GET-ITEM-LIST */
    /* 0x154 */ unsigned int itemPack[2][3]; /* ITEMPACK-1, ITEMPACK-2 */
    /* 0x16C */ unsigned char remain; /* REMAIN, default 50 */
    /* 0x16D */ unsigned char update; /* UPDATE */
    /* 0x16E */ unsigned char missGp; /* MISS-GP */
    /* 0x16F */ unsigned char battleWin[6]; /* BATTLE-WIN-xx-TAG */
    /* 0x175 */ unsigned char battleLose[6]; /* BATTLE-LOSE-xx-TAG */
    /* 0x17B */ unsigned char title; /* TITLE */
    /* 0x17C */ unsigned char titleParam; /* TITLE-PARAM, bit 3 from TITLE-PARAM2 */
    /* 0x17D */ unsigned char camera; /* CAMERA-TAG */
    /* 0x17E */ unsigned char cardUse;
    /* 0x17F */ unsigned char unused17F; /* only cleared, by InitDefaults (also 184, 198) */
    /* 0x180 */ int language;
    /* 0x184 */ unsigned char unused184;
    /* 0x188 */ int playSundayCount; /* PLAY-SUNDAYCOUNT-TAG */
    /* 0x18C */ int playCount; /* PLAYCOUNT-TAG */
    /* 0x190 */ int playTotal; /* their sum */
    /* 0x194 */ unsigned int itemPackLast; /* ITEMPACK-LAST-TAG */
    /* 0x198 */ unsigned char unused198;
    /* 0x199 */ unsigned char pad199[7];
    int OwnedAlias(const AliasRow* row, int item);
    /* CardSaveData_Parser.cpp */
    void InitDefaults(unsigned char applyVolume);
    unsigned char OwnsAnyAlias(int wanted, unsigned char aliasMode);
    int ResolveOwnedAlias(int slot);
    int Pack(unsigned char *out);
    unsigned char Unpack(const void *raw, unsigned char publish);
    unsigned char UnpackV1(void *pack, unsigned char publish_character);
    void StoreRaceResult(int i, const unsigned int &rank, const unsigned int &wins,
                         const unsigned int &cleared, const unsigned int &visited,
                         const unsigned int &award);
    void StoreTotalResult(const unsigned int &rank, const unsigned int &wins,
                          const unsigned int &cleared, const unsigned int &visited,
                          const unsigned int &award);
} LegacyCardData;

typedef char LegacyCardData_size_check[sizeof(LegacyCardData) == 0x1A0 ? 1 : -1];

#endif /* GAME_TYPES_LEGACYCARDDATA_H */
