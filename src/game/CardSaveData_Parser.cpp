/* Legacy card unpacking: the field-name pool and parameter tables
 * (.rodata 0x80315378..0x80317680), the v1 and v2 decoders, the checksum
 * check and the dispatcher. One TU: card_unpack_legacy_dispatch reaches the
 * card pack messages off this unit's .rodata base, and the v0/v1 field
 * schemas in .data name strings from the same pool. The decoders and the
 * checksum keep C linkage. */
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
#include "game/types/Bitpack.h"
extern "C" {
#include "game/CardSaveParserPrivate.h"
#include "game/CardChecksumPoolPrivate.h"
#include "game/types/LegacyCardData.h"
#include "game/types/BitpackEntry.h"

/* .data: the item list of each item variant (Items.cpp reads them), and
 * the header schema of the packed card record. */
extern const char lbl_806D3440[8];
int *g_variantItemTables[6] = {
    (int *)kVariantItems0, (int *)kVariantItems1,
    (int *)kVariantItems2, (int *)kVariantItems3,
    (int *)kVariantItems4, (int *)kVariantItems5,
};
struct BitpackEntry g_cardHeaderFields[3] = {
    { lbl_803170FC, 8, 3, 0 },
    { lbl_80317108, 8, 1, 0 },
    { lbl_806D3440, 3, 1, 0 },
};

/* Legacy card decoder: fills a LegacyCardData from the bitpack. The row
 * loops keep their byte pointers (a typed dest->gpResult[g][i] loop gives a
 * different strength reduction); the comments name the members. */
extern u32 isJapanese(void);
extern void *memset(void *, int, unsigned int);
extern u16 CardChar_ToSjis(u16);
extern u8 NameCheck_CardName(u16 *);
extern int g_characterId;
extern const char lbl_806D3448[8], lbl_806D3450[7], lbl_806D3458[7];
extern const char lbl_806D3460[5], lbl_806D3468[6], lbl_806D3470[6];
extern const char lbl_806D3478[7], lbl_806D3480[4], lbl_806D3484[5], lbl_806D348C[5];
extern const char lbl_806D3494[8];
extern const char *const lbl_806D349C[2];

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
    flag = *cleared; flags[4] = flag != 0;
    flag = *visited; flags[8] = flag != 0;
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
    flag = *cleared; row[5] = flag != 0;
    flag = *visited; row[6] = flag != 0;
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
    bitpack_read_field_by_name(pack, lbl_806D3448, &locale, 0);
    if (locale != isJapanese()) return 0;
    memset(dest, 0, 12);
    for (nameIndex = 0, cardName = dest->name; nameIndex < 5; nameIndex++, cardName++) {
        bitpack_read_field_by_name(pack, lbl_806D3460, &name, nameIndex);
        *cardName = CardChar_ToSjis((u8)name);
    }
    if (NameCheck_CardName(dest->name) == 1) {
        DebugPrintf((const char *)lbl_80317544);
        return 0;
    }
    bitpack_read_field_by_name(pack, lbl_806D3468, &value, 0); dest->chara = value;
    bitpack_read_field_by_name(pack, lbl_806D3470, &value, 0); dest->title = value;
    bitpack_read_field_by_name(pack, (const char *)lbl_80317124, &value, 0); dest->titleParam = value;
    bitpack_read_field_by_name(pack, (const char *)lbl_80317434, &value, 0); dest->titleParam |= (value << 3) & 8;
    bitpack_read_field_by_name(pack, lbl_806D3478, &value, 0); dest->volume = value;
    bitpack_read_field_by_name(pack, (const char *)lbl_80317140, &value, 0); dest->lastGetItem = value;
    bitpack_read_field_by_name(pack, lbl_806D3480, &value, 0); dest->ura = value;
    bitpack_read_field_by_name(pack, lbl_806D3484, &value, 0); dest->wins = value;
    bitpack_read_field_by_name(pack, lbl_806D348C, &value, 0); dest->losses = value;
    bitpack_read_field_by_name(pack, lbl_806D3450, &value, 0); dest->remain = value;
    bitpack_read_field_by_name(pack, lbl_806D3458, &value, 0); dest->update = value != 0;
    bitpack_read_field_by_name(pack, (const char *)lbl_8031739C, &value, 0); dest->camera = value != 0;
    cupRow = (u8 *)dest;
    cupFields = lbl_80317454;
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
        bitpack_read_field_by_name(pack, (const char *)lbl_8031727C, &rank, i);
        bitpack_read_field_by_name(pack, (const char *)lbl_80317288, &wins, i);
        bitpack_read_field_by_name(pack, (const char *)lbl_80317294, &cleared, i);
        bitpack_read_field_by_name(pack, (const char *)lbl_803172A0, &visited, i);
        bitpack_read_field_by_name(pack, (const char *)lbl_803173A8, &award, i);
        StoreCardRaceResult(row + 0x4C /* recordTa */, dest->recordStg + i,
            &rank, &wins, &cleared, &visited, &award);
    }
    }
    bitpack_read_field_by_name(pack, (const char *)lbl_803173F4, &rank, 0);
    bitpack_read_field_by_name(pack, (const char *)lbl_80317404, &wins, 0);
    bitpack_read_field_by_name(pack, (const char *)lbl_80317414, &cleared, 0);
    bitpack_read_field_by_name(pack, (const char *)lbl_80317424, &visited, 0);
    bitpack_read_field_by_name(pack, (const char *)lbl_80317444, &award, 0);
    StoreCardTotalResult((u8 *)&dest->taRecordTa, &rank, &wins, &cleared, &visited, &award);
    {
        unsigned int group;
        int i, j;
        u8 *cursor, *row;
        const char *const *fields;
    row = (u8 *)dest;
    fields = lbl_80317484;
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
    fields = lbl_8031746C;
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
        bitpack_read_field_by_name(pack, (const char *)lbl_80317130, &unlock, unlockIndex);
        dest->getItemList[unlockIndex] = unlock != 0;
    }
    }
    rule = (const CardUnlockRule *)lbl_803160C0;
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
    for (group = 0, fields = lbl_806D349C; group < 2; row += 12, group++, fields++) {
        counter = 0;
        cursor = row;
        for (j = 0; j < 3; j++, cursor += 4) {
            bitpack_read_field_by_name(pack, *fields, &counter, j);
            *(u32 *)(cursor+0x154) = counter; /* itemPack */
        }
    }
    }
    enabled = 0;
    bitpack_read_field_by_name(pack, lbl_806D3494, &enabled, 0);
    dest->missGp = enabled != 0;
    {
    unsigned int group;
    fields = lbl_80317514;
    for (group = 0; group < 6; group++, fields += 2) {
        selection = 0; selectedFlag = 0;
        bitpack_read_field_by_name(pack, fields[0], &selection, 0);
        bitpack_read_field_by_name(pack, fields[1], &selectedFlag, 0);
        dest->battleWin[group] = selection;
        dest->battleLose[group] = selectedFlag != 0;
    }
    }
    mileage = 0;
    bitpack_read_field_by_name(pack, (const char *)lbl_803173B8, &mileage, 0); dest->playCount = mileage;
    bitpack_read_field_by_name(pack, (const char *)lbl_803173C8, &mileage, 0); dest->playSundayCount = mileage;
    dest->playTotal = dest->playSundayCount + dest->playCount;
    total = 0;
    bitpack_read_field_by_name(pack, (const char *)lbl_803173E0, &total, 0); dest->itemPackLast = total;
    if (publish == 1) g_characterId = dest->chara;
    return 1;
}
#pragma opt_propagation reset

