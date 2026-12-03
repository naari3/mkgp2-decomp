/* Deferred generation: definitions are in reverse target-address order. */
#include "game/singleton.h"
#include "game/types/clResultType01.h"
#include "game/RaceHudMethodsPrivate.h"
clResultInterface::clResultInterface() : state(-1),child(0) {
    if(!GetInput()) CreateHudInput();
    if(GetInput()) {
        InputState *in=GetInput();
        in->enabled=1; in->held=0; in->edge=0;
    }
    PcbLink_GetInstance();
    PcbLink_GetInstance()->SetEnabled(1);
    PcbLink_GetInstance()->SetStatus(1);
    FlashFx_GetInstance();
    ItemDisplay_GetOrCreate();
    g_flowCardFader ? g_flowCardFader : (g_flowCardFader=new clTimerDisp);
}
clResultInterface::~clResultInterface() {
    if(g_flowCardFader) { clTimerDisp_dtor(g_flowCardFader,1); g_flowCardFader=0; }
    fn_8011F86C(); PcbLink_GetInstance()->SetStatus(0);
    PcbLink_Destroy(); FlashFx_Destroy(); ItemDisplay_Destroy();
}
void clResultInterface::Update() {
    if(GetInput()) { InputState *in=g_pInputState; CGameCoin_ProcessInput(SINGLETON_INSTANCE(in)); }
    if(!this->done) {
        FlashFx_Update(g_flashFx);
        ItemDisplay_Update(ItemDisplay_GetOrCreate());
        if(!this->child) {
            if(this->state == -1) this->done=1;
            else this->Enter(this->state);
        }
        if(this->child) {
            if(!((SceneBase *)this->child)->done) ((SceneBase *)this->child)->Update();
            else this->Leave(this->state);
        }
        if(FlowSceneHost_HasEjectTask(&static_cast<ResultListOwner &>(*this))) {
            if(this->child) this->Leave(this->state);
            this->state=7;
        }
        FlowSceneHost_UpdateScenes(&static_cast<ResultListOwner &>(*this));
        StatusOutput_Update(PcbLink_GetInstance());
    }
}
void clResultInterface::Draw() {
    if (!this->done) {
        FlashFx_Draw(g_flashFx);
        if (this->child && !((SceneBase *)this->child)->done) ((SceneBase *)this->child)->Draw();
        ItemDisplay_Draw(ItemDisplay_GetOrCreate());
        clTimerDisp *msg=g_flowCardFader ? g_flowCardFader : (g_flowCardFader=new clTimerDisp);
        clTimerDisp_Draw(msg);
        clMnCardT0Interface_DrawOwner(&static_cast<ResultListOwner &>(*this));
        for(int i=0;i<=7;++i) { SpriteHandle_DrawSingleLayer(i); PreviewModel_RenderLayer(i); }
    }
}
