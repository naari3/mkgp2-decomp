#ifndef GAME_TYPES_CLRESULT_H
#define GAME_TYPES_CLRESULT_H
#include "game/types/clJobRunner.h"
#include "game/MenuModeLane_private.h"
#include "game/HudFlowPrivate.h"
/* The three result flows (types/clResultType0N.h). Seen opaque here: the
 * full headers give clResultInterface two different private bases and cannot
 * be included together. */
struct clResultType00 { char opaque[0x18]; clResultType00(); };
struct clResultType01 { char opaque[0x18]; clResultType01(); };
struct clResultType02 { char opaque[0x18]; clResultType02(); };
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
    clSceneInterface *scene;
    CreditHud *display;
    clResult() {
        mode=0; scene=0;
        display=new CreditHud(0);
        CupRoundTable_GetInstance(); CardSession_Reset();
        PlayerData_SetVariant(&g_playerData,g_characterId);
        SetKartVariantOnPlayer(&g_playerData,g_kartVariant);
        RoundResult_UpdateShowResult(RoundResult_GetInstance());
        g_continueChosen=0; lbl_806D17F2=0; lbl_806D17F1=0;
        if(g_gameMode==0) mode=0; else if(g_gameMode==1) mode=1; else mode=2;
        int selected=mode;
        if(!scene) switch(selected) {
        case 0: scene=(clSceneInterface *)new clResultType00; break;
        case 1: scene=(clSceneInterface *)new clResultType01; break;
        case 2: scene=(clSceneInterface *)new clResultType02; break;
        }
    }
};
#endif
