/*
 * The player card record, 0x801D43C4..0x801D5C88: card_unpack, the card
 * version check and PlayerData_LoadFromCard, card_pack, and the cup rank
 * and streak accessors. They print from one message pool (lbl_8039C718,
 * defined in PlayerData_GrantItem.c), so this file and the PlayerData
 * units after it are probably one file in the original;
 * PlayerData_AllCupsCleared3rd (GC/1.2.5n) sits between them.
 */
/* card_unpack: restores the player record from an unpacked card bitpack. */
typedef unsigned char u8;
typedef unsigned short u16;

#include "game/types/PlayerData.h"

typedef struct ItemUnlockEntry {
    int pad0;
    int unlock;
    int item;
    int pad0C[2];
} ItemUnlockEntry;

extern "C" {
extern void DebugPrintf(const char *, ...);
extern void *memset(void *, int, unsigned long);
extern void bitpack_read_field_by_name(void *, const char *, unsigned int *, int);
extern int isJapanese(void);
extern void PlayerData_Reset(void *, u8);
extern u16 CardChar_ToGlyphCode(u8);
extern u8 NameCheck_CardName(const u16 *);
extern void TitleDecode(void *, u8 *, u8 *, u8 *, u16, u8);
extern void SetKartVariant(int);
extern const char lbl_8039C718[];
extern void *g_rankLog;
extern int g_characterId;
extern u8 g_allCupsComplete[3];
extern const char lbl_806DA0C0[8], lbl_806DA0C8[8], lbl_806DA0D0[7], lbl_806DA0D8[7];
extern const char lbl_806DA0E0[5], lbl_806DA0E8[6], lbl_806DA0F0[7], lbl_806DA0F8[5];
extern const char lbl_806DA100[5], lbl_806DA108[8];
}

static inline u8 RankReached(PlayerData *p, int cc, int cup, int round) {
    int need;
    if (cc < 0 || cc > 2) {
        return 0;
    }
    if (cup < 1 || cup >= 17) {
        return 0;
    }
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    need = (u8)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (p->cupRank[cc][cup] >= need) {
        return 1;
    }
    return 0;
}

static inline u8 AllCupsCleared(PlayerData *p, int cc) {
    u8 ok = 1;
    for (int cup = 1; cup < 9; cup++) {
        if (cup == 6) {
            continue;
        }
        if (!RankReached(p, cc, cup, 3)) {
            ok = 0;
            break;
        }
    }
    return ok;
}

