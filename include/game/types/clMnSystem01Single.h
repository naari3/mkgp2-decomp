#ifndef CLMNSYSTEM01SINGLE_H
#define CLMNSYSTEM01SINGLE_H
/*
 * 0x8020BD68..0x8020C650: grand prix menu scene (same menuFactory state
 * machine as the battle menu, plus the class / cup preselect).
 */

#include "game/FlowScene.h"

/* Scene object with a done flag (base __vt__9clCGameKP __vt__16clSceneInterface). */
#include "game/types/SceneBase.h"
#include "game/types/clSceneInterface.h"

struct FlowMgrInfo {
    char pad000[0x164];
    int chara;
    int pad168;
    int mode;
    char pad170[0x197 - 0x170];
    unsigned char ccSelected;
};

#include "game/types/PlayerData.h"

#include "game/types/SyncSlot.h"

#include "game/types/InputImpl.h"

extern "C" {
extern PlayerData g_playerData;
extern int g_ccClass;
extern int g_gameMode;
extern int g_cupId;
extern int lbl_806D1A30;
void card_force_backup_now(void);
unsigned char PlayerData_AllCupsCleared3rd(PlayerData *pd, int ccClass);
void fn_801FE3B4(FlowMgrInfo *mgr, int cup);
int clMnLabel_Select(int sel);
extern const char lbl_803C3544[];
extern void *lbl_803FDF28[];
extern void *lbl_803FDF40[];
void *Alloc(unsigned long size);
void DebugPrintf(const char *fmt, ...);
SyncSlot *SyncSlot_GetRecv(void);
SyncSlot *SyncSlot_GetHostSend(void);
void ClSound_PlayBgmStream(int slot, int id);
int ClSound_GetBgmVolume(void);
void clStream_setVolume(int slot, int vol);
void clMnLabelManager_Update(void);
void clMnLabelManager_Free(void);
void clMnLabelManager_Load(int arg);
int clMnLabel_Add(int cur);
clMnTaskInterface *clMnBackTask_Create(int arg);
void clMnTaskManager_Kill(FlowSceneList *list, int id);
int TweenI_GetValue(clIntCounter *t);
void TweenI_Set(clIntCounter *t, int from, int to, short dur);
FlowMgrInfo *clMnSetting_GetInstance(void);
void clMnCardInfo_CopyName(FlowMgrInfo *mgr, PlayerData *pd);
SceneBase *clMnCard_Create(void);
SceneBase *clEzNamCam2_Create(int chara, int arg);
SceneBase *clCSSceneCardBrowse_Create(void);
void SpriteHandle_DrawAllLayersThunk2(void);
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
unsigned char ServiceEnable_Get(void);
unsigned char ServiceValue_Get(void);
unsigned char Sci2Card_GetByteFlag1224(void);
int Sci2Card_GetUnpackStatusCode(void);
}

static inline void SetCC(bool on) {
    FlowMgrInfo *m = clMnSetting_GetInstance();
    m->ccSelected = on;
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
    fn_801FE3B4(clMnSetting_GetInstance(), cup);
}

struct clMnSystem01Single : clSceneInterface {
    VHolder<FlowSceneList> list;
    VHolder<clIntCounter> fade;
    SceneBase *task;
    int state;
    int pad_18;
    clMnSystem01Single();
    ~clMnSystem01Single();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void OnTaskDone(int st);
    void Factory() {
        int chara;
        int mode;
        int id = state;
        if (task == 0) {
            mode = clMnSetting_GetInstance()->mode;
            chara = clMnSetting_GetInstance()->chara;
            switch (id) {
            case 0:
            case 2:
            case 3:
            case 4:
            case 6:
            case 12:
                break;
            case 1:
                task = clMnCard_Create();
                break;
            case 5:
                clMnLabel_Select(0xF);
                task = clCSSceneCardBrowse_Create();
                break;
            case 7:
                if (TweenI_GetValue(fade.p) == 0xFF) {
                    TweenI_Set(fade.p, 0, 0, 1);
                    task = clEzNamCam2_Create(chara, 0);
                }
                break;
            case 11:
                if (PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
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
    }
};


#endif
