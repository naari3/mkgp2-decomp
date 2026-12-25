#ifndef GAME_TYPES_VOICECLIP_H
#define GAME_TYPES_VOICECLIP_H

typedef struct VoiceClip {
    unsigned char playCount;
    char pad1[3];
    float length;
    const char *path;
} VoiceClip;

#ifdef __cplusplus
extern "C" {
#endif
VoiceClip *VoiceClip_Get(int id);
#ifdef __cplusplus
}
#endif

#endif /* GAME_TYPES_VOICECLIP_H */
