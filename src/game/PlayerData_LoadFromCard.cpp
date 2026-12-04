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
extern char lbl_806DA114[4], lbl_806DA118[4], lbl_806DA0C0[8];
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
