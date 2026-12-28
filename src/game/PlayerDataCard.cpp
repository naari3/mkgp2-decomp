/*
 * The player card record, 0x801D43C4..0x801D5C88: card_unpack, the card
 * version check and PlayerData_LoadFromCard, card_pack, and the cup rank
 * and streak accessors. They print from card2.cpp's constant pool
 * (cardPool), so this file and card2.cpp are
 * probably one file in the original; PlayerData_AllCupsCleared3rd
 * (GC/1.2.5n) sits between them.
 */

#include "game/types/PlayerData.h"
#include "game/PlayerDataCard.h"
#include "game/CardTrack.h"
#include "game/GameIds.h"

#include "game/types/UnlockGrant.h"

#include "game/TextRenderer_Draw.h"
extern "C" {
#include "game/Debug.h"
#include "game/types/mem_fns.h"
#include "game/CardSaveParserPrivate.h"
#include "game/BootDispatcher.h"
#include "game/ItemRes_LookupDatPathByKey.h"
/* The base of card2.cpp's constant pool (defined there as float[255]):
   the card code reads the message strings that follow it by byte offset.
   Each offset carries the string it points at in a comment ("table:" for a
   table of string pointers, with its first entry). */
extern const char cardPool[];
class clRankLog;
#include "game/types/teSingleton.h"
#include "game/clGame.h"
#include "game/CardFieldTags.h"
}

static inline unsigned char AllCupsCleared(PlayerData *p, int cc) {
    unsigned char ok = 1;
    for (int cup = CUP_MR; cup <= CUP_DN; cup++) {
        if (cup == CUP_RB) {
            continue;
        }
        if (!PlayerData_HasReachedRound(p, cc, cup, 3)) {
            ok = 0;
            break;
        }
    }
    return ok;
}

#include "game/types/size_t.h"
#include "game/types/Bitpack.h"
#include "game/types/LegacyCardData.h"
extern "C" {
#include "util/bitpack.h"
#include "game/PlayerData.h"
}

extern "C" {
int PlayerData_ReadCardVersion(void *self, unsigned char *raw);
unsigned char card_unpack(PlayerData *self, void *pack, unsigned char publish);
#include "game/CardSaveData_Parser.h"

#include "game/types/operator_new.h"
}
#include "game/types/operator_new.h"

/* The functions, written last first: with -inline deferred the compiler
 * emits them in reverse order, and inlines the ones defined further down
 * (PlayerData_HasReachedRound into card_unpack and card_pack).
 * RoundIsUnlocked and PlayerData_IsCurrentCupStageCleared keep the test
 * written out: as calls of PlayerData_HasReachedRound, their registers
 * come out in another order. */