/* Assembly-grounded v1 unpack view; unknown player fields stay opaque. */

extern void *memset(void *dst, int value, unsigned int size);
extern u16 CardChar_ToSjis(u16 value);
extern u8 NameCheck_CardName(u16 *name);
extern int g_characterId;

/* Sizes are the actual symbols.txt string extents, not guessed SDA hints. */
extern const char lbl_806D3448[8];
extern const char lbl_806D3450[7];
extern const char lbl_806D3458[7];
extern const char lbl_806D3460[5];
extern const char lbl_806D3468[6];
extern const char lbl_806D3478[7];
extern const char lbl_806D3484[5];
extern const char lbl_806D348C[5];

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

    bitpack_read_field_by_name(pack, lbl_806D3448, &locale, 0);
    if (locale != isJapanese()) {
        return 0;
    }
    memset(dest, 0, 12);
    i = 0;
    cursor = dest->name;
    for (; i < 5; i++, cursor++) {
        bitpack_read_field_by_name(pack, lbl_806D3460, &name_value, i);
        *cursor = CardChar_ToSjis((u8)name_value);
    }
    if (NameCheck_CardName(dest->name) == 1) {
        DebugPrintf(lbl_80317544);
        return 0;
    }

    bitpack_read_field_by_name(pack, lbl_806D3468, &value, 0);
    dest->chara = value;
    dest->title = 0xFF;
    dest->titleParam = 0;
    bitpack_read_field_by_name(pack, lbl_806D3478, &value, 0);
    dest->volume = value;
    bitpack_read_field_by_name(pack, lbl_806D3484, &value, 0);
    dest->wins = value;
    bitpack_read_field_by_name(pack, lbl_806D348C, &value, 0);
    dest->losses = value;
    bitpack_read_field_by_name(pack, lbl_806D3450, &value, 0);
    dest->remain = value;
    bitpack_read_field_by_name(pack, lbl_806D3458, &value, 0);
    dest->update = value != 0;
    flag_value = 0;
    for (unlock_index = 0; unlock_index < 100; unlock_index++) {
        bitpack_read_field_by_name(pack, lbl_80317130, &flag_value, unlock_index);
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
extern void bitpack_write_field(void *, u32, const char *, int);
extern const signed char lbl_806D34A4[3];
extern const char lbl_806D34A8[3];
extern const char lbl_806D34AC[2];
extern const char lbl_806D3440[8];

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
    bitpack_read_field_by_name(&pack, lbl_80317108, &checksum, 0);
    bitpack_write_field(&pack, 0, lbl_80317108, 0);
    for (i = 0; i < 0x45; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, checksum, lbl_80317108, 0);
    DebugPrintf(lbl_80317558, sum &= 0xFF, checksum);
    if (sum != checksum) {
        DebugPrintf(lbl_80317574);
        return -1;
    }
    DebugPrintf(lbl_80317588);
    for (j = 0; j < 3; j++) {
        bitpack_read_field_by_name(&pack, lbl_803170FC, &signature, j);
        DebugPrintf(lbl_806D34A8, signature);
        if (lbl_806D34A4[j] != signature) return -1;
    }
    DebugPrintf(lbl_806D34AC);
    version = -1;
    bitpack_read_field_by_name(&pack, lbl_806D3440, &version, 0);
    DebugPrintf(lbl_80317594, version);
    return version;
}
}

