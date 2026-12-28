/*
 * clLiveTest (0x801B70EC..0x801B76C8): the "Live Test" entry of the debug scene list
 * (main.cpp), a browser for the race voice clips. Steering scrolls the clip
 * list, the accelerator and brake lengthen or shorten the selected clip's
 * length, button 0x800 steps to the next clip, 0x2000 plays the selected one
 * and 0x400 calls RaceVoice_LiveTestButton. Draw lists five clips around the
 * selection and the play time of the voice stream. The destructor deletes
 * g_displayContext only when it is already null, so the context is kept.
 */
#include "game/InputButtons.h"
#include "game/voice/RaceVoice.h"
#include "game/types/InputManager.h"
#include "game/types/clJobRunner.h"

#include "game/types/DisplayContext.h"
#include "game/DisplayContext.h"
#include "game/BootDispatcher.h"
#include "game/speed_curves.h"
#include "game/TestMenuPage.h"
#include "game/os_time.h"
#include "game/types/VoiceClip.h"

/* What clLiveTest.cpp uses from the voice code that no header declares. */

extern "C" {
int VoiceClip_WrapId(int id);
extern OSTime g_voiceStreamLastPollTime, g_voiceStreamStartTime;
}

struct clLiveTest : clJobRunner {
    clLiveTest() {
        Frame_SetClearColor(0,0,0,0);
        VoiceSystem_Init();
        DisplayContext_Ensure();
        context = g_displayContext;
        selection = 0;
        fraction = 0.0f;
    }
    virtual int Update();
    virtual void Draw();
    virtual ~clLiveTest();
    DisplayContext *context;
    int selection;
    float fraction;
};

extern "C" struct clJobRunner *clLiveTest_Create() { return new clLiveTest; }

clLiveTest::~clLiveTest() {
    if (g_displayContext == 0) {
        delete g_displayContext;
        g_displayContext = 0;
    }
    VoiceSystem_Shutdown();
}

int clLiveTest::Update() {
    InputPlayer *input = GetInputManager()->GetPlayer(0);
    VoiceClip *clip = VoiceClip_Get(selection);
    float step = 0.1f * input->GetSteering();
    if (-0.025f < step && step < 0.025f) {
        step = 0.0f;
    }
    fraction += step;
    if (fraction >= 0.8f) {
        selection++;
        fraction -= 1.0f;
    } else if (fraction <= -0.8f) {
        selection--;
        fraction += 1.0f;
    }
    float value = input->GetAccelerator();
    if (value > 0.1f) {
        clip->length += 0.08f * (value - 0.1f);
    }
    value = input->GetBrake();
    if (value > 0.1f) {
        clip->length -= 0.08f * (value - 0.1f);
        if (clip->length < 0.0f) {
            clip->length = 0.0f;
        }
    }
    if (input->IsPressed(INPUT_SERVICE)) {
        selection++;
        fraction = 0.0f;
    }
    VoiceStream_Poll();
    if (input->IsPressed(INPUT_ITEM)) {
        VoiceStream_Play(VoiceClip_WrapId(selection));
    }
    if (input->IsPressed(INPUT_CANCEL)) {
        RaceVoice_LiveTestButton();
    }
    return -2;
}

void clLiveTest::Draw() {
    if (context) {
        float axis = GetInputManager()->GetPlayer(0)->GetSteering();
        if (axis < (-0.8f)) {
            DrawText(context, 60, 90, 4, 1.0f, "      +++++++++++++++++++++");
        } else if (axis < (-0.25f)) {
            DrawText(context, 60, 90, 4, 1.0f, "      + + + + + + + + + + +");
        }
        VoiceClip *clip;
        clip = VoiceClip_Get(selection - 2);
        DrawText(context, 60, 110, 1, 1.0f, "%16s [%f sec]", clip->path, clip->length);
        clip = VoiceClip_Get(selection - 1);
        DrawText(context, 60, 130, 1, 1.0f, "%16s [%f sec]", clip->path, clip->length);
        clip = VoiceClip_Get(selection);
        DrawText(context, 60, 150, 7, 1.0f, "%16s [%f sec]", clip->path, clip->length);
        clip = VoiceClip_Get(selection + 1);
        DrawText(context, 60, 170, 1, 1.0f, "%16s [%f sec]", clip->path, clip->length);
        clip = VoiceClip_Get(selection + 2);
        DrawText(context, 60, 190, 1, 1.0f, "%16s [%f sec]", clip->path, clip->length);
        if (axis > 0.8f) {
            DrawText(context, 60, 210, 4, 1.0f, "      +++++++++++++++++++++");
        } else if (axis > 0.25f) {
            DrawText(context, 60, 210, 4, 1.0f, "      + + + + + + + + + + +");
        }
        DrawText(context, 10, 320, 7, 1.0f, "PLAY TIME %f",
                 (float)OSTicksToMilliseconds(g_voiceStreamLastPollTime - g_voiceStreamStartTime) / 1000.0f);
        context->Flush();
    }
}
