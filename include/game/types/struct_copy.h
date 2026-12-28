#ifndef GAME_TYPES_STRUCT_COPY_H
#define GAME_TYPES_STRUCT_COPY_H

/* STRUCT_COPY(dst, src): copies *src to *dst with the compiler's __memcpy,
 * which gives the code of a struct assignment. In C++ an assignment of a
 * struct that holds an array or another struct makes the compiler write that
 * struct's operator=, and the function that does it is put off until after
 * the ones that follow it. Where the target has the function in its own place
 * (CoinRows_Draw, AcLib_Update) the copy was not such an assignment. */
#ifdef __MWERKS__
#define STRUCT_COPY(dst, src) __memcpy((dst), (src), sizeof(*(dst)))
#else
#include <string.h>
#define STRUCT_COPY(dst, src) memcpy((dst), (src), sizeof(*(dst)))
#endif

#endif /* GAME_TYPES_STRUCT_COPY_H */
