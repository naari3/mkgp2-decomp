#ifndef GAME_TYPES_CLRESULT_H
#define GAME_TYPES_CLRESULT_H
#include "game/types/clJobRunner.h"
#include "game/GameIds.h"
#include "game/MenuModeLane_private.h"
#include "game/HudFlowPrivate.h"
#include "game/types/clResultType00.h"
#include "game/types/clResultType02.h"
extern "C" {
extern unsigned char g_continueAsBattleGuest, g_continueAfterGpClear;
void CupRoundTable_GetInstance(); void CardSession_Reset();
void PlayerData_SetVariant(PlayerData *,int); void SetKartVariantOnPlayer(PlayerData *,int);
}
struct clResult : clJobRunner {
    virtual int Update();
    virtual void Draw();
    virtual ~clResult();
    int mode;
    clSceneInterface *scene;
    CreditHud *display;
    clResult() {
        mode=0; scene=0;
        display=new CreditHud(0);
        CupRoundTable_GetInstance(); CardSession_Reset();
        PlayerData_SetVariant(&g_playerData,g_characterId);
        SetKartVariantOnPlayer(&g_playerData,g_kartVariant);
        RoundResult_UpdateShowResult(RoundResult_GetInstance());
        g_continueChosen=0; g_continueAfterGpClear=0; g_continueAsBattleGuest=0;
        if(g_gameMode==GAMEMODE_GP) mode=0; else if(g_gameMode==GAMEMODE_TA) mode=1; else mode=2;
        int selected=mode;
        if(!scene) switch(selected) {
        case 0: scene=new clResultType00; break;
        case 1: scene=new clResultType01; break;
        case 2: scene=new clResultType02; break;
        }
    }
};
#endif
