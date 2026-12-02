/*
 * 0x8020C650..0x8020C974: card menu root scene. Picks the battle or the grand
 * prix menu, runs it, then copies the chosen settings back out.
 */

#include "game/FlowScene.h"

#include "game/types/clMnSystem01.h"

struct FlowMgrInfo {
    char pad000[0x164];
    int chara;
    int pad168;
    int mode;
    int roundIndex;
    int cup;
    int longRound;
    int reverse;
    int variant;
    int pad184;
    int items[3];
};

extern "C" {
extern int g_localPcbRole;
FlowMgrInfo *clMnSetting_GetInstance(void);
void clMnLabelManager_Draw(void);
void SpriteHandle_DrawAllLayersThunk2(void);
void ModelBank_Destroy(void);
void ModelBank_GetInstance(void);
void ItemModelSet_Destroy(void);
void ItemModelSet_GetInstance(void);
unsigned char PcbSyncTable_MyFlagIsSet(void);
clSceneInterface *clMnSystem01Battle_Create(void);
clSceneInterface *clMnSystem01Single_Create(void);
}

clMnSystem01::clMnSystem01() : task(0) {
    ModelBank_GetInstance();
    ItemModelSet_GetInstance();
    if (g_localPcbRole > 1 || PcbSyncTable_MyFlagIsSet() > 1) {
        mode = 2;
        clMnSetting_GetInstance()->mode = mode;
    } else {
        mode = 0;
        clMnSetting_GetInstance()->mode = mode;
    }
    if (clMnSetting_GetInstance()->mode == 2) {
        task = clMnSystem01Battle_Create();
    } else {
        task = clMnSystem01Single_Create();
    }
}

clMnSystem01::~clMnSystem01() {
    ItemModelSet_Destroy();
    ModelBank_Destroy();
}

extern "C" clMnSystem01 *clMnSystem01_Create(void) {
    return new clMnSystem01;
}

void clMnSystem01::Destroy() {
    delete this;
}

void clMnSystem01::Update() {
    if (task != 0) {
        if (!task->done) {
            task->Update();
        } else {
            int i;
            mode = clMnSetting_GetInstance()->mode;
            chara = clMnSetting_GetInstance()->chara;
            cup = clMnSetting_GetInstance()->cup;
            longRound = clMnSetting_GetInstance()->longRound;
            variant = clMnSetting_GetInstance()->variant;
            reverse = clMnSetting_GetInstance()->reverse;
            roundIndex = clMnSetting_GetInstance()->roundIndex;
            for (i = 0; i < 3; i++) {
                items[i] = clMnSetting_GetInstance()->items[i];
            }
            delete task;
            task = 0;
            done = true;
        }
    }
}

void clMnSystem01::Draw() {
    clMnLabelManager_Draw();
    if (task != 0) {
        task->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
}
