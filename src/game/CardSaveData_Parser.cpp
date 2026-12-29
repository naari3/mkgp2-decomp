/* CardSaveData_Parser.cpp: the legacy card records. The parameter tables
 * (.rodata 0x80315378..), the record schemas and their field names, the two
 * decoders (v0 records through UnpackV1, v1 through CardSaveData_Parser),
 * the checksum check, the dispatcher, the item aliases and the defaults of a
 * fresh card. The decoders and the checksum keep C linkage. */
#include "game/GameIds.h"
#include "game/CardTrack.h"
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
#include "game/types/Bitpack.h"
#include "game/types/operator_new.h"
#include "game/CardSaveData_Parser.h"
#include "libc/string.h"
#include "game/types/BitpackEntry.h"
#include "game/BootDispatcher.h"
#include "game/TextRenderer_Draw.h"
#include "game/clGame.h"
#include "game/ItemAlias.h"
extern "C" {
#include "game/CardSaveParserPrivate.h"
#include "game/CardChecksumPoolPrivate.h"
#include "util/bitpack.h"

/* .data: the item list of each item variant (ResolveOwnedAlias reads them), and
 * the header schema of the packed card record. */
const int *g_variantItemTables[6] = {
    kVariantItems0, kVariantItems1,
    kVariantItems2, kVariantItems3,
    kVariantItems4, kVariantItems5,
};
struct BitpackEntry g_cardHeaderFields[3] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { "VERSION", 3, 1, 0 },
};

