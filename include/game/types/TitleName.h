#ifndef GAME_TYPES_TITLENAME_H
#define GAME_TYPES_TITLENAME_H

/* A title's name in English and Japanese (RankLog_data_80411B18, 38 of
 * them; game/RankLog.cpp). */
typedef struct TitleName TitleName;
struct TitleName {
    /* 0x000 */ char *en;
    /* 0x004 */ char *jp;
};

#endif /* GAME_TYPES_TITLENAME_H */
