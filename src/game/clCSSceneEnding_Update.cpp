#include "game/clCSSceneEnding_private.h"
#include "game/resultscene_private.h"
extern "C" {
extern PlayerData g_playerData;
extern int g_characterId; /* g_ccClass: PlayerDataProgressPrivate.h */
extern const float lbl_806D866C,lbl_806D8670,lbl_806D8674,lbl_806D8678,lbl_806D867C,lbl_806D8680;
extern int EndingIntroSpriteIds[];
unsigned char IsCardValid(); unsigned char PlayerData_AllCupsCleared3rd(PlayerData *,int);
void SoundMgr_Play(int); void SpriteHandle_ResetAll(); void clCSPartsPlatform_Spawn(void *,int,int);
void GXDrawDone();
void Sprite_CreateWithParams(void *,int,int,float,float,float,float,float,float);
}
inline ResultParamsSprite::ResultParamsSprite() {
    float size = lbl_806D8674;
    float alpha = lbl_806D8678;
    Sprite_CreateWithParams(this,0x99,1,lbl_806D866C,lbl_806D8670,size,size,alpha,alpha);
}
inline clMessageTask::clMessageTask(int i) : idx(i), timer(0), phase(0), done(0), sprite(new ResultParamsSprite) {
    message.Show(lbl_806D866C,lbl_806D8670,lbl_806D8674);
    if (idx%2 == 0) { message.resId=0x179f; SoundMgr_Play(0x20); }
    else { message.resId=0x17a0; SoundMgr_Play(0x21); }
    message.SetColor(0xffffff00);
}
inline clAccoladeTask::clAccoladeTask(int i) {
    SpriteHandle_ResetAll(); idx=i; stage=0; timer=lbl_806D8678; drawPending=0;
    sound=0x1f; soundStarted=0;
    confetti=new ConfettiField;
    platform=new clCSPartsPlatform(0);
    clCSPartsPlatform_Spawn(platform,0,g_characterId);
    sprite=new ResultPopupSprite(EndingIntroSpriteIds[i],1,0);
    dim.mode=2; dim.SetSize(lbl_806D867C,lbl_806D8680);
    dim.Show(lbl_806D866C,lbl_806D8670,lbl_806D8674); dim.SetColor(0);
    fade.mode=2; fade.SetSize(lbl_806D867C,lbl_806D8680);
    fade.Show(lbl_806D866C,lbl_806D8670,lbl_806D8674); fade.SetColor(0xff);
}
/* Run the tasks of the ending one after another (see types/clCSSceneEnding.h). */
void clCSSceneEnding::Update() {
    if(done) return;
    if(!task) {
        if(!IsCardValid()) {
            switch(state) {
            case 0: task=new clStaffrollTask(cup); break;
            case 1:
                if(cup%2 == 0) {
                    if(PlayerData_AllCupsCleared3rd(&g_playerData,g_ccClass)==1) task=new clMessageTask(cup);
                    else ++state;
                } else ++state;
                break;
            default: done=1; break;
            }
        } else {
            switch(state) {
            case 0: task=new clAccoladeTask(cup); break;
            case 1: task=new clStaffrollTask(cup); break;
            case 2: task=new clMessageTask(cup); break;
            default: done=1; break;
            }
        }
    } else {
        if(task->IsFinished()) {
            GXDrawDone(); delete task; task=0; ++state;
        } else task->Update();
    }
}
