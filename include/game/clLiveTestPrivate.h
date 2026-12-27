#ifndef GAME_CLLIVETESTPRIVATE_H
#define GAME_CLLIVETESTPRIVATE_H

/* What clLiveTest.cpp uses from the voice code that no header declares. */

#include "game/voice/RaceVoice.h"
#include "game/TestMenuPage.h"
#include "game/os_time.h"
#include "game/types/VoiceClip.h"
extern "C" {
int VoiceClip_WrapId(int id);
#include "game/DisplayContext.h"
extern OSTime g_voiceStreamLastPollTime, g_voiceStreamStartTime;
}
#endif

