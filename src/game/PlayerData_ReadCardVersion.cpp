typedef unsigned char u8;
extern "C" {
void *bitpack_init(void *, void *, int, void *, u8);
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
    u8 pack[0x18];
    unsigned int checksum;
    unsigned int value;
    int version;
    unsigned int sum;
    int j;
    int i;
    const signed char *expected;
    bitpack_init(pack, g_cardVersionBitFields, 3, raw, 0);
    checksum = 0;
    sum = 0;
    bitpack_read_field_by_name(pack, messages + 0x1298, &checksum, 0);
    bitpack_write_field(pack, 0, messages + 0x1298, 0);
    for (i = 0; i < (0x45 & ~15); i += 16) {
        int k;
        for (k = 0; k < 16; k++) {
            sum += *raw++;
        }
    }
    for (; i < 0x45; ++i) {
        sum += *raw++;
    }
    bitpack_write_field(pack, checksum, messages + 0x1298, 0);
    DebugPrintf(messages + 0x1964, sum &= 0xFF, checksum);
    if (sum != checksum) {
        DebugPrintf(messages + 0x1980);
        return -1;
    }
    DebugPrintf(messages + 0x1994);
    j = 0;
    expected = lbl_806DA110;
    for (; j < 3; j++, expected++) {
        bitpack_read_field_by_name(pack, messages + 0x128C, &value, j);
        DebugPrintf(lbl_806DA114, value);
        if ((unsigned int)*expected != value) return -1;
    }
    DebugPrintf(lbl_806DA118);
    version = -1;
    bitpack_read_field_by_name(pack, lbl_806DA0C0, (unsigned int *)&version, 0);
    DebugPrintf(messages + 0x19A0, version);
    return version;
}
#pragma pop
