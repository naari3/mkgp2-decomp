#include "game/VoiceBrowser_private.h"
#include "game/types/clJobRunner.h"

#include "game/types/DisplayContext.h"
extern "C" {
extern DisplayContext *g_displayContext;
void Frame_SetClearColor(int, int, int, int);
void VoiceSystem_Init();
int VoiceSystem_Shutdown();
}
struct clLiveTest : clJobRunner {
    clLiveTest() {
        Frame_SetClearColor(0,0,0,0);
        VoiceSystem_Init();
        if (g_displayContext == 0) g_displayContext = new DisplayContext;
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

/* --- owned .rodata 0x803993A0..0x8039979C (tools/own_data.py): the shared table --- */
#include "game/speed_curves.h"

extern "C" clLiveTest *clLiveTest_Create() { return new clLiveTest; }

clLiveTest::~clLiveTest() {
    if (g_displayContext == 0) {
        delete g_displayContext;
        g_displayContext = 0;
    }
    VoiceSystem_Shutdown();
}

int clLiveTest::Update() {
    InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
    VoiceClip *clip = VoiceClip_Get(selection);
    float step = 0.1f * input->GetSteering();
    if ((-0.025f) < step && step < 0.025f)
        step = 0.0f;
    fraction += step;
    if (fraction >= 0.8f) {
        selection++;
        fraction -= 1.0f;
    } else if (fraction <= (-0.8f)) {
        selection--;
        fraction += 1.0f;
    }
    float value = input->GetAccelerator();
    if (value > 0.1f)
        clip->length += 0.08f * (value - 0.1f);
    value = input->GetBrake();
    if (value > 0.1f) {
        clip->length = clip->length - 0.08f * (value - 0.1f);
        if (clip->length < 0.0f)
            clip->length = 0.0f;
    }
    if (input->IsPressed(0x800)) {
        selection++;
        fraction = 0.0f;
    }
    VoiceStream_Poll();
    if (input->IsPressed(0x2000))
        VoiceStream_Play(VoiceClip_WrapId(selection));
    if (input->IsPressed(0x400))
        RaceVoice_LiveTestButton();
    return -2;
}

void clLiveTest::Draw() {
    if (context) {
        float axis = InputMgr_GetPlayer(GetInputManager(), 0)->GetSteering();
        if (axis < (-0.8f))
            DrawText(context, 60, 90, 4, 1.0f, "      +++++++++++++++++++++");
        else if (axis < (-0.25f))
            DrawText(context, 60, 90, 4, 1.0f, "      + + + + + + + + + + +");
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
        if (axis > 0.8f)
            DrawText(context, 60, 210, 4, 1.0f, "      +++++++++++++++++++++");
        else if (axis > 0.25f)
            DrawText(context, 60, 210, 4, 1.0f, "      + + + + + + + + + + +");
        DrawText(context, 10, 320, 7, 1.0f, "PLAY TIME %f",
            (float)OSTicksToMilliseconds(g_voiceStreamLastPollTime - g_voiceStreamStartTime) / 1000.0f);
        DisplayContext_Flush(context);
    }
}
