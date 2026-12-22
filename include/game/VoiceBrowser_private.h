#ifndef GAME_VOICEBROWSER_PRIVATE_H
#define GAME_VOICEBROWSER_PRIVATE_H

#include "game/voice/RaceVoice.h"
#include "game/TestMenuPage.h"
#include "game/os_time.h"
#include "game/types/VoiceClip.h"
struct VoiceBrowser {
    void *vtable;
    void *context;
    int selection;
    float fraction;
};
extern "C" {
VoiceClip *VoiceClip_Get(int);
int VoiceClip_WrapId(int);
void DisplayContext_Flush(void *);
extern OSTime g_voiceStreamLastPollTime, g_voiceStreamStartTime;
}
#endif

