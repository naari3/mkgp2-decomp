#ifndef CLMNSYSTEM01BATTLE_H
#define CLMNSYSTEM01BATTLE_H
/*
 * 0x8020B4F8..0x8020BD68: battle menu scene (menuFactory state machine that
 * spawns the card / character select sub scenes and fades the screen).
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
};

#include "game/types/PlayerData.h"

#include "game/types/SyncSlot.h"

#include "game/types/InputImpl.h"

extern "C" {
extern PlayerData g_playerData;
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
void SpriteHandle_DrawAllLayersThunk2(void);
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
unsigned char ServiceEnable_Get(void);
unsigned char ServiceValue_Get(void);
unsigned char Sci2Card_GetByteFlag1224(void);
int Sci2Card_GetUnpackStatusCode(void);
}

static inline void CreateInputState() {
    InputImpl *p = (InputImpl *)Alloc(0x28);
    if (p != 0) {
        p->vt = lbl_803FDF28;
        g_pInputState = (InputState *)p;
        p->vt = lbl_803FDF40;
        p->enabled = 0;
        p->flag5 = 1;
        p->flag6 = 1;
        p->fields[0] = 0;
        p->fields[1] = 0;
        p->fields[2] = 0;
        p->fields[3] = 0;
        p->fields[4] = 0;
        p->fields[5] = 0;
        p->fields[6] = 0;
        p->fields[7] = 0;
    }
}

struct clMnSystem01Battle : clSceneInterface {
    VHolder<FlowSceneList> list;
    VHolder<clIntCounter> fade;
    SceneBase *task;
    int state;
    bool bgmStarted;
    clMnSystem01Battle();
    ~clMnSystem01Battle();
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
            DebugPrintf("== BATTLE ========= menuFactory(%d) mode %d, chara %d\n", id, mode, chara);
            switch (id) {
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 11:
            case 12:
                break;
            case 1:
                task = clMnCard_Create();
                break;
            case 7:
                if (TweenI_GetValue(fade.p) == 0xFF) {
                    TweenI_Set(fade.p, 0, 0, 1);
                    task = clEzNamCam2_Create(chara, 1);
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