extern "C" u8 card_unpack(PlayerData *self, void *pack, u8 publish) {
    const char *messages = lbl_8039C718;
    unsigned int country;
    unsigned int ch;
    unsigned int value;
    unsigned int title;
    unsigned int titleParam;
    unsigned int titleParam2;
    unsigned int rank;
    unsigned int stat14;
    unsigned int stat18;
    unsigned int stat19;
    unsigned int stat1A;
    unsigned int stat1C;
    unsigned int stat20;
    unsigned int stat24;
    unsigned int flag;
    unsigned int getItem;
    unsigned int itemPack;
    unsigned int missGp;
    unsigned int playCount;
    unsigned int clear;

    country = 0;
    bitpack_read_field_by_name(pack, lbl_806DA0C8, &country, 0);
    if (country != isJapanese()) {
        return 0;
    }
    PlayerData_Reset(self, 0);
    memset(self, 0, 12);
    for (int i = 0; i < 5; i++) {
        bitpack_read_field_by_name(pack, lbl_806DA0E0, &ch, i);
        self->name[i] = CardChar_ToGlyphCode((u8)ch);
    }
    if (NameCheck_CardName(self->name) == 1) {
        DebugPrintf(messages + 0x1950);
        return 0;
    }
    bitpack_read_field_by_name(pack, messages + 0x12B0, &value, 0);
    self->variant = value;
    bitpack_read_field_by_name(pack, messages + 0x12C0, &value, 0);
    self->kartVariant = value;
    bitpack_read_field_by_name(pack, lbl_806DA0E8, &title, 0);
    bitpack_read_field_by_name(pack, messages + 0x12D0, &titleParam, 0);
    bitpack_read_field_by_name(pack, messages + 0x1608, &titleParam2, 0);
    u8 param = titleParam | ((titleParam2 & 1) << 3);
    TitleDecode(g_rankLog == 0 ? 0 : g_rankLog, &self->title, &self->titleParam, &self->titleName, (u16)title,
                param);
    bitpack_read_field_by_name(pack, messages + 0x12EC, &value, 0);
    self->lastGetItem = value;
    bitpack_read_field_by_name(pack, messages + 0x12FC, &value, 0);
    self->coinMilage = (u16)value;
    bitpack_read_field_by_name(pack, messages + 0x1688, &value, 0);
    self->streak = value;
    bitpack_read_field_by_name(pack, lbl_806DA0F0, &value, 0);
    self->volume = value;
    bitpack_read_field_by_name(pack, lbl_806DA0F8, &value, 0);
    self->wins = value;
    bitpack_read_field_by_name(pack, lbl_806DA100, &value, 0);
    self->losses = value;
    bitpack_read_field_by_name(pack, lbl_806DA0D0, &value, 0);
    self->playsLeft = value;
    bitpack_read_field_by_name(pack, lbl_806DA0D8, &value, 0);
    self->update = value != 0;
    bitpack_read_field_by_name(pack, messages + 0x12A4, &value, 0);
    self->camera = value != 0;
    bitpack_read_field_by_name(pack, messages + 0x167C, &value, 0);
    self->live = value != 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            bitpack_read_field_by_name(pack, ((const char *const (*)[8])(messages + 0x18F0))[i][j], &rank, 0);
            self->cupRank[i][j] = rank & 0xF;
        }
    }
    bitpack_read_field_by_name(pack, messages + 0x15C8, &stat14, 0);
    bitpack_read_field_by_name(pack, messages + 0x15D8, &stat18, 0);
    bitpack_read_field_by_name(pack, messages + 0x15E8, &stat19, 0);
    bitpack_read_field_by_name(pack, messages + 0x15F8, &stat1A, 0);
    bitpack_read_field_by_name(pack, messages + 0x1618, &stat1C, 0);
    bitpack_read_field_by_name(pack, messages + 0x1628, &stat20, 0);
    bitpack_read_field_by_name(pack, messages + 0x1638, &stat24, 0);
    self->raceTime = stat14;
    self->cup = stat18;
    self->longRound = stat19 != 0;
    self->reverse = stat1A != 0;
    self->ccClass = stat1C;
    self->character = stat20;
    self->kart = stat24;
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_read_field_by_name(pack, ((const char *const *)(messages + 0x170C))[i], &flag, j);
            self->completed[1][i][j] = flag & 1;
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_read_field_by_name(pack, ((const char *const *)(messages + 0x172C))[i], &flag, j);
            self->visited[1][i][j] = flag & 1;
        }
    }
    getItem = 0;
    for (int i = 0; i < 0x69; i++) {
        bitpack_read_field_by_name(pack, messages + 0x12DC, &getItem, i);
        self->extraFlags[i] = getItem != 0;
    }
    for (int i = 0; i < 0x78; i++) {
        const ItemUnlockEntry *e = &((const ItemUnlockEntry *)(messages + 0x848))[i];
        if (e->item >= 0 && self->extraFlags[e->item] == 1 && e->unlock >= 0) {
            self->unlockFlags[e->unlock] = 1;
        }
    }
    itemPack = 0;
    for (int i = 0; i < 3; i++) {
        bitpack_read_field_by_name(pack, messages + 0x130C, &itemPack, i);
        self->selected[i] = itemPack;
    }
    bitpack_read_field_by_name(pack, lbl_806DA108, &missGp, 0);
    self->missGp = missGp != 0;
    bitpack_read_field_by_name(pack, messages + 0x15B8, &playCount, 0);
    self->playCount = playCount;
    bitpack_read_field_by_name(pack, messages + 0x1648, &clear, 0);
    self->lastClearCupClass = clear;
    bitpack_read_field_by_name(pack, messages + 0x1664, &clear, 0);
    self->lastClearCupUra = clear != 0;
    if (publish == 1) {
        g_characterId = self->variant;
        int variant = 2;
        if (self->kartVariant == 0) {
            variant = 0;
        }
        SetKartVariant(variant);
        if (AllCupsCleared(self, 0) == 1) {
            g_allCupsComplete[0] = 1;
        }
        if (AllCupsCleared(self, 1) == 1) {
            g_allCupsComplete[1] = 1;
        }
        if (AllCupsCleared(self, 2) == 1) {
            g_allCupsComplete[2] = 1;
        }
    }
    return 1;
}