extern "C" void *g_cardFieldsV0[220] = {
    (void *)&lbl_803170FC,
    (void *)0x8,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_80317108,
    (void *)0x8,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3440,
    (void *)0x3,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317114,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3448,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3450,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3458,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3460,
    (void *)0x8,
    (void *)0x5,
    (void *)0x0,
    (void *)&lbl_806D3468,
    (void *)0x4,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3470,
    (void *)0x8,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317124,
    (void *)0x3,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3478,
    (void *)0x3,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3480,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3484,
    (void *)0xA,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D348C,
    (void *)0xA,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317130,
    (void *)0x1,
    (void *)0x58,
    (void *)0x0,
    (void *)&lbl_80317140,
    (void *)0x8,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317150,
    (void *)0x7,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8031715C,
    (void *)0x7,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_80317168,
    (void *)0x7,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_80317174,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317184,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317194,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171A4,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171B4,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171C4,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171D4,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171E0,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171EC,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171F8,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317204,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317210,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031721C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031722C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031723C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031724C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031725C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031726C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031727C,
    (void *)0x13,
    (void *)0x6,
    (void *)0x0,
    (void *)&lbl_80317288,
    (void *)0x3,
    (void *)0x6,
    (void *)0x0,
    (void *)&lbl_80317294,
    (void *)0x1,
    (void *)0x6,
    (void *)0x0,
    (void *)&lbl_803172A0,
    (void *)0x1,
    (void *)0x6,
    (void *)0x0,
    (void *)&lbl_806D3494,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172AC,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172C0,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172D4,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172E8,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172FC,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317310,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317324,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317338,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_8031734C,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317360,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317374,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317388,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0
};
extern "C" void *g_cardFieldsV1[256] = {
    (void *)&lbl_803170FC,
    (void *)0x8,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_80317108,
    (void *)0x8,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3440,
    (void *)0x3,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3448,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_8031739C,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3450,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3458,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3460,
    (void *)0x8,
    (void *)0x5,
    (void *)0x0,
    (void *)&lbl_806D3468,
    (void *)0x4,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3470,
    (void *)0x8,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317124,
    (void *)0x3,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3478,
    (void *)0x3,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3480,
    (void *)0x2,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D3484,
    (void *)0xA,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_806D348C,
    (void *)0xA,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317130,
    (void *)0x1,
    (void *)0x64,
    (void *)0x0,
    (void *)&lbl_80317140,
    (void *)0x8,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317150,
    (void *)0x8,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8031715C,
    (void *)0x8,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_80317174,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317184,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317194,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171A4,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171B4,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171C4,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171D4,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171E0,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171EC,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803171F8,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317204,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317210,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031721C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031722C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031723C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031724C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031725C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031726C,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_8031727C,
    (void *)0x13,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317288,
    (void *)0x3,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_80317294,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803172A0,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_803173A8,
    (void *)0x1,
    (void *)0x4,
    (void *)0x0,
    (void *)&lbl_806D3494,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172AC,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172C0,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172D4,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172E8,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803172FC,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317310,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317324,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317338,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_8031734C,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317360,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317374,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317388,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803173B8,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803173C8,
    (void *)0x6,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803173E0,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_803173F4,
    (void *)0x13,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317404,
    (void *)0x3,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317414,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317424,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317434,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0,
    (void *)&lbl_80317444,
    (void *)0x1,
    (void *)0x1,
    (void *)0x0
};
/* Legacy card dispatch with native new-expression cleanup.
 * Keep usage queries as call arguments for right-to-left evaluation. */
