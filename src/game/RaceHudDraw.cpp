/* Deferred generation: definitions are in reverse target-address order. */
#include "game/singleton.h"
#include "game/types/clResultType01.h"
#include "game/RaceHudMethodsPrivate.h"
clResultInterface::clResultInterface() : state(RESULT_NONE),child(0) {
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
    SpriteHandle_TeardownHook(); PcbLink_GetInstance()->SetStatus(0);
    PcbLink_Destroy(); FlashFx_Destroy(); ItemDisplay_Destroy();
}
void clResultInterface::Update() {
    if(GetInput()) { InputState *in=g_pInputState; CGameCoin_ProcessInput(SINGLETON_INSTANCE(in)); }
    if(!this->done) {
        FlashFx_Update(g_flashFx);
        ItemDisplay_Update(ItemDisplay_GetOrCreate());
        if(!this->child) {
            if(this->state == RESULT_NONE) this->done=1;
            else this->Enter(this->state);
        }
        if(this->child) {
            if(!this->child->done) this->child->Update();
            else this->Leave(this->state);
        }
        if(HasEjectTask()) {
            if(this->child) this->Leave(this->state);
            this->state=RESULT_CARD_EJECT;
        }
        UpdateScenes();
        StatusOutput_Update(PcbLink_GetInstance());
    }
}
void clResultInterface::Draw() {
    if (!this->done) {
        FlashFx_Draw(g_flashFx);
        if (this->child && !this->child->done) this->child->Draw();
        ItemDisplay_Draw(ItemDisplay_GetOrCreate());
        clTimerDisp *msg=g_flowCardFader ? g_flowCardFader : (g_flowCardFader=new clTimerDisp);
        clTimerDisp_Draw(msg);
        DrawScenes();
        for(int i=0;i<=7;++i) { SpriteHandle_DrawSingleLayer(i); PreviewModel_RenderLayer(i); }
    }
}