/* ---- PlayerData_LoadFromCard.cpp ---- */
#pragma push
#pragma use_lmw_stmw off
/* ---- PlayerData_ReadCardVersion.cpp ---- */
#include "game/types/size_t.h"
typedef unsigned char u8;
#include "game/types/Bitpack.h"
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
extern "C" {
void bitpack_read_field_by_name(void *, const char *, unsigned int *, int);
void bitpack_write_field(void *, unsigned int, const char *, int);
void DebugPrintf(const char *, ...);
extern const char lbl_8039C718[];
extern u8 g_cardVersionBitFields[];
extern signed char lbl_806DA110[4];
extern const char lbl_806DA114[4], lbl_806DA118[4];
}
/* fakematch: keep the frontend's 16-byte checksum groups and the scalar
 * remainder, as in Card_VerifyChecksum.
 * natural: sum the 0x45 bytes in one loop. */
#pragma push
#pragma ppc_unroll_factor_limit 1
#pragma opt_unroll_count 16
extern "C" int PlayerData_ReadCardVersion(void *self, u8 *raw) {
    const char *const messages = lbl_8039C718;
    Bitpack pack;
    unsigned int checksum;
    unsigned int value;
    int version;
    unsigned int sum;
    int j;
    int i;
    const signed char *expected;
    bitpack_init(&pack, (struct BitpackEntry *)g_cardVersionBitFields, 3, raw, 0);
    checksum = 0;
    sum = 0;
    bitpack_read_field_by_name(&pack, messages + 0x1298, &checksum, 0);
    bitpack_write_field(&pack, 0, messages + 0x1298, 0);
    for (i = 0; i < (0x45 & ~15); i += 16) {
        int k;
        for (k = 0; k < 16; k++) {
            sum += *raw++;
        }
    }
    for (; i < 0x45; ++i) {
        sum += *raw++;
    }
    bitpack_write_field(&pack, checksum, messages + 0x1298, 0);
    DebugPrintf(messages + 0x1964, sum &= 0xFF, checksum);
    if (sum != checksum) {
        DebugPrintf(messages + 0x1980);
        return -1;
    }
    DebugPrintf(messages + 0x1994);
    j = 0;
    expected = lbl_806DA110;
    for (; j < 3; j++, expected++) {
        bitpack_read_field_by_name(&pack, messages + 0x128C, &value, j);
        DebugPrintf(lbl_806DA114, value);
        if ((unsigned int)*expected != value) return -1;
    }
    DebugPrintf(lbl_806DA118);
    version = -1;
    bitpack_read_field_by_name(&pack, lbl_806DA0C0, (unsigned int *)&version, 0);
    DebugPrintf(messages + 0x19A0, version);
    return version;
}
#pragma pop

