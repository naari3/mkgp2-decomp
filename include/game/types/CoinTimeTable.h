#ifndef GAME_TYPES_COINTIMETABLE_H
#define GAME_TYPES_COINTIMETABLE_H

/* Per-course coin time record: CoinReward.cpp's [cup][length] tables, which
 * CoinMilestoneTable.cpp's rodata view embeds. */
struct CoinTimeEntry { int course; const char *file; int frames; float time; };
struct CoinTimeTable { CoinTimeEntry t[8][2]; };

#endif /* GAME_TYPES_COINTIMETABLE_H */
