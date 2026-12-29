/* Packs named fields into a byte string, bit by bit (the card data). The
 * schema lists each field's name, bits per slot and slot count; bitpack_init
 * gives each its bit offset, and the fields follow one another from the top
 * bit of dest[0]. options is the init's clear flag: with 1 the destination
 * is zeroed. bitpack_write_field returns options != 0 and
 * bitpack_read_field_by_name options != 1 (0 for a missing name or slot);
 * the card code ignores both.
 *
 * bitpack_write_field's helpers are inline so that their parameters give the
 * target's registers (entry r3, dest r4, the value's copy r11); the unit is
 * built with -use_lmw_stmw on. */

#include "game/types/BitpackEntry.h"

#include "game/types/Bitpack.h"

/* C library functions as this unit calls them: <string.h> is MSL's, which this unit is built without (docs/open_work.md) */
#include "libc/string.h"
#include "game/types/mem_fns.h"


static inline unsigned char bitpack_tag_equal(const char *a, const char *b)
{
    return strcmp(a, b) == 0;
}

static inline int bitpack_find(Bitpack *ctx, const char *name)
{
    int i;

    for (i = 0; i < ctx->count; i++) {
        if (bitpack_tag_equal(name, ctx->schema[i].name) == 1) {
            return i;
        }
    }
    return -1;
}

static inline unsigned char bitpack_read_slot(Bitpack *ctx, int i, unsigned int *out, int index)
{
    unsigned char *buf;
    BitpackEntry *e;
    int bit;
    int j;
    int bytes[4];

    *out = 0;
    e = &ctx->schema[i];
    buf = ctx->dest;
    if (index >= e->slots) {
        return 0;
    }
    bit = e->offset + (index + 1) * e->width;
    memset(bytes, 0, sizeof(bytes));
    for (j = 0; j < e->width; j++) {
        bit--;
        if ((unsigned char)((1 << (7 - bit % 8)) & buf[bit / 8])) {
            bytes[3 - j / 8] |= 1 << (j % 8);
        }
    }
    *out = (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3];
    *out &= (1 << e->width) - 1;
    return 1;
}

/* Reads slot index of the named field into *out. */
int bitpack_read_field_by_name(Bitpack *ctx, const char *name, unsigned int *out, int index)
{
    int i;

    i = bitpack_find(ctx, name);
    if (i < 0) {
        return 0;
    }
    if (!bitpack_read_slot(ctx, i, out, index)) {
        return 0;
    }
    strcmp(name, "UPDATE"); /* result unused */
    return ctx->options != 1;
}

/* Writes the entry's width bits of value into dest just below bit position
 * bit: value's lowest bit goes to position bit - 1, the next to bit - 2, and
 * so on (position 0 is the top bit of dest[0]). */
static inline void bitpack_put_bits(BitpackEntry *entry, unsigned char *dest, int bit, unsigned int value) {
    int byte;
    int i;
    unsigned char mask;

    for (i = 0; i < entry->width; i++) {
        bit--;
        byte = bit / 8;
        mask = 1 << (7 - bit % 8);
        if ((value & 1) == 1) {
            dest[byte] |= mask;
        } else {
            dest[byte] &= ~mask;
        }
        value >>= 1;
    }
}

/* Writes value into slot index of the named field. */
int bitpack_write_field(Bitpack *self, unsigned int value, const char *tag, int index) {
    int idx;
    BitpackEntry *entry;
    unsigned char *dest;

    idx = bitpack_find(self, tag);
    if (idx < 0) {
        return 0;
    }
    entry = &self->schema[idx];
    dest = self->dest;
    if (index < entry->slots) {
        bitpack_put_bits(entry, dest, entry->offset + (index + 1) * entry->width, value);
    }
    if (self->options == 0) {
        return 0;
    }
    return 1;
}

/* The packed size in bytes: total_bits / 8, plus 1 for any bits at all
 * (a whole extra byte when total_bits is a multiple of 8). */
int bitpack_get_used_bytes(Bitpack *self) {
    return self->total_bytes;
}

int bitpack_get_used_bits(Bitpack *self) {
    return self->total_bits;
}

#define BITPACK_ENTRY_AT(self, ofs) ((BitpackEntry *)((char *)(self)->schema + (ofs)))

/* The byte offset is a variable of its own in the original: the target keeps
 * it in r8 beside `bits` and `i`, a register above the parameters, while the
 * compiler's own induction variable for `self->schema[i]` takes r4 (six loop
 * forms tried, docs/open_work.md). Not a fakematch (naari3, 2026-12-23). */
Bitpack *bitpack_init(Bitpack *self, BitpackEntry *schema, int count, unsigned char *dest, unsigned char clear) {
    int ofs;
    int bits;
    int i;

    bits = 0;
    i = 0;
    ofs = 0;
    self->schema = schema;
    self->count = count;
    self->dest = dest;
    self->options = clear;
    for (; i < self->count; i++, ofs += sizeof(BitpackEntry)) {
        /* entry at byte offset ofs: the original's own variable (above) */
        BITPACK_ENTRY_AT(self, ofs)->offset = bits;
        bits += BITPACK_ENTRY_AT(self, ofs)->width * BITPACK_ENTRY_AT(self, ofs)->slots;
    }
    self->total_bits = bits;
    self->total_bytes = self->total_bits / 8 + (self->total_bits != 0 ? 1 : 0);
    if (self->options == 1) {
        memset(self->dest, 0, self->total_bytes);
    }
    return self;
}