/* ---- PlayerData_LoadFromCard.cpp ---- */
#pragma push
#pragma use_lmw_stmw on
extern "C" {
void DebugPrintf(const char *, ...);
void *memcpy(void *, const void *, unsigned long);
int PlayerData_ReadCardVersion(void *, u8 *);
int bitpack_get_used_bytes(void *);
int bitpack_get_used_bits(void *);
u8 card_unpack(PlayerData *, void *, u8);
void CardData_InitDefaults(LegacyCardData *, int);
u8 card_unpack_legacy_dispatch(LegacyCardData *, const void *, u8);
u8 PlayerData_FromLegacyCard(PlayerData *, LegacyCardData *);
void MemoryManager_TimedFree(void *);
void SetCardVolumeFlagByte(u8);
extern u8 g_cardFieldLayout[];
extern u8 g_cardHasUra;
}
void *operator new(size_t);
void operator delete(void *);
extern "C" u8 PlayerData_LoadFromCard(PlayerData *self, const void *raw, u8 publish) {
    const char *messages = lbl_8039C718;
    u8 result;
    int version;
    Bitpack *pack;
    u8 copy[0x45];
    LegacyCardData legacy;
    DebugPrintf(messages + 0x19AC);
    if (!raw) { DebugPrintf(messages + 0x19D0); return 0; }
    result = 0;
    memcpy(copy, raw, 0x45);
    version = PlayerData_ReadCardVersion(self, copy);
    if (version < 0) return 0;
    self->cardState = version;
    pack = 0;
    memcpy(copy, raw, 0x45);
    if (self->cardState >= 0) {
        if (self->cardState == 2) {
            pack = new Bitpack(g_cardFieldLayout, 0x49, copy, 0);
            if (bitpack_get_used_bytes(pack) <= 0x45) result = card_unpack(self, pack, publish);
        } else if (self->cardState == 1 || self->cardState == 0) {
            CardData_InitDefaults(&legacy, 1);
            result = card_unpack_legacy_dispatch(&legacy, raw, 0);
            if (result == 0) DebugPrintf(messages + 0x19E0);
            if (result == 1) result = PlayerData_FromLegacyCard(self, &legacy);
            if (result == 0) DebugPrintf(messages + 0x19FC);
            DebugPrintf(messages + 0x1A14);
        } else { DebugPrintf(messages + 0x1A20); return 0; }
    } else { DebugPrintf(messages + 0x1A20); return 0; }
    if (pack) {
        DebugPrintf(messages + 0x1A30, bitpack_get_used_bytes(pack),
                    bitpack_get_used_bits(pack), 0x228 - bitpack_get_used_bits(pack));
        if (bitpack_get_used_bytes(pack) > 0x45) return 0;
        MemoryManager_TimedFree(pack);
    }
    if (publish == 1 && result == 1) {
        self->volumeFlag = 1;
        g_cardHasUra = 1;
        SetCardVolumeFlagByte(self->volumeFlag);
    }
    return result;
}
#pragma pop
#pragma pop

/* ---- card_pack.cpp ---- */
/* card_pack: packs the player record into the 0x45-byte card image.
 * The flag tables are written masked to 2 bits ((x == 1) & 3), which is what
 * emits the target's extrwi 2,25. */
typedef unsigned char u8;
typedef unsigned short u16;

#include "game/types/PlayerData.h"

#include "game/types/Bitpack.h"

extern "C" {
extern void DebugPrintf(const char *, ...);
extern void *memset(void *, int, unsigned long);
extern void *memcpy(void *, const void *, unsigned long);
extern int bitpack_get_used_bits(void *);
extern int bitpack_get_used_bytes(void *);
extern void bitpack_write_field(void *, unsigned int, const char *, int);
extern unsigned short wchar_to_card_char(const unsigned short *);
extern void calc_title_params(void *, u16 *, u8 *, u8, u8, u8);
extern const char lbl_8039C718[];
extern u8 g_cardFieldLayout[];
extern void *g_rankLog;
extern int g_ccClass;
extern const char lbl_806DA0E0[5], lbl_806DA0E8[6], lbl_806DA0F0[7], lbl_806DA0F8[5];
extern const char lbl_806DA100[5], lbl_806DA108[8];
}

static inline u8 CupCleared(PlayerData *p, int cc, int cup, int round) {
    int need;
    if (cc < 0 || cc > 2) {
        return 0;
    }
    if (cup < 1 || cup >= 17) {
        return 0;
    }
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    need = (u8)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (p->cupRank[cc][cup] >= need) {
        return 1;
    }
    return 0;
}

