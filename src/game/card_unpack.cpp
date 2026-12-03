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
extern const char lbl_806DA0C8[8], lbl_806DA0D0[7], lbl_806DA0D8[7];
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