/* The v0 and v1 record schemas. */
BitpackEntry g_cardFieldsV0[55] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { "VERSION", 3, 1, 0 },
    { "LOCATION-TEST", 1, 1, 0 },
    { "COUNTRY", 1, 1, 0 },
    { "REMAIN", 6, 1, 0 },
    { "UPDATE", 1, 1, 0 },
    { "NAME", 8, 5, 0 },
    { "CHARA", 4, 1, 0 },
    { "TITLE", 8, 1, 0 },
    { "TITLE-PARAM", 3, 1, 0 },
    { "VOLUME", 3, 1, 0 },
    { "URA", 1, 1, 0 },
    { "WINS", 10, 1, 0 },
    { "LOSE", 10, 1, 0 },
    { "GET-ITEM-LIST", 1, 88, 0 },
    { "LAST-GET-ITEM", 8, 1, 0 },
    { "ITEMPACK-1", 7, 3, 0 },
    { "ITEMPACK-2", 7, 3, 0 },
    { "ITEMPACK-3", 7, 3, 0 },
    { "RESULT-GP-MR", 1, 4, 0 },
    { "RESULT-GP-DK", 1, 4, 0 },
    { "RESULT-GP-WC", 1, 4, 0 },
    { "RESULT-GP-PC", 1, 4, 0 },
    { "RESULT-GP-KP", 1, 4, 0 },
    { "RESULT-GP-RB", 1, 4, 0 },
    { "GHOST-MR", 1, 4, 0 },
    { "GHOST-DK", 1, 4, 0 },
    { "GHOST-WC", 1, 4, 0 },
    { "GHOST-PC", 1, 4, 0 },
    { "GHOST-KP", 1, 4, 0 },
    { "GHOST-RB", 1, 4, 0 },
    { "WIN-GHOST-MR", 1, 4, 0 },
    { "WIN-GHOST-DK", 1, 4, 0 },
    { "WIN-GHOST-WC", 1, 4, 0 },
    { "WIN-GHOST-PC", 1, 4, 0 },
    { "WIN-GHOST-KP", 1, 4, 0 },
    { "WIN-GHOST-RB", 1, 4, 0 },
    { "RECORD-TA", 19, 6, 0 },
    { "RECORD-STG", 3, 6, 0 },
    { "RECORD-CRS", 1, 6, 0 },
    { "RECORD-DIR", 1, 6, 0 },
    { "MISS-GP", 1, 1, 0 },
    { "BATTLE-WIN-MR-TAG", 6, 1, 0 },
    { "BATTLE-WIN-DK-TAG", 6, 1, 0 },
    { "BATTLE-WIN-WC-TAG", 6, 1, 0 },
    { "BATTLE-WIN-PC-TAG", 6, 1, 0 },
    { "BATTLE-WIN-KP-TAG", 6, 1, 0 },
    { "BATTLE-WIN-RB-TAG", 6, 1, 0 },
    { "BATTLE-LOSE-MR-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-DK-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-WC-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-PC-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-KP-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-RB-TAG", 1, 1, 0 },
};
BitpackEntry g_cardFieldsV1[64] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { "VERSION", 3, 1, 0 },
    { "COUNTRY", 1, 1, 0 },
    { "CAMERA-TAG", 1, 1, 0 },
    { "REMAIN", 6, 1, 0 },
    { "UPDATE", 1, 1, 0 },
    { "NAME", 8, 5, 0 },
    { "CHARA", 4, 1, 0 },
    { "TITLE", 8, 1, 0 },
    { "TITLE-PARAM", 3, 1, 0 },
    { "VOLUME", 3, 1, 0 },
    { "URA", 2, 1, 0 },
    { "WINS", 10, 1, 0 },
    { "LOSE", 10, 1, 0 },
    { "GET-ITEM-LIST", 1, 100, 0 },
    { "LAST-GET-ITEM", 8, 1, 0 },
    { "ITEMPACK-1", 8, 3, 0 },
    { "ITEMPACK-2", 8, 3, 0 },
    { "RESULT-GP-MR", 1, 4, 0 },
    { "RESULT-GP-DK", 1, 4, 0 },
    { "RESULT-GP-WC", 1, 4, 0 },
    { "RESULT-GP-PC", 1, 4, 0 },
    { "RESULT-GP-KP", 1, 4, 0 },
    { "RESULT-GP-RB", 1, 4, 0 },
    { "GHOST-MR", 1, 4, 0 },
    { "GHOST-DK", 1, 4, 0 },
    { "GHOST-WC", 1, 4, 0 },
    { "GHOST-PC", 1, 4, 0 },
    { "GHOST-KP", 1, 4, 0 },
    { "GHOST-RB", 1, 4, 0 },
    { "WIN-GHOST-MR", 1, 4, 0 },
    { "WIN-GHOST-DK", 1, 4, 0 },
    { "WIN-GHOST-WC", 1, 4, 0 },
    { "WIN-GHOST-PC", 1, 4, 0 },
    { "WIN-GHOST-KP", 1, 4, 0 },
    { "WIN-GHOST-RB", 1, 4, 0 },
    { "RECORD-TA", 19, 4, 0 },
    { "RECORD-STG", 3, 4, 0 },
    { "RECORD-CRS", 1, 4, 0 },
    { "RECORD-DIR", 1, 4, 0 },
    { "RECORD-CLASS", 1, 4, 0 },
    { "MISS-GP", 1, 1, 0 },
    { "BATTLE-WIN-MR-TAG", 6, 1, 0 },
    { "BATTLE-WIN-DK-TAG", 6, 1, 0 },
    { "BATTLE-WIN-WC-TAG", 6, 1, 0 },
    { "BATTLE-WIN-PC-TAG", 6, 1, 0 },
    { "BATTLE-WIN-KP-TAG", 6, 1, 0 },
    { "BATTLE-WIN-RB-TAG", 6, 1, 0 },
    { "BATTLE-LOSE-MR-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-DK-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-WC-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-PC-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-KP-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-RB-TAG", 1, 1, 0 },
    { "PLAYCOUNT-TAG", 6, 1, 0 },
    { "PLAY-SUNDAYCOUNT-TAG", 6, 1, 0 },
    { "ITEMPACK-LAST-TAG", 1, 1, 0 },
    { "TA-RECORD-TA", 19, 1, 0 },
    { "TA-RECORD-STG", 3, 1, 0 },
    { "TA-RECORD-CRS", 1, 1, 0 },
    { "TA-RECORD-DIR", 1, 1, 0 },
    { "TITLE-PARAM2", 1, 1, 0 },
    { "TA-RECORD-CLASS", 1, 1, 0 },
};

