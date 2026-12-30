/* Deferred generation: definitions are in reverse target-address order. */
#include "game/singleton/TimerDisp.h"
#include "game/clJobRunner.h"
#include "game/types/clTimerDisp.h"
#include "game/TitleDisplay.h"
#include "game/clFlow.h"
#include "game/GameIds.h"
#include "game/PlayerData.h"
#include "game/clYokome.h"
#include "game/CupRoundTable.h"
#include "game/SpriteHandle.h"
#include "game/clRom.h"
#include "game/types/operator_new.h"
#include "game/types/clResultType00.h"
#include "game/types/clResultType02.h"
#include "game/CardSession.h"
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

struct clResult : clJobRunner {
    virtual int Update();
    virtual void Draw();
    virtual ~clResult();
    int mode; /* the game mode the result is for */
    clSceneInterface *scene;
    CreditHud *display;
    clResult() {
        mode = 0;
        scene = 0;
        display = new CreditHud(0);
        CupRoundTable::GetInstance(); CardSession_Reset();
        g_playerData.SetLastCharacter(g_characterId);
        g_playerData.SetLastKart(g_kartVariant);
        RoundResult_GetInstance()->UpdateShowResult();
        g_continueChosen = 0;
        g_continueAfterGpClear = 0;
        g_continueAsBattleGuest = 0;
        if (g_gameMode == GAMEMODE_GP)
            mode = GAMEMODE_GP;
        else if (g_gameMode == GAMEMODE_TA)
            mode = GAMEMODE_TA;
        else
            mode = GAMEMODE_VS;
        int selected = mode;
        if (!scene) switch (selected) {
            case GAMEMODE_GP: scene = new clResultType00; break;
            case GAMEMODE_TA: scene = new clResultType01; break;
            case GAMEMODE_VS: scene = new clResultType02; break;
            }
    }
};

clJobRunner *clResult_Create() { return new clResult; }
clResult::~clResult() {
    CupRoundTable::Destroy();
    JobRunner_Destroy();
    PreviewModel_FreeLists();
    clMnSetting_Destroy();
    clMnLabelManager_Free();
    clMnPopupManager::free();
    clMnYesNoManager::free();
    TitleDisplay_Destroy();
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

/* Destroys the scene, if there is one, and clears the pointer. */
static inline void ReleaseScene(clSceneInterface *&s) {
    if (s) {
        s->Destroy();
        s = 0;
    }
}

/* Runs the result scene; when it is done, frees the race's sprites and
 * resources and goes to the race again if the cup's challenge game follows
 * (g_cupId is moved to it), else to SCENE_KART2. */
int clResult::Update() {
    SprSlot_ClearAll();
    if (scene->done) {
        if (scene) {
            ReleaseScene(scene);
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
