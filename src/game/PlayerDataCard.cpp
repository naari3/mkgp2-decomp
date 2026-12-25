/*
 * The player card record, 0x801D43C4..0x801D5C88: card_unpack, the card
 * version check and PlayerData_LoadFromCard, card_pack, and the cup rank
 * and streak accessors. They print from one message pool (PlayerData_GrantItem_rodata_8039C718,
 * defined in PlayerData::GrantItem.c), so this file and the PlayerData
 * units after it are probably one file in the original;
 * PlayerData_AllCupsCleared3rd (GC/1.2.5n) sits between them.
 */
/* card_unpack: restores the player record from an unpacked card bitpack. */
typedef unsigned char u8;
typedef unsigned short u16;

#include "game/types/PlayerData.h"
#include "game/CardTrack.h"
#include "game/GameIds.h"

typedef struct ItemUnlockEntry {
    int pad0;
    int unlock;
    int item;
    int pad0C[2];
} ItemUnlockEntry;

#include "game/TextRenderer_Draw.h"
extern "C" {
#include "game/Debug.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern void *memset(void *, int, unsigned long);
extern void bitpack_read_field_by_name(void *, const char *, unsigned int *, int);
#include "game/BootDispatcher.h"
extern void TitleDecode(void *, u8 *, u8 *, u8 *, u16, u8);
extern const char PlayerData_GrantItem_rodata_8039C718[];
class clRankLog;
#include "game/singleton/RankLog.h"
#include "game/clGame.h"
extern const char g_cardTagVersion[8], g_cardTagCountry[8], g_cardTagRemain[7], g_cardTagUpdate[7];
extern const char g_cardTagName[5], g_cardTagTitle[6], g_cardTagVolume[7], g_cardTagWins[5];
extern const char g_cardTagLose[5], g_cardTagMissGp[8];
}

