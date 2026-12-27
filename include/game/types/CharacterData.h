#ifndef GAME_TYPES_CHARACTERDATA_H
#define GAME_TYPES_CHARACTERDATA_H

/* One row of clGame.cpp's g_characterDataTable (0x2C bytes), returned by
 * GetCharacterDataEntry; KartItem.cpp has two more rows for the robot
 * driver. The model files are the character's "_hyouji", "_bone_a",
 * "_bone_b", "lod_" and "mirror_" files. */
typedef struct CharacterData CharacterData;
struct CharacterData {
    /* 0x000 */ const char *name;           /* "MARIO    ": nine characters, padded */
    /* 0x004 */ const char *driver_model;   /* <chara>_hyouji.dat */
    /* 0x008 */ const char *bone_model;     /* <chara>_bone_a.dat: the skeleton the animations drive */
    /* 0x00C */ const char *bone_b_model;   /* <chara>_bone_b.dat */
    /* 0x010 */ const char *lod_model;      /* lod_<chara>.dat */
    /* 0x014 */ const char *mirror_model;   /* mirror_<chara>.dat */
    /* 0x018 */ const char **anims;         /* the character's animation files, by animation id */
    /* 0x01C */ float winAnimEnd;     /* end frame of the win animation (driver state 42) */
    /* 0x020 */ unsigned char goalPose;  /* the hand pose at the goal (1 for Peach) */
    /* 0x021 */ unsigned char pad21[3];
    /* 0x024 */ float placedAnimEnd;  /* end frame of the placed animation (driver state 43) */
    /* 0x028 */ unsigned char pose;   /* the start pose; also the time-out pose */
    /* 0x029 */ unsigned char pad29[3];
};

#endif /* GAME_TYPES_CHARACTERDATA_H */
