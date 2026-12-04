#ifndef GAME_TYPES_COINTIMETABLE_H
#define GAME_TYPES_COINTIMETABLE_H

/* Per-course coin time record: the [cup][length] tables of CoinMilage.cpp,
 * which its rodata view embeds. */
struct CoinTimeEntry { int course; const char *file; int frames; float time; };
struct CoinTimeTable { CoinTimeEntry t[8][2]; };

#endif /* GAME_TYPES_COINTIMETABLE_H */
