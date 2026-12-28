#ifndef GAME_TYPES_C_BOOL_H
#define GAME_TYPES_C_BOOL_H

/* bool for the C units: the game's C++ functions take and return bool, a
 * byte in this ABI, and MWCC's C has no such type. */
#ifndef __cplusplus
typedef unsigned char bool;
#endif

#endif /* GAME_TYPES_C_BOOL_H */