/* The field-name lists the decoder walks. */
static const char *const kCupResultFields[6] = {
    "RESULT-GP-MR", "RESULT-GP-DK", "RESULT-GP-WC", "RESULT-GP-PC", "RESULT-GP-KP", "RESULT-GP-RB"
};
static const char *const kGhostFields[6] = {
    "GHOST-MR", "GHOST-DK", "GHOST-WC", "GHOST-PC", "GHOST-KP", "GHOST-RB"
};
static const char *const kWinGhostFields[6] = {
    "WIN-GHOST-MR", "WIN-GHOST-DK", "WIN-GHOST-WC", "WIN-GHOST-PC", "WIN-GHOST-KP", "WIN-GHOST-RB"
};
static const char *const kCupResultCgFields[6] = {
    "RESULT-CG-MR", "RESULT-CG-DK", "RESULT-CG-WC", "RESULT-CG-PC", "RESULT-CG-KP", "RESULT-CG-RB"
};
static const char *const kBattleTagFields[12] = {
    "BATTLE-WIN-MR-TAG", "BATTLE-LOSE-MR-TAG", "BATTLE-WIN-DK-TAG", "BATTLE-LOSE-DK-TAG",
    "BATTLE-WIN-WC-TAG", "BATTLE-LOSE-WC-TAG", "BATTLE-WIN-PC-TAG", "BATTLE-LOSE-PC-TAG",
    "BATTLE-WIN-KP-TAG", "BATTLE-LOSE-KP-TAG", "BATTLE-WIN-RB-TAG", "BATTLE-LOSE-RB-TAG"
};
static const char *const kItemPackFields[2] = { "ITEMPACK-1", "ITEMPACK-2" };
static const signed char kAppCode[3] = { 'M', 'K', 'A' };

}

extern "C" u8 CardSaveData_Parser(LegacyCardData *dest, void *pack, u8 publish);
extern "C" int Card_VerifyChecksum(void *unused, u8 *raw);

/* Resets the in-memory card record to a fresh card. */
void LegacyCardData::InitDefaults(unsigned char applyVolume) {
    for (int i = 0; i < 6; i++) {
        name[i] = 0;
    }
    for (int i = 0; i < 0x3C; i++) {
        items[i] = 0;
    }
    for (int j = 0; j < 0x64; j++) {
        getItemList[j] = 0;
    }
    language = isEnglishVersion();
    chara = -1;
    remain = PLAYERDATA_CARD_PLAYS;
    update = 0;
    volume = 2;
    memset(this, 0, 0xC);
    ura = 0;
    camera = 1;
    {
        unsigned char *item = items;
        for (int i = 0; i < 12; i++) {
            *item++ = 1;
        }
    }
    items[23] = 1;
    items[22] = 1;
    lastGetItem = 0xFF;
    title = 0;
    titleParam = 0xFF;
    cardUse = 0;
    if (applyVolume == 1) {
        SetCardUse(cardUse);
    }
    for (int cup = 0; cup < 6; cup++) {
        for (int slot = 0; slot < 4; slot++) {
            gpResult[cup][slot] = 0;
        }
    }
    for (int cup = 0; cup < 6; cup++) {
        for (int slot = 0; slot < 4; slot++) {
            gpRule[cup][slot] = 0;
        }
    }
    playSundayCount = 0;
    playCount = 0;
    playTotal = 0;
    unused184 = 0;
    uraReset = ura;
    unused198 = 0;
    unused17F = 0;
}

inline int LegacyCardData::OwnedAlias(const AliasRow* row, int item) {
    if (row->source == item && getItemList[row->ownedIndex] == 1) return row->result;
    return -1;
}

/* Whether one of the 60 owned items is `wanted`: the same id, or with
 * aliasMode the same item behind the aliases (an aliased copy counts for
 * the plain item, not the other way round); a golden shell, washtub or
 * banana counts as owned when the plain one is. */
