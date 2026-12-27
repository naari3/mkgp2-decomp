/* Deferred generation: definitions are in reverse target-address order. */
#include "game/types/clTimerDisp.h"
#include "game/ItemDisplay.h"
#include "game/types/clResult.h"
#include "game/types/InputState.h"
#include "game/clMnLabel.h"
#include "game/sprite/Sprite.h"
extern "C" {
#include "game/clFlowItem.h"
#include "game/KartPreview.h"
#include "game/clMnSetting.h"
#include "game/clMnPopup.h"
#include "game/clMnYesNoWindow.h"
#include "game/PreviewLight.h"
#include "game/TextRenderer_Draw.h"
#include "game/bitread/TaPassword.h"
void FlashFx_Destroy(); /* FlashFx.cpp's; its header, types/FlashFx.h, is the class's (CreditHud.h) */
#include "game/PlayStats.h"
}
extern "C" clResult *clResult_Create() { return new clResult; }
clResult::~clResult() {
    CupRoundTable_Destroy();
    JobRunner_Destroy();
    PreviewModel_FreeLists();
    clMnSetting_Destroy();
    clMnLabelManager_Free();
    clMnPopupManager_Free();
    clMnYesNoManager_Free();
    ItemDisplay_Destroy();
    if (g_timerDisp) {
        delete g_timerDisp;
        g_timerDisp = 0;
    }
    FlashFx_Destroy();
    RoundResult_Destroy();
    PreviewLight_Release();
    CardName_ReleaseTexture();
    delete g_pInputState;
    g_pInputState = 0;
    TaPassword_ClearSavedText();
    delete display;
    if (g_continueChosen == 1) {
        PlayStats_TickActiveSessionSeconds();
    }
}
int clResult::Update() {
    SprSlot_ClearAll();
    if (scene->done) {
        if (scene) {
            if (scene) {
                scene->Destroy();
                scene = 0;
            }
        }
        SpriteHandle_ResetAll();
        ResEntry_ReleaseAll();
        clRom_PurgeAll();
        SpriteSystem_End(1);
        CardName_ReleaseTexture();
        if (RoundResult_GetInstance()->challengeShown) {
            g_cupId += 8;
            return 4;
        }
        RoundResult_Destroy();
        return 3;
    }
    scene->Update();
    CardSession_Step();
    display->Update();
    return -2;
}
void clResult::Draw() {
    if (scene) {
        if (!scene->done) {
            scene->Draw();
        }
        display->Draw();
        SpriteHandle_DrawSingleLayer(7);
    }
}