extern "C" {
/* ura: the reverse (URA) side of the cup, rounds 4-7. */
unsigned char RoundCupIsCompleted(PlayerData *p, int cc, int cup, int ura) {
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

extern "C" {
unsigned char PlayerData_HasReachedRound(PlayerData *p, int cc, int cup, int round) {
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

}

extern "C" {
unsigned char RoundIsUnlocked(PlayerData *p, int round) {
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

}

extern "C" {
unsigned char PlayerData_IsCurrentCupStageCleared(PlayerData *p) {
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

}

extern "C" {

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
}

extern "C" {

/* The cup's rank in class cc (a challenge CupId counts as its cup); 0 for
 * a class or cup out of range. */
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
}

extern "C" {
void PlayerData::IncStreak() {
    if (++this->streak > 31) {
        this->streak = 31;
    }
}

}

extern "C" {

int PlayerData_GetStreak(PlayerData *p) {
    return p->streak;
}
}

/* card_pack: packs the player record into the 0x45-byte card image.
 * The flag tables are written masked to 2 bits ((x == 1) & 3), which is what
 * emits the target's extrwi 2,25. */
extern "C" int card_pack(PlayerData *self, unsigned char *out, int mode) {
    const char *messages = cardPool;
    Bitpack pack;
    unsigned char buf[CARD_TRACK_BYTES];
    unsigned short title;
    unsigned char title2;
    int sum;
    unsigned char *p;
    int chara;

    DebugPrintf(messages + 0x1A60 /* "******** card pack **********\n" */);
    if (out == 0) {
        return 0;
    }
    memset(buf, 0, CARD_TRACK_BYTES);
    bitpack_init(&pack, g_cardFieldLayout, 0x49, buf, 1);
    DebugPrintf(messages + 0x1A80 /* "card memory %d(byte) %d(bit)\n" */, bitpack_get_used_bytes(&pack),
                bitpack_get_used_bits(&pack));
    if (bitpack_get_used_bytes(&pack) > CARD_TRACK_BYTES) {
        DebugPrintf(messages + 0x1AA0 /* "over card memory %d\n" */, bitpack_get_used_bytes(&pack));
        return 0;
    }
    for (int i = 0; i < 5; i++) {
        bitpack_write_field(&pack, (unsigned char)wchar_to_card_char(&self->name[i]), g_cardTagName, i);
    }
    bitpack_write_field(&pack, self->country, g_cardTagCountry, 0);
    bitpack_write_field(&pack, self->camera == 1 ? 1 : 0, messages + 0x12A4 /* "CAMERA-TAG" */, 0);
    bitpack_write_field(&pack, self->live == 1 ? 1 : 0, messages + 0x167C /* "LIVE-TAG" */, 0);
    bitpack_write_field(&pack, self->playsLeft, g_cardTagRemain, 0);
    bitpack_write_field(&pack, self->update == 1 ? 1 : 0, g_cardTagUpdate, 0);
    chara = (unsigned char)self->lastCharacter;
    chara = (signed char)chara;
    if (chara >= CHARA_COUNT) {
        chara = 0;
    }
    bitpack_write_field(&pack, chara, messages + 0x12B0 /* "LAST_CHARA_TAG" */, 0);
    bitpack_write_field(&pack, self->lastKart & 1, messages + 0x12C0 /* "LAST_KART_TAG" */, 0);
    title = 0;
    title2 = 0;
    calc_title_params(teSingleton<clRankLog>::ms_instance == 0 ? 0 : teSingleton<clRankLog>::ms_instance, &title, &title2, self->title, self->titleParam,
                      self->titleName);
    bitpack_write_field(&pack, title & 0x3FF, g_cardTagTitle, 0);
    bitpack_write_field(&pack, title2 & 7, messages + 0x12D0 /* "TITLE-PARAM" */, 0);
    bitpack_write_field(&pack, (title2 >> 3) & 1, messages + 0x1608 /* "TITLE-PARAM2" */, 0);
    bitpack_write_field(&pack, self->volume, g_cardTagVolume, 0);
    bitpack_write_field(&pack, self->wins, g_cardTagWins, 0);
    bitpack_write_field(&pack, self->losses, g_cardTagLose, 0);
    for (int i = 0; i < PLAYERDATA_EXTRA_COUNT; i++) {
        bitpack_write_field(&pack, self->extraFlags[i] == 1 ? 1 : 0, messages + 0x12DC /* "GET-ITEM-LIST" */, i);
    }
    bitpack_write_field(&pack, self->lastGetItem, messages + 0x12EC /* "LAST-GET-ITEM" */, 0);
    bitpack_write_field(&pack, self->coinMilage, messages + 0x12FC /* "COIN_MILAGE_TAG" */, 0);
    bitpack_write_field(&pack, self->streak, messages + 0x1688 /* "RANKIN-TAG" */, 0);
    for (int i = 0; i < 3; i++) {
        bitpack_write_field(&pack, self->selected[i], messages + 0x130C /* "ITEMPACK-1" */, i);
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            bitpack_write_field(&pack, self->cupRank[i][j] & 0xF,
                                /* table: "RESULT-GP-50-MR", ... */
                                ((const char *const(*)[8])(messages + 0x18F0))[i][j], 0);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_write_field(&pack, (self->completed[1][i][j] == 1) & 3,
                                /* table: "GHOST-MR", ... */
                                ((const char *const *)(messages + 0x170C))[i], j);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_write_field(&pack, (self->visited[1][i][j] == 1) & 3,
                                /* table: "WIN-GHOST-MR", ... */
                                ((const char *const *)(messages + 0x172C))[i], j);
        }
    }
    bitpack_write_field(&pack, self->missGp, g_cardTagMissGp, 0);
    bitpack_write_field(&pack, self->playCount, messages + 0x15B8 /* "PLAYCOUNT-TAG" */, 0);
    bitpack_write_field(&pack, self->raceTime, messages + 0x15C8 /* "TA-RECORD-TA" */, 0);
    bitpack_write_field(&pack, self->cup, messages + 0x15D8 /* "TA-RECORD-STG" */, 0);
    bitpack_write_field(&pack, self->longRound, messages + 0x15E8 /* "TA-RECORD-CRS" */, 0);
    bitpack_write_field(&pack, self->reverse == 1 ? 1 : 0, messages + 0x15F8 /* "TA-RECORD-DIR" */, 0);
    bitpack_write_field(&pack, self->ccClass, messages + 0x1618 /* "TA-RECORD-CLASS" */, 0);
    bitpack_write_field(&pack, self->character, messages + 0x1628 /* "TA-RECORD-CHARA" */, 0);
    bitpack_write_field(&pack, self->kart, messages + 0x1638 /* "TA-RECORD-KART" */, 0);
    int count = 0;
    for (int cup = 1; cup < 8; cup++) {
        if (PlayerData_HasReachedRound(self, g_ccClass, cup, 0) == 1) {
            count++;
        }
    }
    if (count > 0) {
        bitpack_write_field(&pack, self->lastClearCupClass, messages + 0x1648 /* "LAST-CLEAR-CUP-CLASS-TAG" */, 0);
        bitpack_write_field(&pack, self->lastClearCupUra != 0, messages + 0x1664 /* "LAST-CLEAR-CUP-URA-TAG" */, 0);
    }
    for (int i = 0; i < 3; i++) {
        bitpack_write_field(&pack, g_cardAppCode[i], messages + 0x128C /* "APP-CODE" */, i);
    }
    if (self->writeLocTest == 0) {
        bitpack_write_field(&pack, 2, g_cardTagVersion, 0);
    } else {
        bitpack_write_field(&pack, 0, g_cardTagVersion, 0);
    }
    self->writeLocTest = 0;
    bitpack_write_field(&pack, 0, messages + 0x1298 /* "CHECKSUM" */, 0);
    sum = 0;
    p = buf;
    for (int i = 0; i < CARD_TRACK_BYTES; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, sum & 0xFF, messages + 0x1298 /* "CHECKSUM" */, 0);
    memcpy(out, buf, CARD_TRACK_BYTES);
}

extern "C" unsigned char PlayerData_LoadFromCard(PlayerData *self, const void *raw, unsigned char publish) {
    const char *messages = cardPool;
    unsigned char result;
    int version;
    Bitpack *pack;
    unsigned char copy[CARD_TRACK_BYTES];
    LegacyCardData legacy;
    DebugPrintf(messages + 0x19AC /* "******** card unpack **********\n" */);
    if (!raw) {
        DebugPrintf(messages + 0x19D0 /* "memory null\n" */);
        return 0;
    }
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
            if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES) {
                result = card_unpack(self, pack, publish);
            }
        } else if (self->cardState == CARDVER_LEGACY_1 || self->cardState == CARDVER_LEGACY_0) {
            CardData_InitDefaults(&legacy, 1);
            result = card_unpack_legacy_dispatch(&legacy, raw, 0);
            if (result == 0) {
                DebugPrintf(messages + 0x19E0 /* "_gamecard.unpack is failed\n" */);
            }
            if (result == 1) {
                result = self->FromLegacyCard(&legacy);
            }
            if (result == 0) {
                DebugPrintf(messages + 0x19FC /* "convertR2 is failed\n" */);
            }
            DebugPrintf(messages + 0x1A14 /* "convert!!\n" */);
        } else {
            DebugPrintf(messages + 0x1A20 /* "no card data\n" */);
            return 0;
        }
    } else {
        DebugPrintf(messages + 0x1A20 /* "no card data\n" */);
        return 0;
    }
    if (pack) {
        DebugPrintf(messages + 0x1A30 /* "card memory %d(byte) %d(bit) rema..." */, bitpack_get_used_bytes(pack),
                    bitpack_get_used_bits(pack),
                    0x228 - bitpack_get_used_bits(pack));
        if (bitpack_get_used_bytes(pack) > CARD_TRACK_BYTES) {
            return 0;
        }
        delete pack;
    }
    if (publish == 1 && result == 1) {
        self->cardUse = 1;
        g_cardHasUra = 1;
        SetCardUse(self->cardUse);
    }
    return result;
}

/* Returns the card's format version (PlayerCardVersion), or -1 when the
 * checksum (the byte sum of the CARD_TRACK_BYTES with the CHECKSUM field
 * zeroed) or the three APP-CODE bytes do not match. raw is left as it was;
 * self is not read. */
extern "C" int PlayerData_ReadCardVersion(void *self, unsigned char *raw) {
    const char *const messages = cardPool;
    Bitpack pack;
    unsigned int checksum;
    unsigned int value;
    int version;
    unsigned int sum;
    int j;
    int i;
    unsigned char *p;
    bitpack_init(&pack, g_cardVersionBitFields, 3, raw, 0);
    p = raw;
    checksum = 0;
    sum = 0;
    bitpack_read_field_by_name(&pack, messages + 0x1298 /* "CHECKSUM" */, &checksum, 0);
    bitpack_write_field(&pack, 0, messages + 0x1298 /* "CHECKSUM" */, 0);
    for (i = 0; i < CARD_TRACK_BYTES; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, checksum, messages + 0x1298 /* "CHECKSUM" */, 0);
    DebugPrintf(messages + 0x1964 /* "checksum calc %d backup %d\n" */, sum &= 0xFF, checksum);
    if (sum != checksum) {
        DebugPrintf(messages + 0x1980 /* "check sum error\n" */);
        return -1;
    }
    DebugPrintf(messages + 0x1994 /* "app code" */);
    for (j = 0; j < 3; j++) {
        bitpack_read_field_by_name(&pack, messages + 0x128C /* "APP-CODE" */, &value, j);
        DebugPrintf(g_cardAppCodeCharFormat, value);
        if ((unsigned int)g_cardAppCode[j] != value) {
            return -1;
        }
    }
    DebugPrintf(g_cardAppCodeEnd);
    version = -1;
    bitpack_read_field_by_name(&pack, g_cardTagVersion, (unsigned int *)&version, 0);
    DebugPrintf(messages + 0x19A0 /* "version %d\n" */, version);
    return version;
}

/* card_unpack: restores the player record from an unpacked card bitpack.
 * Returns 0, leaving the record untouched, for a card of the other language
 * version (COUNTRY), and 0 after the reset for a name NameCheck_CardName
 * rejects; else 1. With publish 1 it also selects the card's last character
 * and kart and sets g_allCupsComplete for each finished class. */
extern "C" unsigned char card_unpack(PlayerData *self, void *pack, unsigned char publish) {
    const char *messages = cardPool;
    unsigned int country;
    unsigned int ch;
    unsigned int value;
    unsigned int title;
    unsigned int titleParam;
    unsigned int titleParam2;
    unsigned int rank;
    unsigned int raceTime;
    unsigned int cup;
    unsigned int longRound;
    unsigned int reverse;
    unsigned int ccClass;
    unsigned int character;
    unsigned int kart;
    unsigned int flag;
    unsigned int getItem;
    unsigned int itemPack;
    unsigned int missGp;
    unsigned int playCount;
    unsigned int clear;

    country = 0;
    bitpack_read_field_by_name(pack, g_cardTagCountry, &country, 0);
    if (country != isEnglishVersion()) {
        return 0;
    }
    self->Reset(0);
    memset(self, 0, 12);
    for (int i = 0; i < 5; i++) {
        bitpack_read_field_by_name(pack, g_cardTagName, &ch, i);
        self->name[i] = CardChar_ToGlyphCode((unsigned char)ch);
    }
    if (NameCheck_CardName(self->name) == 1) {
        DebugPrintf(messages + 0x1950 /* "bad name string\n" */);
        return 0;
    }
    bitpack_read_field_by_name(pack, messages + 0x12B0 /* "LAST_CHARA_TAG" */, &value, 0);
    self->lastCharacter = value;
    bitpack_read_field_by_name(pack, messages + 0x12C0 /* "LAST_KART_TAG" */, &value, 0);
    self->lastKart = value;
    bitpack_read_field_by_name(pack, g_cardTagTitle, &title, 0);
    bitpack_read_field_by_name(pack, messages + 0x12D0 /* "TITLE-PARAM" */, &titleParam, 0);
    bitpack_read_field_by_name(pack, messages + 0x1608 /* "TITLE-PARAM2" */, &titleParam2, 0);
    unsigned char param = titleParam | ((titleParam2 & 1) << 3);
    TitleDecode(teSingleton<clRankLog>::ms_instance == 0 ? 0 : teSingleton<clRankLog>::ms_instance, &self->title, &self->titleParam, &self->titleName, (unsigned short)title,
                param);
    bitpack_read_field_by_name(pack, messages + 0x12EC /* "LAST-GET-ITEM" */, &value, 0);
    self->lastGetItem = value;
    bitpack_read_field_by_name(pack, messages + 0x12FC /* "COIN_MILAGE_TAG" */, &value, 0);
    self->coinMilage = (unsigned short)value;
    bitpack_read_field_by_name(pack, messages + 0x1688 /* "RANKIN-TAG" */, &value, 0);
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
    bitpack_read_field_by_name(pack, messages + 0x12A4 /* "CAMERA-TAG" */, &value, 0);
    self->camera = value != 0;
    bitpack_read_field_by_name(pack, messages + 0x167C /* "LIVE-TAG" */, &value, 0);
    self->live = value != 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            /* table: "RESULT-GP-50-MR", ... */
            bitpack_read_field_by_name(pack, ((const char *const(*)[8])(messages + 0x18F0))[i][j], &rank, 0);
            self->cupRank[i][j] = rank & 0xF;
        }
    }
    bitpack_read_field_by_name(pack, messages + 0x15C8 /* "TA-RECORD-TA" */, &raceTime, 0);
    bitpack_read_field_by_name(pack, messages + 0x15D8 /* "TA-RECORD-STG" */, &cup, 0);
    bitpack_read_field_by_name(pack, messages + 0x15E8 /* "TA-RECORD-CRS" */, &longRound, 0);
    bitpack_read_field_by_name(pack, messages + 0x15F8 /* "TA-RECORD-DIR" */, &reverse, 0);
    bitpack_read_field_by_name(pack, messages + 0x1618 /* "TA-RECORD-CLASS" */, &ccClass, 0);
    bitpack_read_field_by_name(pack, messages + 0x1628 /* "TA-RECORD-CHARA" */, &character, 0);
    bitpack_read_field_by_name(pack, messages + 0x1638 /* "TA-RECORD-KART" */, &kart, 0);
    self->raceTime = raceTime;
    self->cup = cup;
    self->longRound = longRound != 0;
    self->reverse = reverse != 0;
    self->ccClass = ccClass;
    self->character = character;
    self->kart = kart;
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            /* table: "GHOST-MR", ... */
            bitpack_read_field_by_name(pack, ((const char *const *)(messages + 0x170C))[i], &flag, j);
            self->completed[1][i][j] = flag & 1;
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            /* table: "WIN-GHOST-MR", ... */
            bitpack_read_field_by_name(pack, ((const char *const *)(messages + 0x172C))[i], &flag, j);
            self->visited[1][i][j] = flag & 1;
        }
    }
    getItem = 0;
    for (int i = 0; i < PLAYERDATA_EXTRA_COUNT; i++) {
        bitpack_read_field_by_name(pack, messages + 0x12DC /* "GET-ITEM-LIST" */, &getItem, i);
        self->extraFlags[i] = getItem != 0;
    }
    for (int i = 0; i < 0x78; i++) {
        /* card2.cpp's kItemUnlockGrants */
        const UnlockGrant *e = &((const UnlockGrant *)(messages + 0x848))[i];
        if (e->extraIdx >= 0 && self->extraFlags[e->extraIdx] == 1 && e->flagIdx >= 0) {
            self->unlockFlags[e->flagIdx] = 1;
        }
    }
    itemPack = 0;
    for (int i = 0; i < 3; i++) {
        bitpack_read_field_by_name(pack, messages + 0x130C /* "ITEMPACK-1" */, &itemPack, i);
        self->selected[i] = itemPack;
    }
    bitpack_read_field_by_name(pack, g_cardTagMissGp, &missGp, 0);
    self->missGp = missGp != 0;
    bitpack_read_field_by_name(pack, messages + 0x15B8 /* "PLAYCOUNT-TAG" */, &playCount, 0);
    self->playCount = playCount;
    bitpack_read_field_by_name(pack, messages + 0x1648 /* "LAST-CLEAR-CUP-CLASS-TAG" */, &clear, 0);
    self->lastClearCupClass = clear;
    bitpack_read_field_by_name(pack, messages + 0x1664 /* "LAST-CLEAR-CUP-URA-TAG" */, &clear, 0);
    self->lastClearCupUra = clear != 0;
    if (publish == 1) {
        g_characterId = (CharacterId)self->lastCharacter;
        int variant = 2;
        if (self->lastKart == 0) {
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

