/* Deferred generation: definitions are in reverse target-address order. */
#include "game/types/clResult.h"
/* The input state (types/InputState.h) seen with its deleting destructor. */
struct HudModeInput { virtual void Destroy(int); };
extern "C" {
void SprSlot_ClearAll(); void SpriteHandle_DrawSingleLayer(int); void ResEntry_ReleaseAll(); void SpriteSystem_End(int); void CardSession_Step();
extern void *g_flowCardFader;
void CupRoundTable_Destroy(); void JobRunner_Destroy(); void PreviewModel_FreeLists();
void clMnSetting_Destroy(); void clMnLabelManager_Free(); void clMnPopupManager_Free(); void clMnYesNoManager_Free();
void ItemDisplay_Destroy(); void clTimerDisp_dtor(void *,int);
void FlashFx_Destroy(); void PreviewLight_Release(); void CardName_ReleaseTexture(); void TaPassword_ClearSavedText();
void PlayStats_TickActiveSessionSeconds();
void __dt__11clJobRunnerFv(void *,int);
}
extern "C" clResult *clResult_Create() { return new clResult; }
clResult::~clResult() {
    CupRoundTable_Destroy(); JobRunner_Destroy(); PreviewModel_FreeLists(); clMnSetting_Destroy();
        clMnLabelManager_Free(); clMnPopupManager_Free(); clMnYesNoManager_Free(); ItemDisplay_Destroy();
        if(g_flowCardFader) { clTimerDisp_dtor(g_flowCardFader,1); g_flowCardFader=0; }
        FlashFx_Destroy(); RoundResult_Destroy(); PreviewLight_Release(); CardName_ReleaseTexture();
        if(g_pInputState) ((HudModeInput *)g_pInputState)->Destroy(1);
        g_pInputState=0;
        TaPassword_ClearSavedText(); CreditHud_dtor(display,1);
        if(g_continueChosen==1) PlayStats_TickActiveSessionSeconds();
}
int clResult::Update() {
    SprSlot_ClearAll();
    if (scene->done) {
        if (scene) {
            if (scene) {
                scene->Destroy();
                scene=0;
            }
        }
        SpriteHandle_ResetAll();
        ResEntry_ReleaseAll();
        clRom_PurgeAll();
        SpriteSystem_End(1);
        CardName_ReleaseTexture();
        if (RoundResult_GetInstance()->challengeShown) {
            g_cupId+=8;
            return 4;
        }
        RoundResult_Destroy();
        return 3;
    }
    scene->Update();
    CardSession_Step();
    CreditHud_Update(display);
    return -2;
}
void clResult::Draw() {
    if (scene) {
        if (!scene->done) scene->Draw();
        CreditHud_Draw(display);
        SpriteHandle_DrawSingleLayer(7);
    }
}
