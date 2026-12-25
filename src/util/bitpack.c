/*
 * bitpack: schema-driven bitstream packer.
 *
 * Layout of the bitpack context (struct Bitpack, 0x18 bytes wide):
 *   0x00  void *schema      schema entry table, 0x10 bytes / entry
 *                            +0x00  name (const char *, compared with strcmp)
 *                            +0x04  bit-width per slot
 *                            +0x08  slot count
 *                            +0x0C  per-entry bit offset (filled by init)
 *   0x04  int   schema_count
 *   0x08  void *dest        output byte buffer
 *   0x0C  u8    return_one_on_success / "options" byte
 *   0x10  u32   total_bits  (init result)
 *   0x14  u32   total_bytes (init result, ceil(total_bits/8) + sign-bit)
 *
 * bitpack_read_field_by_name reads slot `index` of a named field.
 * The other four routines in this TU are:
 *   bitpack_write_field   - write a value into a named field by tag/index
 *   bitpack_get_used_bytes - accessor
 *   bitpack_get_used_bits  - accessor
 *   bitpack_init          - populate per-entry offsets, derive totals,
 *                            optionally zero the destination buffer
 *
 * bitpack_write_field and bitpack_init each own one extab/extabindex entry
 * (`#pragma exceptions on`; the two leaf accessors get none).
 *
 * bitpack_write_field is C: the tag lookup and the per-bit write loop are
 * static inline helpers (the inlined helper parameters give the target's
 * register assignment: entry r3 / dest r4 / value copy r11); the 6-GPR
 * save uses stmw (the unit is built with -use_lmw_stmw on).
 *
 * bitpack_init walks the schema by byte offset: the target's offset IV
 * (r8) is live before the parameter stores, which only an explicit offset
 * variable declared ahead of `bits`/`i` reproduces.
 */

#include "game/types/BitpackEntry.h"

#include "game/types/Bitpack.h"

/* C library functions as this unit calls them: <string.h> is MSL's, which this unit is built without (docs/open_work.md) */
extern int strcmp(const char *a, const char *b);
extern void *memset(void *dst, int c, unsigned long n);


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

#pragma exceptions on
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
    strcmp(name, "UPDATE");
    return ctx->options != 1;
}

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

/* --- C function: bitpack_write_field @ 0x80088A5C, size 0x14C --- */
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

/* --- C function: bitpack_get_used_bytes @ 0x80088BA8 (leaf accessor) --- */
int bitpack_get_used_bytes(Bitpack *self) {
    return self->total_bytes;
}

/* --- C function: bitpack_get_used_bits @ 0x80088BB0 (leaf accessor) --- */
int bitpack_get_used_bits(Bitpack *self) {
    return self->total_bits;
}

/* --- C function: bitpack_init @ 0x80088BB8, size 0xC4 --- */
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
