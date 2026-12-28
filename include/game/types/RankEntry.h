#ifndef GAME_TYPES_RANKENTRY_H
#define GAME_TYPES_RANKENTRY_H

/* One row of the best-five tables and the latest result
 * (RaceResult_InsertSortedRank / RaceResult_StoreLatest in clGame.cpp). */
typedef struct RankEntry {
    int charId;
    int position;  /* g_finalRacePosition */
    float score;
    float time;
    void Clear(int position);
} RankEntry;

#endif /* GAME_TYPES_RANKENTRY_H */
