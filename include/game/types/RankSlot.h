#ifndef GAME_TYPES_RANKSLOT_H
#define GAME_TYPES_RANKSLOT_H

/* One of the eight per-race result slots (clGame.cpp, g_rankSlots):
 * RankSlot_AppendOrUpdate fills one, SetCourseParams and the cold reset clear
 * all eight. flag18, flag19, value20 and value24 are written (always 0 by
 * the callers) but nothing reads them. */
typedef struct RankSlot RankSlot;
struct RankSlot {
    /* 0x000 */ unsigned char localPlayer;  /* a kart driven on this cabinet */
    /* 0x001 */ unsigned char pad_001[0x1];
    /* 0x002 */ unsigned short name[7];  /* up to 5 characters, 0-terminated */
    /* 0x010 */ int slot;      /* the player's cabinet slot (0..3), 6 for a CPU kart */
    /* 0x014 */ int character;
    /* 0x018 */ unsigned char flag18;  /* flag18, flag19, value20, value24: every caller passes 0; nothing reads them */
    /* 0x019 */ unsigned char flag19;
    /* 0x01C */ int icon;  /* the name-camera photo, RES_NAMCAM_PHOTO_0 + icon; -1 for none */
    /* 0x020 */ float value20;
    /* 0x024 */ float value24;
    /* 0x028 */ unsigned char finished;     /* 1 once the kart crossed the goal (KartDriver::RecordFinishRank) */
};

#endif /* GAME_TYPES_RANKSLOT_H */
