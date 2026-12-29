#ifndef GAME_TYPES_HISCORENAME_H
#define GAME_TYPES_HISCORENAME_H

struct HiScoreName {
    unsigned short name[6];
    unsigned char kart;
    unsigned char extra[3]; /* title, titleParam, titleName (TaRecord_InsertResult) */
};

#endif /* GAME_TYPES_HISCORENAME_H */
