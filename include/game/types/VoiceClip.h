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
/* id wrapped into the clip table (RaceVoice.cpp) */
int VoiceClip_WrapId(int id);
/* when the voice stream started and was last polled (OSTime; RaceVoice.cpp) */
extern long long g_voiceStreamStartTime, g_voiceStreamLastPollTime;
}

#endif /* GAME_TYPES_VOICECLIP_H */
