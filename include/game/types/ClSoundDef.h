#ifndef GAME_TYPES_CLSOUNDDEF_H
#define GAME_TYPES_CLSOUNDDEF_H

/* One sound effect's settings in g_soundDefs, by sound id (ClSound.cpp). */
typedef struct ClSoundDef {
    unsigned int effect;
    unsigned char group;
    unsigned char mode; /* 2: SoundMgr_Play stops the other playing voices of the same group and category */
    unsigned char reserved6[2];
    float near_distance;
    float far_distance;
    unsigned char volume;
    unsigned char reserved11;
    unsigned short pitch;
    unsigned char replayDelay; /* frames after a start in which the sound is not started again */
    unsigned char category;
    unsigned char reserved16[2];
    unsigned int attributes;
} ClSoundDef;

#endif /* GAME_TYPES_CLSOUNDDEF_H */
