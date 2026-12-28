#ifndef CLMNSYSTEM01SINGLE_H
#define CLMNSYSTEM01SINGLE_H

#include "game/clsound/ClSound.h"
/*
 * 0x8020BD68..0x8020C650: grand prix menu scene (same menuFactory state
 * machine as the battle menu, plus the class / cup preselect).
 */

#include "game/FlowScene.h"

/* Scene object with a done flag (base vtable __vt__16clSceneInterface). */
#include "game/types/clSceneInterface.h"
#include "game/types/clSceneInterface.h"

#include "game/types/clMnSetting.h"
#include "game/types/MenuFactoryId.h"

#include "game/types/PlayerData.h"


#include "game/types/clMenuInput.h"

#include "game/clMnLabel.h"
extern "C" {
#include "game/clGame.h"
extern int g_cardMode;
void card_force_backup_now(void);
bool PlayerData_IsUraUnlocked(PlayerData *pd, int ccClass);
clMnTaskInterface *clMnBackTask_Create(int id);
#include "game/clMnSetting.h"
struct clSceneInterface;
struct clSceneInterface *clMnCard_Create(void);
clSceneInterface *clEzNamCam2_Create(int player, int mode);
clSceneInterface *clCSSceneCardBrowse_Create(void);
#include "game/SpriteHandle.h"
#include "game/BootDispatcher.h"
unsigned char Sci2Card_IsCardInReader(void);
int Sci2Card_GetUnpackStatusCode(void);
}

static inline void SetCC(bool on) {
    clMnSetting *m = clMnSetting_GetInstance();
    m->classChosen = on;
}

static inline void SetMode(int mode) {
    clMnSetting_GetInstance()->mode = mode;
}

static inline void SetCup(int cup) {
    if (cup < 1) {
        cup = 1;
    }
    while (cup >= 9) {
        cup -= 8;
    }
    clMnSetting_GetInstance()->SetCup(cup);
}

struct clMnSystem01Single : clSceneInterface {
    std::auto_ptr<clMnTaskManager> list;
    std::auto_ptr<clIntCounter> fade;
    clSceneInterface *task;
    int state;
    int pad_18;
    clMnSystem01Single();
    ~clMnSystem01Single();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void OnTaskDone(int st);
    /* The mode is known already: go on to the class and cup menus. */
    void KeepMode() {
        state = MNFACTORY_CLASS;
        SetMode(g_gameMode);
    }
    void SelectFirstState() {
        if (CardRwAvailable_Get() && !CardRwOff_Get()) {
            state = MNFACTORY_CARD;
        } else {
            state = 2;
        }
    }
    void Factory(int id, int mode, int chara) {
        switch (id) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        case 12:
            break;
        case MNFACTORY_CARD:
            task = clMnCard_Create();
            break;
        case MNFACTORY_CARD_BROWSE:
            clMnLabel_Select(0xF);
            task = clCSSceneCardBrowse_Create();
            break;
        case MNFACTORY_NAMCAM:
            if (fade->Value() == 0xFF) {
                fade->Set(0, 0, 1);
                task = clEzNamCam2_Create(chara, 0);
            }
            break;
        case MNFACTORY_CLASS:
            if (PlayerData_IsUraUnlocked(&g_playerData, g_ccClass) == 1) {
                SetCC(true);
            } else {
                SetCC(false);
            }
            break;
        default:
            task = 0;
            break;
        }
    }
};


#endif
