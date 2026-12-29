#ifndef GAME_TYPES_CLRESULT_H
#define GAME_TYPES_CLRESULT_H

#include "game/clFlow.h"
#include "game/types/clJobRunner.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/InputJumpMode.h"
#include "game/clYokome.h"
#include "game/CupRoundTable.h"
#include "game/SpriteHandle.h"
#include "game/clRom.h"
#include "game/types/operator_new.h"

extern "C++" {
}
#include "game/types/clResultType00.h"
#include "game/types/clResultType02.h"
#include "game/CardSession.h"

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
        CupRoundTable::GetInstance(); CardSession_Reset();
        g_playerData.SetLastCharacter(g_characterId);
        g_playerData.SetLastKart(g_kartVariant);
        (RoundResult_GetInstance())->UpdateShowResult();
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
