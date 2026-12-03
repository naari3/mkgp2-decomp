#ifndef GAME_TYPES_BITPACK_H
#define GAME_TYPES_BITPACK_H

/*
 * Bitpack (0x18 bytes): a cursor over a packed bit image (the 0x45-byte
 * magnetic card record), laid out by a BitpackEntry schema (util/bitpack.c).
 *
 *   bitpack_init                 fills the offsets from the schema
 *   bitpack_get_used_bits/bytes  the totals
 *   bitpack_write_field          util/bitpack.c
 *   bitpack_read_field_by_name   util/bitpack_read.c
 *
 * The card units build one on the stack or with new, from a schema table
 * kept as raw words (the Bitpack(schema, ...) constructor).
 */
struct BitpackEntry;

typedef struct Bitpack Bitpack;

#ifdef __cplusplus
extern "C" {
#endif
Bitpack *bitpack_init(Bitpack *self, struct BitpackEntry *schema, int count, unsigned char *dest, unsigned char clear);
#ifdef __cplusplus
}
#endif

struct Bitpack {
    /* 0x000 */ struct BitpackEntry *schema;
    /* 0x004 */ int count;
    /* 0x008 */ unsigned char *dest;
    /* 0x00C */ unsigned char options;
    /* 0x00D */ unsigned char pad_00D[0x3];
    /* 0x010 */ int total_bits;
    /* 0x014 */ int total_bytes;
#ifdef __cplusplus
    Bitpack() {}
    Bitpack(void *schema, int count, void *dest, unsigned char clear) {
        bitpack_init(this, (struct BitpackEntry *)schema, count, (unsigned char *)dest, clear);
    }
#endif
};

#endif /* GAME_TYPES_BITPACK_H */
