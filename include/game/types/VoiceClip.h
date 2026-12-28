#ifndef GAME_TYPES_VOICECLIP_H
#define GAME_TYPES_VOICECLIP_H

/* One announcer clip of g_voiceClipTable (RaceVoice.cpp, by VoiceId): how
 * often it played since the voice state was reset (some lines play only
 * while it is 0), its length in seconds, and its stream file. */
typedef struct VoiceClip {
    unsigned char playCount;
    char pad1[3];
    float length;
    const char *path;
} VoiceClip;

extern "C" {
VoiceClip *VoiceClip_Get(int id);
}

#endif /* GAME_TYPES_VOICECLIP_H */
