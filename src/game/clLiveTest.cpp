/*
 * clLiveTest (0x801B70EC..0x801B76C8): the "Live Test" entry of the debug scene list
 * (main.cpp), a browser for the race voice clips. Steering scrolls the clip
 * list, the accelerator and brake lengthen or shorten the selected clip's
 * length, the service button steps to the next clip, the item button plays
 * the selected one and the cancel button calls RaceVoice_LiveTestButton. Draw lists five clips around the
 * selection and the play time of the voice stream. The destructor deletes
 * g_displayContext only when it is already null, so the context is kept
 * (original_bugs.md).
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
#include <dolphin/os/OSTime.h>
#include "game/types/VoiceClip.h"
#include "game/FloatStep.h"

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

extern "C" clJobRunner *clLiveTest_Create() { return new clLiveTest; }

clLiveTest::~clLiveTest() {
    if (g_displayContext == 0) {
        delete g_displayContext;
        g_displayContext = 0;
    }
    VoiceSystem_Shutdown();
}

/* The wheel scrolls the clip list (the service button steps one down),
 * the pedals lengthen or shorten the selected clip's length, the item
 * button plays it and the cancel button runs the race voice test. */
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
        Float_StepDown(&clip->length, 0.08f * (value - 0.1f), 0.0f);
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
    return FLOWJUMP_STAY;
}

/* Lists five clips around the selection with their lengths, marks the
 * wheel's direction above or below, and shows how long the stream has
 * played. */
void clLiveTest::Draw() {
    if (context) {
        float axis = GetInputManager()->GetPlayer(0)->GetSteering();
        if (axis < (-0.8f)) {
            DrawText(context, 60, 90, 4, 1.0f, "      +++++++++++++++++++++");
        } else if (axis < (-0.25f)) {
            DrawText(context, 60, 90, 4, 1.0f, "      + + + + + + + + + + +");
        }
        VoiceClip *clip = VoiceClip_Get(selection - 2);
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