static inline u8 RankReached(PlayerData *p, int cc, int cup, int round) {
    int need;
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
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
    for (int cup = CUP_MR; cup <= CUP_DN; cup++) {
        if (cup == CUP_RB) {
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
    const char *messages = PlayerData_GrantItem_rodata_8039C718;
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
    bitpack_read_field_by_name(pack, g_cardTagCountry, &country, 0);
    if (country != isJapanese()) {
        return 0;
    }
    self->Reset(0);
    memset(self, 0, 12);
    for (int i = 0; i < 5; i++) {
        bitpack_read_field_by_name(pack, g_cardTagName, &ch, i);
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
    bitpack_read_field_by_name(pack, g_cardTagTitle, &title, 0);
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
    bitpack_read_field_by_name(pack, g_cardTagVolume, &value, 0);
    self->volume = value;
    bitpack_read_field_by_name(pack, g_cardTagWins, &value, 0);
    self->wins = value;
    bitpack_read_field_by_name(pack, g_cardTagLose, &value, 0);
    self->losses = value;
    bitpack_read_field_by_name(pack, g_cardTagRemain, &value, 0);
    self->playsLeft = value;
    bitpack_read_field_by_name(pack, g_cardTagUpdate, &value, 0);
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
    for (int i = 0; i < PLAYERDATA_EXTRA_COUNT; i++) {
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
    bitpack_read_field_by_name(pack, g_cardTagMissGp, &missGp, 0);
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
        if (AllCupsCleared(self, CCCLASS_50) == 1) {
            g_allCupsComplete[CCCLASS_50] = 1;
        }
        if (AllCupsCleared(self, CCCLASS_100) == 1) {
            g_allCupsComplete[CCCLASS_100] = 1;
        }
        if (AllCupsCleared(self, CCCLASS_150) == 1) {
            g_allCupsComplete[CCCLASS_150] = 1;
        }
    }
    return 1;
}

/* ---- PlayerData_LoadFromCard.cpp ---- */
/* ---- PlayerData_ReadCardVersion.cpp ---- */
#include "game/types/size_t.h"
typedef unsigned char u8;
#include "game/types/Bitpack.h"
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
extern "C" {
#include "util/bitpack.h"
extern BitpackEntry g_cardVersionBitFields[];
extern signed char g_cardAppCode[4];
extern const char g_cardAppCodeCharFormat[4], g_cardAppCodeEnd[4];
}
extern "C" int PlayerData_ReadCardVersion(void *self, u8 *raw) {
    const char *const messages = PlayerData_GrantItem_rodata_8039C718;
    Bitpack pack;
    unsigned int checksum;
    unsigned int value;
    int version;
    unsigned int sum;
    int j;
    int i;
    u8 *p;
    bitpack_init(&pack, g_cardVersionBitFields, 3, raw, 0);
    p = raw;
    checksum = 0;
    sum = 0;
    bitpack_read_field_by_name(&pack, messages + 0x1298, &checksum, 0);
    bitpack_write_field(&pack, 0, messages + 0x1298, 0);
    for (i = 0; i < CARD_TRACK_BYTES; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, checksum, messages + 0x1298, 0);
    DebugPrintf(messages + 0x1964, sum &= 0xFF, checksum);
    if (sum != checksum) {
        DebugPrintf(messages + 0x1980);
        return -1;
    }
    DebugPrintf(messages + 0x1994);
    for (j = 0; j < 3; j++) {
        bitpack_read_field_by_name(&pack, messages + 0x128C, &value, j);
        DebugPrintf(g_cardAppCodeCharFormat, value);
        if ((unsigned int)g_cardAppCode[j] != value) return -1;
    }
    DebugPrintf(g_cardAppCodeEnd);
    version = -1;
    bitpack_read_field_by_name(&pack, g_cardTagVersion, (unsigned int *)&version, 0);
    DebugPrintf(messages + 0x19A0, version);
    return version;
}

/* ---- PlayerData_LoadFromCard.cpp ---- */
extern "C" {
void *memcpy(void *, const void *, unsigned long);
int PlayerData_ReadCardVersion(void *, u8 *);
u8 card_unpack(PlayerData *, void *, u8);
#include "game/CardSaveData_Parser.h"

#include "game/MemoryManager_Alloc.h"
extern BitpackEntry g_cardFieldLayout[];
}
/* SDK and C library prototypes; see the note above */
void *operator new(size_t);
void operator delete(void *);
extern "C" u8 PlayerData_LoadFromCard(PlayerData *self, const void *raw, u8 publish) {
    const char *messages = PlayerData_GrantItem_rodata_8039C718;
    u8 result;
    int version;
    Bitpack *pack;
    u8 copy[CARD_TRACK_BYTES];
    LegacyCardData legacy;
    DebugPrintf(messages + 0x19AC);
    if (!raw) { DebugPrintf(messages + 0x19D0); return 0; }
    result = 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    version = PlayerData_ReadCardVersion(self, copy);
    if (version < 0) return 0;
    self->cardState = version;
    pack = 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    if (self->cardState >= 0) {
        if (self->cardState == CARDVER_CURRENT) {
            pack = new Bitpack(g_cardFieldLayout, 0x49, copy, 0);
            if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES) result = card_unpack(self, pack, publish);
        } else if (self->cardState == CARDVER_LEGACY_1 || self->cardState == CARDVER_LEGACY_0) {
            CardData_InitDefaults(&legacy, 1);
            result = card_unpack_legacy_dispatch(&legacy, raw, 0);
            if (result == 0) DebugPrintf(messages + 0x19E0);
            if (result == 1) result = self->FromLegacyCard(&legacy);
            if (result == 0) DebugPrintf(messages + 0x19FC);
            DebugPrintf(messages + 0x1A14);
        } else { DebugPrintf(messages + 0x1A20); return 0; }
    } else { DebugPrintf(messages + 0x1A20); return 0; }
    if (pack) {
        DebugPrintf(messages + 0x1A30, bitpack_get_used_bytes(pack),
                    bitpack_get_used_bits(pack), 0x228 - bitpack_get_used_bits(pack));
        if (bitpack_get_used_bytes(pack) > CARD_TRACK_BYTES) return 0;
        MemoryManager_TimedFree(pack);
    }
    if (publish == 1 && result == 1) {
        self->volumeFlag = 1;
        g_cardHasUra = 1;
        SetCardUse(self->volumeFlag);
    }
    return result;
}

/* ---- card_pack.cpp ---- */
/* card_pack: packs the player record into the 0x45-byte card image.
 * The flag tables are written masked to 2 bits ((x == 1) & 3), which is what
 * emits the target's extrwi 2,25. */
typedef unsigned char u8;
typedef unsigned short u16;

#include "game/types/PlayerData.h"

#include "game/types/Bitpack.h"

extern "C" {
extern void calc_title_params(void *, u16 *, u8 *, u8, u8, u8);
}

static inline u8 CupCleared(PlayerData *p, int cc, int cup, int round) {
    int need;
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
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
    const char *messages = PlayerData_GrantItem_rodata_8039C718;
    Bitpack pack;
    u8 buf[CARD_TRACK_BYTES];
    u16 title;
    u8 title2;
    int sum;
    u8 *p;
    int chara;

    DebugPrintf(messages + 0x1A60);
    if (out == 0) {
        return 0;
    }
    memset(buf, 0, CARD_TRACK_BYTES);
    bitpack_init(&pack, g_cardFieldLayout, 0x49, buf, 1);
    DebugPrintf(messages + 0x1A80, bitpack_get_used_bytes(&pack), bitpack_get_used_bits(&pack));
    if (bitpack_get_used_bytes(&pack) > CARD_TRACK_BYTES) {
        DebugPrintf(messages + 0x1AA0, bitpack_get_used_bytes(&pack));
        return 0;
    }
    for (int i = 0; i < 5; i++) {
        bitpack_write_field(&pack, (u8)wchar_to_card_char(&self->name[i]), g_cardTagName, i);
    }
    bitpack_write_field(&pack, self->country, g_cardTagCountry, 0);
    bitpack_write_field(&pack, self->camera == 1 ? 1 : 0, messages + 0x12A4, 0);
    bitpack_write_field(&pack, self->live == 1 ? 1 : 0, messages + 0x167C, 0);
    bitpack_write_field(&pack, self->playsLeft, g_cardTagRemain, 0);
    bitpack_write_field(&pack, self->update == 1 ? 1 : 0, g_cardTagUpdate, 0);
    chara = (u8)self->variant;
    chara = (signed char)chara;
    if (chara >= CHARA_COUNT) {
        chara = 0;
    }
    bitpack_write_field(&pack, chara, messages + 0x12B0, 0);
    bitpack_write_field(&pack, self->kartVariant & 1, messages + 0x12C0, 0);
    title = 0;
    title2 = 0;
    calc_title_params(g_rankLog == 0 ? 0 : g_rankLog, &title, &title2, self->title, self->titleParam,
                      self->titleName);
    bitpack_write_field(&pack, title & 0x3FF, g_cardTagTitle, 0);
    bitpack_write_field(&pack, title2 & 7, messages + 0x12D0, 0);
    bitpack_write_field(&pack, (title2 >> 3) & 1, messages + 0x1608, 0);
    bitpack_write_field(&pack, self->volume, g_cardTagVolume, 0);
    bitpack_write_field(&pack, self->wins, g_cardTagWins, 0);
    bitpack_write_field(&pack, self->losses, g_cardTagLose, 0);
    for (int i = 0; i < PLAYERDATA_EXTRA_COUNT; i++) {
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
    bitpack_write_field(&pack, self->missGp, g_cardTagMissGp, 0);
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
        bitpack_write_field(&pack, g_cardAppCode[i], messages + 0x128C, i);
    }
    if (self->special == 0) {
        bitpack_write_field(&pack, 2, g_cardTagVersion, 0);
    } else {
        bitpack_write_field(&pack, 0, g_cardTagVersion, 0);
    }
    self->special = 0;
    bitpack_write_field(&pack, 0, messages + 0x1298, 0);
    sum = 0;
    p = buf;
    for (int i = 0; i < CARD_TRACK_BYTES; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, sum & 0xFF, messages + 0x1298, 0);
    memcpy(out, buf, CARD_TRACK_BYTES);
}

/* ---- PlayerData_CupRank.c ---- */
extern "C" {
#include "game/types/PlayerData.h"


int PlayerData_GetStreak(PlayerData *p) {
    return p->streak;
}

void PlayerData::IncStreak() {
    if (++this->streak > 31) {
        this->streak = 31;
    }
}


int PlayerData::GetCupRank(int cc, int cup) {
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
    }
    return this->cupRank[cc][cup];
}


unsigned char PlayerData::IsCupCleared150(int cup, int ura) {
    int round = 7;
    int need;
    if (ura == 0) {
        round = 3;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
    }
    need = (unsigned char)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (this->cupRank[CCCLASS_150][cup] >= need) {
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
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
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
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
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
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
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

/* ura: the reverse (URA) side of the cup, rounds 4-7. */
int RoundCupIsCompleted(PlayerData *p, int cc, int cup, int ura) {
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
    }
    if (p->cupRank[cc][cup] >= (ura == 0 ? CUPRANK_CLEARED : CUPRANK_URA_CLEARED)) {
        return 1;
    }
    return 0;
}
}
