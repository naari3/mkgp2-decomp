#ifndef GAME_INCLUDE_UTIL_BITPACK_H
#define GAME_INCLUDE_UTIL_BITPACK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Bitpack;

#ifdef __cplusplus
extern "C" {
#endif

int bitpack_get_used_bits(struct Bitpack *);
int bitpack_get_used_bytes(struct Bitpack *);
void bitpack_write_field(struct Bitpack *, unsigned long, const char *, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_UTIL_BITPACK_H */
