/* Deferred generation: definitions are in reverse target-address order. */
#include "game/singleton/TimerDisp.h"
#include "game/types/clJobRunner.h"
#include "game/types/clTimerDisp.h"
#include "game/ItemDisplay.h"
#include "game/types/clResult.h"
#include "game/types/clMenuInput.h"
#include "game/clMnLabel.h"
#include "game/sprite/Sprite.h"
#include "game/PreviewModel.h"
#include "game/clMnSetting.h"
#include "game/clMnPopup.h"
#include "game/clMnYesNoWindow.h"
#include "game/PreviewLight.h"
#include "game/TextRenderer_Draw.h"
#include "game/bitread/TaPassword.h"
#include "game/PlayStats.h"

extern "C" clJobRunner *clResult_Create() { return new clResult; }
clResult::~clResult() {
    CupRoundTable::Destroy();
    JobRunner_Destroy();
    PreviewModel_FreeLists();
    clMnSetting_Destroy();
    clMnLabelManager_Free();
    clMnPopupManager_Free();
    clMnYesNoManager_Free();
    ItemDisplay_Destroy();
    TimerDisp_Destroy();
    FlashFx_Destroy();
    RoundResult_Destroy();
    PreviewLight_Release();
    CardName_ReleaseTexture();
    teSingleton<clMenuInput>::DeleteInstance();
    TaPassword_ClearSavedText();
    delete display;
    if (g_continueChosen == 1) {
        PlayStats_TickActiveSessionSeconds();
    }
}
/* Runs the result scene; when it is done, frees the race's sprites and
 * resources and returns 4 if the cup's challenge game follows (g_cupId is
 * moved to it), else 3. -2 while running. */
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
            return SCENE_GAME_MAIN;
        }
        RoundResult_Destroy();
        return SCENE_KART2;
    }
    scene->Update();
    CardSession_Step();
    display->Update();
    return FLOWJUMP_STAY;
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