unsigned char LegacyCardData::OwnsAnyAlias(int wanted, unsigned char aliasMode) {
    signed char wantedFlag = 0;
    int wantedSource = ItemAlias_DestToSource((unsigned char)wanted, &wantedFlag);
    for (int i = 0; i < 60; ++i) {
        if (items[i] == 1) {
            int resolved = ResolveOwnedAlias(i);
            unsigned char found = 0;
            if (aliasMode == 0) {
                if (wanted == resolved) found = 1;
            } else {
                signed char resolvedFlag = 0;
                int source = ItemAlias_DestToSource((unsigned char)resolved, &resolvedFlag);
                if (source == wantedSource) {
                    if (resolvedFlag == 1 && wantedFlag == 0) found = 1;
                    else if (resolvedFlag == 0 && wantedFlag == 0) found = 1;
                    else if (resolvedFlag == 1 && wantedFlag == 1) found = 1;
                }
                if (wanted == ITEM_GOLD_KOURA && source == ITEM_MIDORI_KOURA) found = 1;
                if (wanted == ITEM_GOLD_TARAI && source == ITEM_TARAI) found = 1;
                if (wanted == ITEM_GOLD_BANANA && source == ITEM_BANANA) found = 1;
            }
            if (found == 1) return 1;
        }
    }
    return 0;
}

/* The item behind card slot `slot` (0-59): a per-character entry
 * (ITEM_COUNT to ITEM_COUNT + 5) becomes the last character's item from
 * g_variantItemTables, then the first alias row for it whose condition
 * item is in getItemList replaces it. */
int LegacyCardData::ResolveOwnedAlias(int slot) {
    if (slot < 0 || (unsigned int)slot >= 60) return 0;
    int item = g_cardSlotItems[slot];
    if (item >= ITEM_COUNT && item <= ITEM_COUNT + 5) {
        item -= ITEM_COUNT;
        item = g_variantItemTables[item][g_playerData.lastCharacter];
    }
    for (int i = 0; i < 104; ++i) {
        int alias = OwnedAlias(&g_ownedItemAliasRows[i], item);
        if (alias >= 0) { item = alias; break; }
    }
    return item;
}

/* ASSUMED: the card pack routine of this unit. Nothing calls it, so the linker
 * dropped it and kept only its messages, behind the dispatcher's in the
 * string pool. It is written after card_pack (card2.cpp), which packs
 * the current record; what it did with each field is not known. */
int LegacyCardData::Pack(u8 *out) {
    Bitpack pack;

    DebugPrintf("******** card pack **********\n");
    bitpack_init(&pack, g_cardFieldsV1, 0x40, out, 1);
    DebugPrintf("card memory %d(byte) %d(bit)\n", bitpack_get_used_bytes(&pack), bitpack_get_used_bits(&pack));
    if (bitpack_get_used_bytes(&pack) > CARD_TRACK_BYTES) {
        DebugPrintf("over card memory %d\n", bitpack_get_used_bytes(&pack));
        return 0;
    }
    if (chara >= CHARA_COUNT) {
        DebugPrintf("chara id error\n");
    }
    bitpack_write_field(&pack, chara, "CHARA", 0);
    return 1;
}

/* Reads a card image: the checksum gives the format version, and the fields
 * are read with that version's table (a version 0 card, from the location
 * test, sets locTestCard when published). With publish == 1 and a good read
 * the card becomes the one in use. 0 on a bad checksum, an unknown version or
 * too much data. */
