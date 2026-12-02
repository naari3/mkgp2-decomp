#ifndef GAME_TYPES_CLRESULT_H
#define GAME_TYPES_CLRESULT_H
#include "game/types/clJobRunner.h"
#include "game/MenuModeLane_private.h"
#include "game/HudFlowPrivate.h"
struct HudModeDisplay { char opaque[0x1c]; HudModeDisplay(int); };
struct HudModeOther { char opaque[0x18]; HudModeOther(); };
struct HudModeLast { char opaque[0x18]; HudModeLast(); };
extern "C" {
extern unsigned char lbl_806D17F1, lbl_806D17F2;
void CupRoundTable_GetInstance(); void CardSession_Reset();
void PlayerData_SetVariant(PlayerData *,int); void SetKartVariantOnPlayer(PlayerData *,int);
}
struct clResult : clJobRunner {
    virtual int Update();
    virtual void Draw();
    virtual ~clResult();
    int mode;
    SceneBase *scene;
    HudModeDisplay *display;
    clResult() {
        mode=0; scene=0;
        display=new HudModeDisplay(0);
        CupRoundTable_GetInstance(); CardSession_Reset();
        PlayerData_SetVariant(&g_playerData,g_characterId);
        SetKartVariantOnPlayer(&g_playerData,g_kartVariant);
        RoundResult_UpdateShowResult(RoundResult_GetInstance());
        g_continueChosen=0; lbl_806D17F2=0; lbl_806D17F1=0;
        if(g_gameMode==0) mode=0; else if(g_gameMode==1) mode=1; else mode=2;
        int selected=mode;
        if(!scene) switch(selected) {
        case 0: scene=(SceneBase *)new HudFlow; break;
        case 1: scene=(SceneBase *)new HudModeOther; break;
        case 2: scene=(SceneBase *)new HudModeLast; break;
        }
    }
};
#endif
