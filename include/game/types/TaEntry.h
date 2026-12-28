#ifndef GAME_TYPES_TAENTRY_H
#define GAME_TYPES_TAENTRY_H

/* One time attack ranking entry (TaRecord_GetEntry_*): the player name,
 * the character and the title shown with it (clRankLog::GetTitleName's title,
 * count and name arguments). */
typedef struct TaEntry TaEntry;
struct TaEntry {
    /* 0x000 */ unsigned short name[6]; /* wide, 0 terminated */
    /* 0x00C */ signed char chara;
    /* 0x00D */ unsigned char title;
    /* 0x00E */ unsigned char titleCount;
    /* 0x00F */ unsigned char titleName;
};

#endif /* GAME_TYPES_TAENTRY_H */