extern "C" int card_pack(PlayerData *self, u8 *out) {
    const char *messages = lbl_8039C718;
    Bitpack pack;
    u8 buf[0x45];
    u16 title;
    u8 title2;
    int sum;
    u8 *p;
    int chara;

    DebugPrintf(messages + 0x1A60);
    if (out == 0) {
        return 0;
    }
    memset(buf, 0, 0x45);
    bitpack_init(&pack, (BitpackEntry *)g_cardFieldLayout, 0x49, buf, 1);
    DebugPrintf(messages + 0x1A80, bitpack_get_used_bytes(&pack), bitpack_get_used_bits(&pack));
    if (bitpack_get_used_bytes(&pack) > 0x45) {
        DebugPrintf(messages + 0x1AA0, bitpack_get_used_bytes(&pack));
        return 0;
    }
    for (int i = 0; i < 5; i++) {
        bitpack_write_field(&pack, (u8)wchar_to_card_char(&self->name[i]), lbl_806DA0E0, i);
    }
    bitpack_write_field(&pack, self->country, lbl_806DA0C8, 0);
    bitpack_write_field(&pack, self->camera == 1 ? 1 : 0, messages + 0x12A4, 0);
    bitpack_write_field(&pack, self->live == 1 ? 1 : 0, messages + 0x167C, 0);
    bitpack_write_field(&pack, self->playsLeft, lbl_806DA0D0, 0);
    bitpack_write_field(&pack, self->update == 1 ? 1 : 0, lbl_806DA0D8, 0);
    chara = (u8)self->variant;
    chara = (signed char)chara;
    if (chara >= 13) {
        chara = 0;
    }
    bitpack_write_field(&pack, chara, messages + 0x12B0, 0);
    bitpack_write_field(&pack, self->kartVariant & 1, messages + 0x12C0, 0);
    title = 0;
    title2 = 0;
    calc_title_params(g_rankLog == 0 ? 0 : g_rankLog, &title, &title2, self->title, self->titleParam,
                      self->titleName);
    bitpack_write_field(&pack, title & 0x3FF, lbl_806DA0E8, 0);
    bitpack_write_field(&pack, title2 & 7, messages + 0x12D0, 0);
    bitpack_write_field(&pack, (title2 >> 3) & 1, messages + 0x1608, 0);
    bitpack_write_field(&pack, self->volume, lbl_806DA0F0, 0);
    bitpack_write_field(&pack, self->wins, lbl_806DA0F8, 0);
    bitpack_write_field(&pack, self->losses, lbl_806DA100, 0);
    for (int i = 0; i < 0x69; i++) {
        bitpack_write_field(&pack, self->extraFlags[i] == 1 ? 1 : 0, messages + 0x12DC, i);
    }
    bitpack_write_field(&pack, self->lastGetItem, messages + 0x12EC, 0);
    bitpack_write_field(&pack, self->coinMilage, messages + 0x12FC, 0);
    bitpack_write_field(&pack, self->streak, messages + 0x1688, 0);
    for (int i = 0; i < 3; i++) {
        bitpack_write_field(&pack, self->selected[i], messages + 0x130C, i);
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            bitpack_write_field(&pack, self->cupRank[i][j] & 0xF,
                                ((const char *const (*)[8])(messages + 0x18F0))[i][j], 0);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_write_field(&pack, (self->completed[1][i][j] == 1) & 3, ((const char *const *)(messages + 0x170C))[i], j);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_write_field(&pack, (self->visited[1][i][j] == 1) & 3, ((const char *const *)(messages + 0x172C))[i], j);
        }
    }
    bitpack_write_field(&pack, self->missGp, lbl_806DA108, 0);
    bitpack_write_field(&pack, self->playCount, messages + 0x15B8, 0);
    bitpack_write_field(&pack, self->raceTime, messages + 0x15C8, 0);
    bitpack_write_field(&pack, self->cup, messages + 0x15D8, 0);
    bitpack_write_field(&pack, self->longRound, messages + 0x15E8, 0);
    bitpack_write_field(&pack, self->reverse == 1 ? 1 : 0, messages + 0x15F8, 0);
    bitpack_write_field(&pack, self->ccClass, messages + 0x1618, 0);
    bitpack_write_field(&pack, self->character, messages + 0x1628, 0);
    bitpack_write_field(&pack, self->kart, messages + 0x1638, 0);
    int count = 0;
    for (int cup = 1; cup < 8; cup++) {
        if (CupCleared(self, g_ccClass, cup, 0) == 1) {
            count++;
        }
    }
    if (count > 0) {
        bitpack_write_field(&pack, self->lastClearCupClass, messages + 0x1648, 0);
        bitpack_write_field(&pack, self->lastClearCupUra != 0, messages + 0x1664, 0);
    }
    for (int i = 0; i < 3; i++) {
        bitpack_write_field(&pack, lbl_806DA110[i], messages + 0x128C, i);
    }
    if (self->special == 0) {
        bitpack_write_field(&pack, 2, lbl_806DA0C0, 0);
    } else {
        bitpack_write_field(&pack, 0, lbl_806DA0C0, 0);
    }
    self->special = 0;
    bitpack_write_field(&pack, 0, messages + 0x1298, 0);
    sum = 0;
    p = buf;
    for (int i = 0; i < 0x45; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, sum & 0xFF, messages + 0x1298, 0);
    memcpy(out, buf, 0x45);
}

