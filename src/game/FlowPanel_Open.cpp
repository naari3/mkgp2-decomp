#include "game/FlowKartSetup_private.h"

static inline void ShowPanelIcon(ResCtrl *icon, FKPosition position) {
    /* fakematch (permuter): preserve the separate Y-coordinate load.
     * natural: FKShowIcon(icon, position). */
    float y = static_cast<const volatile float &>(position.y);
    icon->Show(position.x, y, lbl_806DA1C0);
}

extern "C" unsigned char FlowPanel_Open(FKSetupPanel *self, const FKPanelEntry *entry) {
    int i;
    if (self->state != 0) {
        memcpy(&self->pending,entry,0x1C);
        self->otherKind=-1;
        self->queued=0;
        return 0;
    }
    self->kind=-1;
    self->state=1;
    self->timer=0;
    self->alpha=0;
    self->mode=entry->mode;
    if (self->labelA) Sprite_SetupAnim(self->labelA,0x10,1,0);
    else self->labelA=new FKPanelSprite(0x10,1,0);
    self->labelA->SetPosition(lbl_8039FC60[0].x,lbl_8039FC60[0].y);
    self->labelA->layer=self->layer;
    TexMgr_SetTexture(self->texts[0],entry->text[0]);
    TexMgr_SetTexture(self->texts[1],entry->text[1]);
    TexMgr_SetTexture(self->texts[2],entry->text[2]);
    for(i=0;i<3;++i) TexMgr_SetAlign(self->texts[i],entry->mode);
    if (entry->mode==1) {
        FKPlaceText(self->texts[0],
                    FKTextOffset(lbl_8039FC60[0].x, lbl_8039FC60[0].y, lbl_8039FC60[1]));
        FKPlaceText(self->texts[1],
                    FKTextOffset(lbl_8039FC60[0].x, lbl_8039FC60[0].y, lbl_8039FC60[2]));
        FKPlaceText(self->texts[2],lbl_8039FC60[0]+lbl_8039FC60[3]);
    } else {
        FKPlaceText(self->texts[0],
                    FKTextOffset(lbl_8039FC60[0].x, lbl_8039FC60[0].y, lbl_8039FC60[4]));
        FKPlaceText(self->texts[1],
                    FKTextOffset(lbl_8039FC60[0].x, lbl_8039FC60[0].y, lbl_8039FC60[5]));
        FKPlaceText(self->texts[2],lbl_8039FC60[0]+lbl_8039FC60[6]);
    }
    float scale;
    if (isJapanese() == 0) scale=lbl_806DA1B0; else scale=lbl_806DA1BC;
    for(i=0;i<3;++i) {
        TexMgr_SetScale(self->texts[i],scale,scale);
        TexMgr_ApplyAlign(self->texts[i]);
        self->texts[i]->color=0xFFFFFF00;
    }
    ResCtrl_Clear(self->icons[1]);
    self->icons[1]->resId=entry->resource[1];
    FKShowIcon(self->icons[1],lbl_8039FC60[0]+lbl_8039FC60[7]);
    self->icons[0]->resId=0x1E86;
    ShowPanelIcon(self->icons[0], lbl_8039FC60[0]+lbl_8039FC60[9]);
    ResCtrl_Clear(self->icons[2]);
    self->icons[2]->resId=entry->resource[0];
    FKShowIcon(self->icons[2],lbl_8039FC60[0]+lbl_8039FC60[8]);
    self->iconMode=entry->state;
    if (self->iconMode==2) FKShowIcon(self->icons[1],lbl_8039FC60[0]+lbl_8039FC60[9]);
    if (entry->state==3) {
        if (self->labelB) Sprite_SetupAnim(self->labelB,0x19,1,0);
        else self->labelB=new FKPanelSprite(0x19,1,0);
        SpriteAnim_SetFlag(self->labelB,1);
        self->labelB->layer=6;
        self->labelB->SetPosition(lbl_8039FC60[0]+lbl_8039FC60[7]);
    }
    if (self->kind==13) self->icons[1]->SetScale(lbl_806DA1B0);
    fn_801FE1D4();
    return 1;
}
