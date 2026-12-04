#ifndef GAME_VOICEBROWSER_PRIVATE_H
#define GAME_VOICEBROWSER_PRIVATE_H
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
void VoiceStream_Play(int);
void RaceVoice_LiveTestButton();
int VoiceStream_Poll();
void DisplayContext_Flush(void *);
extern const char lbl_803993A0[];
extern OSTime g_voiceStreamLastPollTime, g_voiceStreamStartTime;
}
#endif