/* ---- PlayerData_CupRank.c ---- */
#pragma push
#pragma exceptions off
#pragma use_lmw_stmw off
extern "C" {
#include "game/types/PlayerData.h"

extern int g_roundIndex;
extern int g_ccClass;
extern int g_cupId;

int PlayerData_GetStreak(PlayerData *p) {
    return p->streak;
}

void PlayerData_IncStreak(PlayerData *p) {
    if (++p->streak > 31) {
        p->streak = 31;
    }
}



int PlayerData_GetCupRank(PlayerData *p, int cc, int cup) {
    if (cc < 0 || cc > 2) {
        return 0;
    }
    if (cup < 1 || cup >= 17) {
        return 0;
    }
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    return p->cupRank[cc][cup];
}


int PlayerData_IsCupCleared150(PlayerData *p, int cup, int flag) {
    int round = 7;
    int need;
    if (flag == 0) {
        round = 3;
    }
    if (cup < 1 || cup >= 17) {
        return 0;
    }
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    need = (unsigned char)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (p->cupRank[2][cup] >= need) {
        return 1;
    }
    return 0;
}

int PlayerData_IsCurrentCupStageCleared(PlayerData *p) {
    int need;
    int cc;
    int cup;
    int round = 3;
    if (g_roundIndex >= 4) {
        round = 7;
    }
    cc = g_ccClass;
    cup = g_cupId;
    if (cc < 0 || cc > 2) {
        return 0;
    }
    if (cup < 1 || cup >= 17) {
        return 0;
    }
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    need = (unsigned char)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (p->cupRank[cc][cup] >= need) {
        return 1;
    }
    return 0;
}

int RoundIsUnlocked(PlayerData *p, int round) {
    int need;
    int cc = g_ccClass;
    int cup = g_cupId;
    if (cc < 0 || cc > 2) {
        return 0;
    }
    if (cup < 1 || cup >= 17) {
        return 0;
    }
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    need = (unsigned char)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (p->cupRank[cc][cup] >= need) {
        return 1;
    }
    return 0;
}

/* The same test as RankReached with an int result; one copy for both
 * changes the code of one caller. */
static inline int RankReachedInt(PlayerData *p, int cc, int cup, int round) {
    int need;
    if (cc < 0 || cc > 2) {
        return 0;
    }
    if (cup < 1 || cup >= 17) {
        return 0;
    }
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    need = (unsigned char)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (p->cupRank[cc][cup] >= need) {
        return 1;
    }
    return 0;
}

int PlayerData_HasReachedRound(PlayerData *p, int cc, int cup, int round) {
    return RankReachedInt(p, cc, cup, round);
}

int RoundCupIsCompleted(PlayerData *p, int cc, int cup, int flag) {
    if (cc < 0 || cc > 2) {
        return 0;
    }
    if (cup < 1 || cup >= 17) {
        return 0;
    }
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    if (p->cupRank[cc][cup] >= (flag == 0 ? 5 : 10)) {
        return 1;
    }
    return 0;
}
}
#pragma pop