u8 LegacyCardData::Unpack(const void *raw, u8 publish) {
    Bitpack *pack;
    u8 copy[CARD_TRACK_BYTES];

    DebugPrintf("******** card unpack **********\n");
    if (raw == 0) {
        DebugPrintf("memory null\n");
        return 0;
    }
    u8 result = 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    int version = Card_VerifyChecksum(this, copy);
    if (version < 0) return 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    if (version >= 0) {
      if (version == CARDVER_LEGACY_0) {
        pack = new Bitpack(g_cardFieldsV0, 0x37, copy, 0);
        if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES)
            result = UnpackV1(pack, publish);
        remain = 0;
        if (publish == 1) g_playerData.locTestCard = 1;
      } else if (version == CARDVER_LEGACY_1) {
        pack = new Bitpack(g_cardFieldsV1, 0x40, copy, 0);
        if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES)
            result = CardSaveData_Parser(this, pack, publish);
      } else {
        DebugPrintf("no card data\n");
        return 0;
      }
    } else {
        DebugPrintf("no card data\n");
        return 0;
    }
    DebugPrintf("card memory %d(byte) %d(bit) remain %d(bit)\n", bitpack_get_used_bytes(pack),
                bitpack_get_used_bits(pack), 0x228 - bitpack_get_used_bits(pack));
    /* The original overflow path returns before releasing pack. */
    if (bitpack_get_used_bytes(pack) > CARD_TRACK_BYTES) return 0;
    delete pack;
    if (publish == 1 && result == 1) {
        cardUse = 1;
        g_cardHasUra = ura >= 1;
        SetCardUse(cardUse);
    }
    return result;
}

/* Packed card integrity check; the first argument is unused by this format. */
int Card_VerifyChecksum(void *unused, u8 *raw)
{
    Bitpack pack;
    u32 checksum;
    u32 signature;
    int j;
    bitpack_init(&pack, g_cardHeaderFields, 3, raw, 0);
    u8 *p = raw;
    checksum = 0;
    u32 sum = 0;
    bitpack_read_field_by_name(&pack, "CHECKSUM", &checksum, 0);
    bitpack_write_field(&pack, 0, "CHECKSUM", 0);
    for (int i = 0; i < CARD_TRACK_BYTES; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, checksum, "CHECKSUM", 0);
    DebugPrintf("checksum calc %d backup %d\n", sum &= 0xFF, checksum);
    if (sum != checksum) {
        DebugPrintf("check sum error\n");
        return -1;
    }
    DebugPrintf("app code ");
    for (j = 0; j < 3; j++) {
        bitpack_read_field_by_name(&pack, "APP-CODE", &signature, j);
        DebugPrintf("%c", signature);
        if (kAppCode[j] != signature) return -1;
    }
    DebugPrintf("\n");
    u32 version = -1;
    bitpack_read_field_by_name(&pack, "VERSION", &version, 0);
    DebugPrintf("version %d\n", version);
    return version;
}

/* A word of the card read as yes or no. It takes a long: a u32 parameter is
 * replaced by the caller's word, and then `progress` in the two result
 * inlines below gets another register. */
static bool CardFlag(long word) { return word != 0; }

/* UnpackV1 decodes a version-0 card (CARDVER_LEGACY_0, the
 * g_cardFieldsV0 schema; see the dispatcher above), whatever its name says. */
u8 LegacyCardData::UnpackV1(void *pack, u8 publish_character) {
    u32 locale = 0;
    u32 name_value;
    u32 value;
    u8 flag0 = 0;
    u8 flag1 = 0;
    u8 flag2 = 0;
    u16 *cursor;

    bitpack_read_field_by_name(pack, "COUNTRY", &locale, 0);
    if (locale != isEnglishVersion()) {
        return 0;
    }
    memset(this, 0, 12);
    int i = 0;
    cursor = name;
    for (; i < 5; i++, cursor++) {
        bitpack_read_field_by_name(pack, "NAME", &name_value, i);
        *cursor = CardChar_ToSjis((u8)name_value);
    }
    if (NameCheck_CardName(name) == 1) {
        DebugPrintf("bad name string\n");
        return 0;
    }

    bitpack_read_field_by_name(pack, "CHARA", &value, 0);
    chara = value;
    title = 0xFF;
    titleParam = 0;
    bitpack_read_field_by_name(pack, "VOLUME", &value, 0);
    volume = value;
    bitpack_read_field_by_name(pack, "WINS", &value, 0);
    wins = value;
    bitpack_read_field_by_name(pack, "LOSE", &value, 0);
    losses = value;
    bitpack_read_field_by_name(pack, "REMAIN", &value, 0);
    remain = value;
    bitpack_read_field_by_name(pack, "UPDATE", &value, 0);
    update = CardFlag(value);
    u32 flag_value = 0;
    for (int unlock_index = 0; unlock_index < 100; unlock_index++) {
        bitpack_read_field_by_name(pack, "GET-ITEM-LIST", &flag_value, unlock_index);
        if (flag_value == 1) {
            if (unlock_index == 0) flag0 = 1;
            if (unlock_index == 1) flag1 = 1;
            if (unlock_index == 2) flag2 = 1;
        }
    }
    if (publish_character == 1) {
        g_characterId = (CharacterId)chara;
    }
    if (!flag0) flag0 = 1;
    else if (!flag1) flag1 = 1;
    else if (!flag2) flag2 = 1;
    getItemList[0] = flag0;
    getItemList[1] = flag1;
    getItemList[2] = flag2;
    return 1;
}