extern "C" {
void *memcpy(void *, const void *, unsigned long);
int bitpack_get_used_bytes(void *);
int bitpack_get_used_bits(void *);
void MemoryManager_TimedFree(void *);
void SetCardVolumeFlagByte(u8);
extern PlayerData g_playerData;
extern u8 g_cardHasUra;
}
void *operator new(size_t);
void operator delete(void *);


extern "C" u8 card_unpack_legacy_dispatch(LegacyCardData *dest, const void *raw, u8 publish)
{
    u8 result;
    int version;
    Bitpack *pack;
    u8 copy[0x45];

    DebugPrintf("******** card unpack **********\n");
    if (raw == 0) {
        DebugPrintf("memory null\n");
        return 0;
    }
    result = 0;
    memcpy(copy, raw, 0x45);
    version = Card_VerifyChecksum(dest, copy);
    if (version < 0) return 0;
    memcpy(copy, raw, 0x45);
    if (version >= 0) {
      if (version == 0) {
        pack = new Bitpack(g_cardFieldsV0, 0x37, copy, 0);
        if (bitpack_get_used_bytes(pack) <= 0x45)
            result = card_unpack_v1(dest, pack, publish);
        dest->remain = 0;
        if (publish == 1) g_playerData.legacyCard = 1;
      } else if (version == 1) {
        pack = new Bitpack(g_cardFieldsV1, 0x40, copy, 0);
        if (bitpack_get_used_bytes(pack) <= 0x45)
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
    if (bitpack_get_used_bytes(pack) > 0x45) return 0;
    MemoryManager_TimedFree(pack);
    if (publish == 1 && result == 1) {
        dest->volumeFlag = 1;
        g_cardHasUra = dest->ura >= 1;
        SetCardVolumeFlagByte(dest->volumeFlag);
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
