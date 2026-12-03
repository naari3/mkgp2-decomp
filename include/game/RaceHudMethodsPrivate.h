#ifndef GAME_RACEHUDMETHODSPRIVATE_H
#define GAME_RACEHUDMETHODSPRIVATE_H
#include "game/RaceHudSceneCtorPrivate.h"
/* Dispatch view of the scene prefix; secondary host starts at +8. */
struct HudMethodScene : SceneBase {
    virtual void Slot18(); virtual void Slot1C(); virtual void Slot20();
    virtual void Enter(int); virtual void Leave(int);
    void *host; int hostData; int position; SceneBase *child;
};
extern "C" {
extern void *g_flashFx;
extern void *__vt__17clResultInterface[], *__vt__16clSceneInterface[];
void FlashFx_Draw(void *); void FlashFx_Update(void *);
void ItemDisplay_Draw(void *); void ItemDisplay_Update(void *);
void clTimerDisp_Draw(clTimerDisp *);
void clMnCardT0Interface_DrawOwner(void *); void FlowSceneHost_UpdateScenes(void *);
unsigned char FlowSceneHost_HasEjectTask(void *);
void SpriteHandle_DrawSingleLayer(int); void PreviewModel_RenderLayer(int);
void CGameCoin_ProcessInput(InputState *);
void StatusOutput_Update(void *); void clTimerDisp_dtor(clTimerDisp *,int);
void fn_8011F86C(); void PcbLink_Destroy(); void FlashFx_Destroy();
void ItemDisplay_Destroy(); void __dt__14clCardErrCheckFv(void *,int);
void MemoryManager_TimedFree(void *);
}
#endif