/* Stores course i's time attack rank, wins, cleared and visited flags, and
 * class progress 2 with an award, else 0. */
void LegacyCardData::StoreRaceResult(int i,
    const u32 &rank, const u32 &wins, const u32 &cleared,
    const u32 &visited, const u32 &award) {
    u32 progress = 2;
    recordTa[i] = rank;
    recordStg[i] = wins;
    recordCrs[i] = CardFlag(cleared);
    recordDir[i] = CardFlag(visited);
    if (award == 0) progress = 0;
    recordClass[i] = progress;
}

void LegacyCardData::StoreTotalResult(const u32 &rank, const u32 &wins, const u32 &cleared,
    const u32 &visited, const u32 &award) {
    u32 progress = 2;
    taRecordTa = rank;
    taRecordStg = wins;
    taRecordCrs = CardFlag(cleared);
    taRecordDir = CardFlag(visited);
    if (award == 0) progress = 0;
    taRecordClass = progress;
}

/* Decodes a version-1 card (CARDVER_LEGACY_1, the g_cardFieldsV1 schema). */
u8 CardSaveData_Parser(LegacyCardData *dest, void *pack, u8 publish)
{
    u32 locale = 0, name, value;
    u32 cupRank;
    u32 rank, wins, cleared, visited, award;
    u32 grid, extra, unlock, counter, enabled, selection, selectedFlag;
    u32 mileage;
    unsigned int cupGroup;
    int nameIndex;
    const char *const *fields;
    int i;
    bitpack_read_field_by_name(pack, "COUNTRY", &locale, 0);
    if (locale != isEnglishVersion()) return 0;
    memset(dest, 0, 12);
    for (nameIndex = 0; nameIndex < 5; nameIndex++) {
        bitpack_read_field_by_name(pack, "NAME", &name, nameIndex);
        dest->name[nameIndex] = CardChar_ToSjis((u8)name);
    }
    if (NameCheck_CardName(dest->name) == 1) {
        DebugPrintf("bad name string\n");
        return 0;
    }
    bitpack_read_field_by_name(pack, "CHARA", &value, 0);
    dest->chara = value;
    bitpack_read_field_by_name(pack, "TITLE", &value, 0);
    dest->title = value;
    bitpack_read_field_by_name(pack, "TITLE-PARAM", &value, 0);
    dest->titleParam = value;
    bitpack_read_field_by_name(pack, "TITLE-PARAM2", &value, 0);
    dest->titleParam |= (value << 3) & 8;
    bitpack_read_field_by_name(pack, "VOLUME", &value, 0);
    dest->volume = value;
    bitpack_read_field_by_name(pack, "LAST-GET-ITEM", &value, 0);
    dest->lastGetItem = value;
    bitpack_read_field_by_name(pack, "URA", &value, 0);
    dest->ura = value;
    bitpack_read_field_by_name(pack, "WINS", &value, 0);
    dest->wins = value;
    bitpack_read_field_by_name(pack, "LOSE", &value, 0);
    dest->losses = value;
    bitpack_read_field_by_name(pack, "REMAIN", &value, 0);
    dest->remain = value;
    bitpack_read_field_by_name(pack, "UPDATE", &value, 0);
    dest->update = CardFlag(value);
    bitpack_read_field_by_name(pack, "CAMERA-TAG", &value, 0);
    dest->camera = CardFlag(value);
    for (cupGroup = 0; cupGroup < 6; cupGroup++) {
        for (int cupIndex = 0; cupIndex < 4; cupIndex++) {
            bitpack_read_field_by_name(pack, kCupResultFields[cupGroup], &cupRank, cupIndex);
            dest->gpResult[cupGroup][cupIndex] = cupRank;
        }
    }
    for (int i = 0; i < 4; i++) {
        bitpack_read_field_by_name(pack, "RECORD-TA", &rank, i);
        bitpack_read_field_by_name(pack, "RECORD-STG", &wins, i);
        bitpack_read_field_by_name(pack, "RECORD-CRS", &cleared, i);
        bitpack_read_field_by_name(pack, "RECORD-DIR", &visited, i);
        bitpack_read_field_by_name(pack, "RECORD-CLASS", &award, i);
        dest->StoreRaceResult(i, rank, wins, cleared, visited, award);
    }
    bitpack_read_field_by_name(pack, "TA-RECORD-TA", &rank, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-STG", &wins, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CRS", &cleared, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-DIR", &visited, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CLASS", &award, 0);
    dest->StoreTotalResult(rank, wins, cleared, visited, award);
    {
        unsigned int group;
        int i;
        for (group = 0; group < 6; group++) {
            for (i = 0; i < 4; i++) {
                bitpack_read_field_by_name(pack, kWinGhostFields[group], &grid, i);
                dest->winGhost[group][i] = CardFlag(grid);
            }
        }
    }
    {
        unsigned int group;
        int i;
        for (group = 0; group < 6; group++) {
            extra = 0;
            for (i = 0; i < 4; i++) {
                bitpack_read_field_by_name(pack, kGhostFields[group], &extra, i);
                dest->ghost[group][i] = CardFlag(extra);
            }
        }
    }
    unlock = 0;
    {
    for (int unlockIndex = 0; unlockIndex < 100; unlockIndex++) {
        bitpack_read_field_by_name(pack, "GET-ITEM-LIST", &unlock, unlockIndex);
        dest->getItemList[unlockIndex] = CardFlag(unlock);
    }
    }
    const CardUnlockRule *rule = sCardUnlockTable.rules;
    for (i = 0; i < 203; i++, rule++) {
        if (rule->savedFlag >= 0 && dest->getItemList[rule->savedFlag] == 1 && rule->category >= 0)
            dest->items[rule->category] = 1;
        if (rule->group >= 0 && rule->savedFlag >= 0 && dest->getItemList[rule->savedFlag] == 1)
            dest->gpRule[rule->group - 1][rule->slot] = 1;
    }
    {
        unsigned int group;
        int i;
        for (group = 0; group < 2; group++) {
            counter = 0;
            for (i = 0; i < 3; i++) {
                bitpack_read_field_by_name(pack, kItemPackFields[group], &counter, i);
                dest->itemPack[group][i] = counter;
            }
        }
    }
    enabled = 0;
    bitpack_read_field_by_name(pack, "MISS-GP", &enabled, 0);
    dest->missGp = CardFlag(enabled);
    {
    unsigned int group;
    fields = kBattleTagFields;
    for (group = 0; group < 6; group++, fields += 2) {
        selection = 0;
        selectedFlag = 0;
        bitpack_read_field_by_name(pack, fields[0], &selection, 0);
        bitpack_read_field_by_name(pack, fields[1], &selectedFlag, 0);
        dest->battleWin[group] = selection;
        dest->battleLose[group] = CardFlag(selectedFlag);
    }
    }
    mileage = 0;
    bitpack_read_field_by_name(pack, "PLAYCOUNT-TAG", &mileage, 0);
    dest->playCount = mileage;
    bitpack_read_field_by_name(pack, "PLAY-SUNDAYCOUNT-TAG", &mileage, 0);
    dest->playSundayCount = mileage;
    dest->playTotal = dest->playSundayCount + dest->playCount;
    u32 total = 0;
    bitpack_read_field_by_name(pack, "ITEMPACK-LAST-TAG", &total, 0);
    dest->itemPackLast = total;
    if (publish == 1) g_characterId = (CharacterId)dest->chara;
    return 1;
}
