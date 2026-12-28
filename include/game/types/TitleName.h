#ifndef GAME_TYPES_TITLENAME_H
#define GAME_TYPES_TITLENAME_H

/* A title's name in Japanese and English (g_titleNames, 38 of
 * them; game/RankLog.cpp). */
typedef struct TitleName TitleName;
struct TitleName {
    /* 0x000 */ const char *jp;
    /* 0x004 */ const char *en;
};

#endif /* GAME_TYPES_TITLENAME_H */
