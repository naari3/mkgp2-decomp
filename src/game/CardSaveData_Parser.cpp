/* CardSaveData_Parser.cpp: one file with what were Items.cpp and
 * CardData_InitDefaults.c (12-24): adjacent in every section, Items reads
 * this unit's .rodata tables and has no data of its own. The blocks keep
 * the settings the former units were matched with. */
/* Legacy card unpacking: the parameter tables (.rodata 0x80315378..),
 * the record schemas and their field names, the two decoders (v0 records
 * through card_unpack_v1, v1 through CardSaveData_Parser), the checksum
 * check and the dispatcher. One TU: the dispatcher reaches its messages off
 * this unit's .rodata base, and the schemas' names share one string pool
 * (-rostr; the names of 8 bytes or less are this unit's .sdata2). The
 * decoders and the checksum keep C linkage. */
#include "game/GameIds.h"
#include "game/CardTrack.h"
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
#include "game/types/Bitpack.h"
#include "game/TextRenderer_Draw.h"
extern "C" {
#include "game/CardSaveParserPrivate.h"
#include "game/CardChecksumPoolPrivate.h"
#include "game/types/LegacyCardData.h"
#include "game/types/BitpackEntry.h"

/* .data: the item list of each item variant (Items.cpp reads them), and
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

/* Legacy card decoder: fills a LegacyCardData from the bitpack. The row
 * loops keep their byte pointers (a typed dest->gpResult[g][i] loop gives a
 * different strength reduction); the comments name the members. */
#include "game/BootDispatcher.h"
extern void *memset(void *, int, unsigned int);
#include "game/clGame.h"

/* `flag` is declared before `progress` so that, with copy propagation off,
 * the loaded word keeps its own low-numbered register and `progress` is
 * coloured first (r3, the loads r4). See docs/regalloc_patterns.md 100. */
static inline void StoreCardRaceResult(u8 *row, u8 *flags,
    const u32 *rank, const u32 *wins, const u32 *cleared,
    const u32 *visited, const u32 *award)
{
    u32 flag;
    u32 progress = 2;
    *(u32 *)row = *rank;
    flags[0] = *wins;
    flag = *cleared;
    flags[4] = flag != 0;
    flag = *visited;
    flags[8] = flag != 0;
    if (*award == 0) progress = 0;
    *(u32 *)(row + 0x1C) = progress;
}

static inline void StoreCardTotalResult(u8 *row,
    const u32 *rank, const u32 *wins, const u32 *cleared,
    const u32 *visited, const u32 *award)
{
    u32 flag;
    u32 progress = 2;
    *(u32 *)row = *rank;
    row[4] = *wins;
    flag = *cleared;
    row[5] = flag != 0;
    flag = *visited;
    row[6] = flag != 0;
    if (*award == 0) progress = 0;
    *(u32 *)(row + 8) = progress;
}

/* opt_propagation off keeps `flag` in the two result inlines a variable of
 * its own. */
#pragma opt_propagation off
u8 CardSaveData_Parser(LegacyCardData *dest, void *pack, u8 publish)
{
    u32 locale = 0, name, value;
    u32 cupRank;
    u32 rank, wins, cleared, visited, award;
    u32 grid, extra, unlock, counter, enabled, selection, selectedFlag;
    u32 mileage, total;
    u16 *cardName;
    u8 *cupCursor;
    u8 *cupRow;
    const char *const *cupFields;
    unsigned int cupGroup;
    int nameIndex;
    const char *const *fields;
    int cupIndex;
    int i;
    const CardUnlockRule *rule;
    bitpack_read_field_by_name(pack, "COUNTRY", &locale, 0);
    if (locale != isJapanese()) return 0;
    memset(dest, 0, 12);
    for (nameIndex = 0, cardName = dest->name; nameIndex < 5; nameIndex++, cardName++) {
        bitpack_read_field_by_name(pack, "NAME", &name, nameIndex);
        *cardName = CardChar_ToSjis((u8)name);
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
    dest->update = value != 0;
    bitpack_read_field_by_name(pack, "CAMERA-TAG", &value, 0);
    dest->camera = value != 0;
    cupRow = (u8 *)dest;
    cupFields = kCupResultFields;
    for (cupGroup = 0; cupGroup < 6; cupRow += 4, cupGroup++, cupFields++) {
        for (cupIndex = 0, cupCursor = cupRow; cupIndex < 4; cupIndex++, cupCursor++) {
            bitpack_read_field_by_name(pack, *cupFields, &cupRank, cupIndex);
            cupCursor[0xF] = cupRank; /* gpResult */
        }
    }
    {
        u8 *row;
        int i, j;
        unsigned int group;
        u8 *cursor;
        const char *const *fields;
    for (i = 0, row = (u8 *)dest; i < 4; i++, row += 4) {
        bitpack_read_field_by_name(pack, "RECORD-TA", &rank, i);
        bitpack_read_field_by_name(pack, "RECORD-STG", &wins, i);
        bitpack_read_field_by_name(pack, "RECORD-CRS", &cleared, i);
        bitpack_read_field_by_name(pack, "RECORD-DIR", &visited, i);
        bitpack_read_field_by_name(pack, "RECORD-CLASS", &award, i);
        StoreCardRaceResult(row + 0x4C /* recordTa */, dest->recordStg + i,
            &rank, &wins, &cleared, &visited, &award);
    }
    }
    bitpack_read_field_by_name(pack, "TA-RECORD-TA", &rank, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-STG", &wins, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CRS", &cleared, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-DIR", &visited, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CLASS", &award, 0);
    StoreCardTotalResult((u8 *)&dest->taRecordTa, &rank, &wins, &cleared, &visited, &award);
    {
        unsigned int group;
        int i, j;
        u8 *cursor, *row;
        const char *const *fields;
    row = (u8 *)dest;
    fields = kWinGhostFields;
    for (group = 0; group < 6; row += 4, group++, fields++) {
        for (i = 0, cursor = row; i < 4; i++, cursor++) {
            bitpack_read_field_by_name(pack, *fields, &grid, i);
            cursor[0x9C] = grid != 0; /* winGhost */
        }
    }
    }
    {
        unsigned int group;
        int i, j;
        u8 *cursor, *row;
        const char *const *fields;
    row = (u8 *)dest;
    fields = kGhostFields;
    for (group = 0; group < 6; row += 4, group++, fields++) {
        extra = 0;
        cursor = row;
        for (i = 0; i < 4; i++, cursor++) {
            bitpack_read_field_by_name(pack, *fields, &extra, i);
            cursor[0x84] = extra != 0; /* ghost */
        }
    }
    }
    unlock = 0;
    {
    int unlockIndex;
    for (unlockIndex = 0; unlockIndex < 100; unlockIndex++) {
        bitpack_read_field_by_name(pack, "GET-ITEM-LIST", &unlock, unlockIndex);
        dest->getItemList[unlockIndex] = unlock != 0;
    }
    }
    rule = sCardUnlockTable.rules;
    for (i = 0; i < 203; i++, rule++) {
        if (rule->savedFlag >= 0 && dest->getItemList[rule->savedFlag] == 1 && rule->category >= 0)
            dest->items[rule->category] = 1;
        if (rule->group >= 0 && rule->savedFlag >= 0 && dest->getItemList[rule->savedFlag] == 1)
            dest->gpRule[rule->group - 1][rule->slot] = 1;
    }
    {
        unsigned int group;
        const char *const *fields;
        int i;
        u8 *cursor, *row;
        int j;
    row = (u8 *)dest;
    for (group = 0, fields = kItemPackFields; group < 2; row += 12, group++, fields++) {
        counter = 0;
        cursor = row;
        for (j = 0; j < 3; j++, cursor += 4) {
            bitpack_read_field_by_name(pack, *fields, &counter, j);
            *(u32 *)(cursor+0x154) = counter; /* itemPack */
        }
    }
    }
    enabled = 0;
    bitpack_read_field_by_name(pack, "MISS-GP", &enabled, 0);
    dest->missGp = enabled != 0;
    {
    unsigned int group;
    fields = kBattleTagFields;
    for (group = 0; group < 6; group++, fields += 2) {
        selection = 0;
        selectedFlag = 0;
        bitpack_read_field_by_name(pack, fields[0], &selection, 0);
        bitpack_read_field_by_name(pack, fields[1], &selectedFlag, 0);
        dest->battleWin[group] = selection;
        dest->battleLose[group] = selectedFlag != 0;
    }
    }
    mileage = 0;
    bitpack_read_field_by_name(pack, "PLAYCOUNT-TAG", &mileage, 0);
    dest->playCount = mileage;
    bitpack_read_field_by_name(pack, "PLAY-SUNDAYCOUNT-TAG", &mileage, 0);
    dest->playSundayCount = mileage;
    dest->playTotal = dest->playSundayCount + dest->playCount;
    total = 0;
    bitpack_read_field_by_name(pack, "ITEMPACK-LAST-TAG", &total, 0);
    dest->itemPackLast = total;
    if (publish == 1) g_characterId = dest->chara;
    return 1;
}
#pragma opt_propagation reset

/* Assembly-grounded v1 unpack view; unknown player fields stay opaque. */


/* Sizes are the actual symbols.txt string extents, not guessed SDA hints. */

u8 card_unpack_v1(LegacyCardData *dest, void *pack, u8 publish_character)
{
    u32 locale = 0;
    u32 name_value;
    u32 value;
    u32 flag_value;
    u8 flag0 = 0;
    u8 flag1 = 0;
    u8 flag2 = 0;
    u16 *cursor;
    int i;
    int unlock_index;

    bitpack_read_field_by_name(pack, "COUNTRY", &locale, 0);
    if (locale != isJapanese()) {
        return 0;
    }
    memset(dest, 0, 12);
    i = 0;
    cursor = dest->name;
    for (; i < 5; i++, cursor++) {
        bitpack_read_field_by_name(pack, "NAME", &name_value, i);
        *cursor = CardChar_ToSjis((u8)name_value);
    }
    if (NameCheck_CardName(dest->name) == 1) {
        DebugPrintf("bad name string\n");
        return 0;
    }

    bitpack_read_field_by_name(pack, "CHARA", &value, 0);
    dest->chara = value;
    dest->title = 0xFF;
    dest->titleParam = 0;
    bitpack_read_field_by_name(pack, "VOLUME", &value, 0);
    dest->volume = value;
    bitpack_read_field_by_name(pack, "WINS", &value, 0);
    dest->wins = value;
    bitpack_read_field_by_name(pack, "LOSE", &value, 0);
    dest->losses = value;
    bitpack_read_field_by_name(pack, "REMAIN", &value, 0);
    dest->remain = value;
    bitpack_read_field_by_name(pack, "UPDATE", &value, 0);
    dest->update = value != 0;
    flag_value = 0;
    for (unlock_index = 0; unlock_index < 100; unlock_index++) {
        bitpack_read_field_by_name(pack, "GET-ITEM-LIST", &flag_value, unlock_index);
        if (flag_value == 1) {
            if (unlock_index == 0) flag0 = 1;
            if (unlock_index == 1) flag1 = 1;
            if (unlock_index == 2) flag2 = 1;
        }
    }
    if (publish_character == 1) {
        g_characterId = dest->chara;
    }
    if (!flag0) flag0 = 1;
    else if (!flag1) flag1 = 1;
    else if (!flag2) flag2 = 1;
    dest->getItemList[0] = flag0;
    dest->getItemList[1] = flag1;
    dest->getItemList[2] = flag2;
    return 1;
}

/* Packed card integrity check; the first argument is unused by this format. */
#include "util/bitpack.h"

int Card_VerifyChecksum(void *unused, u8 *raw)
{
    Bitpack pack;
    u32 checksum;
    u32 signature;
    u32 version;
    u32 sum;
    int j;
    int i;
    u8 *p;
    bitpack_init(&pack, g_cardHeaderFields, 3, raw, 0);
    p = raw;
    checksum = 0;
    sum = 0;
    bitpack_read_field_by_name(&pack, "CHECKSUM", &checksum, 0);
    bitpack_write_field(&pack, 0, "CHECKSUM", 0);
    for (i = 0; i < CARD_TRACK_BYTES; i++) {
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
    version = -1;
    bitpack_read_field_by_name(&pack, "VERSION", &version, 0);
    DebugPrintf("version %d\n", version);
    return version;
}
}

/* Legacy card dispatch with native new-expression cleanup.
 * Keep usage queries as call arguments for right-to-left evaluation. */
extern "C" {
void *memcpy(void *, const void *, unsigned long);
#include "game/MemoryManager_Alloc.h"
}
void *operator new(size_t);
void operator delete(void *);


extern "C" u8 card_unpack_legacy_dispatch(LegacyCardData *dest, const void *raw, u8 publish)
{
    u8 result;
    int version;
    Bitpack *pack;
    u8 copy[CARD_TRACK_BYTES];

    DebugPrintf("******** card unpack **********\n");
    if (raw == 0) {
        DebugPrintf("memory null\n");
        return 0;
    }
    result = 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    version = Card_VerifyChecksum(dest, copy);
    if (version < 0) return 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    if (version >= 0) {
      if (version == CARDVER_LEGACY_0) {
        pack = new Bitpack(g_cardFieldsV0, 0x37, copy, 0);
        if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES)
            result = card_unpack_v1(dest, pack, publish);
        dest->remain = 0;
        if (publish == 1) g_playerData.locTestCard = 1;
      } else if (version == CARDVER_LEGACY_1) {
        pack = new Bitpack(g_cardFieldsV1, 0x40, copy, 0);
        if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES)
            result = CardSaveData_Parser(dest, pack, publish);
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
    MemoryManager_TimedFree(pack);
    if (publish == 1 && result == 1) {
        dest->volumeFlag = 1;
        g_cardHasUra = dest->ura >= 1;
        SetCardUse(dest->volumeFlag);
    }
    return result;
}

/* The card pack routine of this unit is not linked into the game; its
 * messages stay in the pool after the dispatcher's (force_active in
 * config.yml keeps the object). */
extern "C" const struct CardPackMessages {
    char packHeader[32];
    char packMemory[32];
    char overCardMemory[24];
    char charaIdError[16];
} kCardPackMessages = {
    "******** card pack **********\n",
    "card memory %d(byte) %d(bit)\n",
    "over card memory %d\n",
    "chara id error\n",
};

/* ---- Items.cpp ---- */
// Ownership-dependent item aliases, read from the tables at the top of this file.
struct AliasRow { int source; int ownedIndex; int result; };
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
extern "C" {
extern const int *g_variantItemTables[6];
#include "game/ItemAlias.h"
}
static inline int OwnedAlias(LegacyCardData* self, const AliasRow* row, int item) {
    if (row->source == item && self->getItemList[row->ownedIndex] == 1) return row->result;
    return -1;
}
static inline int Resolve(LegacyCardData* self, int slot) {
    if (slot < 0 || (unsigned int)slot >= 60) return 0;
    const AliasRow* row;
    int item = g_cardSlotItems[slot];
    int i;
    if (item >= 0x115 && item <= 0x11A) {
        item -= 0x115;
        item = g_variantItemTables[item][g_playerData.variant];
    }
    row = (const AliasRow *)g_ownedItemAliasRows;
    for (i = 0; i < 104; ++i) {
        int alias = OwnedAlias(self, row, item);
        if (alias >= 0) { item = alias; break; }
        ++row;
    }
    return item;
}
extern "C" int Items_ResolveOwnedAlias(LegacyCardData* self, int slot) {
    if (slot < 0 || (unsigned int)slot >= 60) return 0;
    int item = g_cardSlotItems[slot];
    int i;
    if (item >= 0x115 && item <= 0x11A) {
        item -= 0x115;
        item = g_variantItemTables[item][g_playerData.variant];
    }
    for (i = 0; i < 104; ++i) {
        int alias = OwnedAlias(self, &((const AliasRow *)g_ownedItemAliasRows)[i], item);
        if (alias >= 0) { item = alias; break; }
    }
    return item;
}
extern "C" unsigned char Items_PlayerOwnsAnyAlias(LegacyCardData* self, int wanted, unsigned char aliasMode) {
    signed char wantedFlag = 0;
    int wantedSource = ItemAlias_DestToSource((unsigned char)wanted, (unsigned char*)&wantedFlag);
    for (int i = 0; i < 60; ++i) {
        if (self->items[i] == 1) {
            int resolved = Resolve(self, i);
            unsigned char found = 0;
            if (0 == aliasMode) { if (wanted == resolved) found = 1; }
            else {
                signed char resolvedFlag = 0;
                int source = ItemAlias_DestToSource((unsigned char)resolved, (unsigned char*)&resolvedFlag);
                if (source == wantedSource) {
                    if (1 == resolvedFlag && (signed char)wantedFlag == 0) found = 1;
                    else if ((signed char)resolvedFlag == 0 && (signed char)0 == wantedFlag) found = 1;
                    else if ((signed char)1 == resolvedFlag && wantedFlag == 1) found = 1;
                }
                if (ITEM_GOLD_KOURA == wanted && ITEM_MIDORI_KOURA == source) found = 1;
                if (ITEM_GOLD_TARAI == wanted && source == ITEM_TARAI) found = 1;
                if (ITEM_GOLD_BANANA == wanted && ITEM_BANANA == source) found = 1;
            }
            if (found == 1) return 1;
        }
    }
    return 0;
}

/* ---- CardData_InitDefaults.c ---- */
extern "C" {
/*
 * CardData_InitDefaults, 0x80090C88..0x80090FF0: resets the in-memory
 * card save image to a fresh card.
 *
 * The record type and its field names are in LegacyCardData.h.
 */

#include "game/types/LegacyCardData.h"

#include "game/clGame.h"


void CardData_InitDefaults(LegacyCardData *data, unsigned char applyVolume)
{
    int i;

    for (i = 0; i < 6; i++) {
        data->name[i] = 0;
    }
    for (i = 0; i < 0x3C; i++) {
        data->items[i] = 0;
    }
    {
        int j;
        for (j = 0; j < 0x64; j++) {
            data->getItemList[j] = 0;
        }
    }
    data->language = isJapanese();
    data->chara = -1;
    data->remain = PLAYERDATA_CARD_PLAYS;
    data->update = 0;
    data->volume = 2;
    memset(data, 0, 0xC);
    data->ura = 0;
    data->camera = 1;
    data->items[0] = 1;
    data->items[1] = 1;
    data->items[2] = 1;
    data->items[3] = 1;
    data->items[4] = 1;
    data->items[5] = 1;
    data->items[6] = 1;
    data->items[7] = 1;
    data->items[8] = 1;
    data->items[9] = 1;
    data->items[10] = 1;
    data->items[11] = 1;
    data->items[23] = 1;
    data->items[22] = 1;
    data->lastGetItem = 0xFF;
    data->title = 0;
    data->titleParam = 0xFF;
    data->volumeFlag = 0;
    if (applyVolume == 1) {
        SetCardUse(data->volumeFlag);
    }
    for (i = 0; i < 0x30; i++) {
        data->gpResult[0][i] = 0;
    }
    data->playSundayCount = 0;
    data->playCount = 0;
    data->playTotal = 0;
    data->byte184 = 0;
    data->uraReset = data->ura;
    data->byte198 = 0;
    data->byte17F = 0;
    /* fakematch: testing the unrolled loop's final count makes MWCC
     * reschedule the restores and load LR before r31 and r30.
     * natural: fall through after clearing byte17F.
     * Tried 12-24 (lane 2), none loads LR first (two keep the natural order,
     * two move more): `unsigned int i`, an explicit `return;`, byte17F
     * cleared before byte198, the 0x30 loop through an `unsigned char *` cast;
     * returning the gpResult pointer (PlayerData::Reset's form) makes the
     * zero r4 and still restores before LR.
     * 12-25 (lane 2, tools/helpers/formclimb.py, 6912 forms): const `data`
     * and `applyVolume`, the 0x30 loop as int / unsigned / byte pointer /
     * flat index, the name loop as memset, getItemList by i / j / unsigned j,
     * the first memset moved, the last three stores reordered, `!= 0` for
     * applyVolume, an explicit return: none below these 2 lines.
     * 12-25 (fable thread): what counts is a branch to the end that the code
     * generator removes late. `if (!data) return;` at the end gives the
     * order too, but leaves its compare (1 line). Folded earlier, so without
     * effect: empty loops, `if (applyVolume) {}`, an empty switch, the last
     * stores in an inline, a dead instruction for a second scheduling pass;
     * the 0x30 loop as the last statement moves the stores. */
    if (i == sizeof(data->gpResult) * 2) {
        return;
    }
}
}
