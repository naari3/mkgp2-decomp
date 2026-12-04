/* FlowPanel: the three-line text panel of the flow screens (kart select and
 * friends), 0x801D8DF8..0x801DA1C4 in address order: SetText, SetPos, SetLayer, Close,
 * Open, clFlowKart_SetupTextLayout, Draw, Update, Destroy, ctor.
 * Joined 2026-12-04 from nine units that share one float pool; all of them
 * build the same under GC/2.6 (only Open needed it as a unit). The C pieces
 * (SetLayer, Destroy) are extern "C" functions in C++ regions. */
#pragma cplusplus on
#include "game/types/FlowPanel.h"
#include "game/types/TextManager.h"

extern "C" void TexMgr_SetTexture(TextManager *tex, const char *fmt, ...);

extern "C" void FlowPanel_SetText(FlowPanel *self, const char *text, int idx) {
    TexMgr_SetTexture(self->texts[idx], text);
}
#pragma cplusplus reset

#pragma cplusplus on
#include "game/FlowKartPosition_private.h"

static inline void SetPanelIconPosition(ResCtrl *icon, FKPosition position) {
    icon->flag = 1;
    icon->x = position.x;
    /* fakematch (permuter): keep this Y load in its own local register.
     * natural: icon->y = position.y. */
    float y = static_cast<const volatile float &>(position.y);
    icon->y = y;
    icon->z = 1.0f;
}

extern "C" void FlowPanel_SetPos(FlowPanel *self, float x, float y) {
    if (self->labelA) FKSetSpritePos(self->labelA,x,y);
    if (self->mode == 1) {
        FKPlaceText(self->texts[0],FKTextOffset(x,y,lbl_8039FC60[1]));
        FKPlaceText(self->texts[1],FKTextOffset(x,y,lbl_8039FC60[2]));
        FKPlaceText(self->texts[2], FKOffset(x,y,lbl_8039FC60[3]));
    } else {
        FKPlaceText(self->texts[0],FKTextOffset(x,y,lbl_8039FC60[4]));
        FKPlaceText(self->texts[1],FKTextOffset(x,y,lbl_8039FC60[5]));
        FKPlaceText(self->texts[2], FKOffset(x,y,lbl_8039FC60[6]));
    }
    SetPanelIconPosition(self->icons[1], FKOffset(x,y,lbl_8039FC60[7]));
    SetPanelIconPosition(self->icons[0], FKOffset(x,y,lbl_8039FC60[9]));
    FKShowIconAt(self->icons[2],FKOffset(x,y,lbl_8039FC60[8]));
    if (self->iconMode == 2) FKShowIconAt(self->icons[1],FKOffset(x,y,lbl_8039FC60[9]));
    if (self->iconMode == 3) FKSetSpritePos(self->labelB,FKOffset(x,y,lbl_8039FC60[7]));
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
/* FlowPanel (types/FlowPanel.h): set the layer of the panel and of its
 * label sprite. */
#include "game/types/FlowPanel.h"
#include "game/types/Sprite.h"

extern "C" void FlowPanel_SetLayer(FlowPanel *self, int v) {
    Sprite *p;
    self->layer = v;
    p = self->labelA;
    if (p != 0) {
        p->layer = self->layer;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p) throw();

#include "game/types/TextManager.h"

extern "C" {
void Sprite_SetupAnim(Sprite *sprite, int anim, int loop, int flags);
void Sprite_SetAnimTime(Sprite *sprite, float time);
void TexMgr_SetTexture(TextManager *tex, const char *fmt, ...);
void ResCtrl_Clear(struct ResCtrl *icon);
void SpriteAnim_Release(Sprite *label);
void UiSE_PanelClose(void);
extern const char lbl_806DA1AC[1];
}

extern "C" void FlowPanel_Close(FlowPanel *self) {
    int i;

    if (self->state == 0 || self->state == 3) {
        return;
    }
    self->state = 3;
    self->timer = 0;
    self->alpha = 0x80;
    self->layout = -1;
    if (self->labelA != 0) {
        Sprite_SetupAnim(self->labelA, 0xF, 1, 0);
    } else {
        self->labelA = new Sprite(0xF, 1, 0);
    }
    Sprite_SetAnimTime(self->labelA, 0.0f);
    self->labelA->layer = self->layer;
    for (i = 0; i < 3; i++) {
        TexMgr_SetTexture(self->texts[i], lbl_806DA1AC);
        self->texts[i]->color = -0x100;
    }
    ResCtrl_Clear(self->icons[1]);
    ResCtrl_Clear(self->icons[0]);
    ResCtrl_Clear(self->icons[2]);
    if (self->labelB != 0) {
        SpriteAnim_Release(self->labelB);
    }
    UiSE_PanelClose();
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
#include "game/FlowKartSetup_private.h"

static inline void ShowPanelIcon(ResCtrl *icon, FKPosition position) {
    /* fakematch (permuter): preserve the separate Y-coordinate load.
     * natural: FKShowIcon(icon, position). */
    float y = static_cast<const volatile float &>(position.y);
    icon->Show(position.x, y, lbl_806DA1C0);
}

extern "C" unsigned char FlowPanel_Open(FlowPanel *self, const FlowPanelEntry *entry) {
    int i;
    if (self->state != 0) {
        memcpy(&self->pending,entry,0x1C);
        self->nextLayout=-1;
        self->queued=0;
        return 0;
    }
    self->layout=-1;
    self->state=1;
    self->timer=0;
    self->alpha=0;
    self->mode=entry->mode;
    if (self->labelA) Sprite_SetupAnim(self->labelA,0x10,1,0);
    else self->labelA=new Sprite(0x10,1,0);
    FKSetSpritePos(self->labelA,lbl_8039FC60[0].x,lbl_8039FC60[0].y);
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
        else self->labelB=new Sprite(0x19,1,0);
        SpriteAnim_SetFlag(self->labelB,1);
        self->labelB->layer=6;
        FKSetSpritePos(self->labelB,lbl_8039FC60[0]+lbl_8039FC60[7]);
    }
    if (self->layout==13) self->icons[1]->SetScale(lbl_806DA1B0);
    UiSE_PanelOpen();
    return 1;
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
/* --- owned .rodata 0x8039F1C8..0x8039FC60 (tools/own_data.py) --- */
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ECC8[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ECE0[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ECFC[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ED18[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ED2C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ED40[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ED60[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ED80[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039ED98[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EDB0[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EDC4[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EDDC[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EDF4[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EE0C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EE28[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EE44[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EE5C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EE6C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EE7C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EE94[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EEB8[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EEDC[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EEF8[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EF0C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EF1C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EF30[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EF44[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EF5C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EF78[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EF98[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EFB8[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EFC8[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EFE4[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039EFFC[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F014[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F030[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F04C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F064[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F07C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F094[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F0AC[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F0C0[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F0D8[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F0F0[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F108[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F120[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F134[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F148[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F160[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F174[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F18C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F19C[];
extern "C" char clFlowKart_SetupTextLayout_rodata_8039F1B4[];
extern "C" char lbl_806DA1A8[];
extern "C" const void *const clFlowKart_SetupTextLayout_rodata_8039F1C8[224] = {
    (void *)0x1AEB,
    (void *)0x1D04,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ECC8,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0x1AEB,
    (void *)0x1D04,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ECE0,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1CFC,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ECFC,
    (void *)&lbl_806DA1AC,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1CFC,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ED18,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ED2C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1CFD,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ED40,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0xFFFFFFFF,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ED60,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x3,
    (void *)0xFFFFFFFF,
    (void *)0x1D09,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ED80,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039ED98,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D09,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EDB0,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EDC4,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D03,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EDDC,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EDF4,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EE0C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D03,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EE28,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EE44,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EE5C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D04,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EE6C,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EE7C,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EE94,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EEB8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x18D1,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x2,
    (void *)0xFFFFFFFF,
    (void *)0x18CF,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x2,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EEDC,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EEF8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF0C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF1C,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF30,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF44,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF1C,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF30,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF5C,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF78,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EF98,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EFB8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EFC8,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EFE4,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039EFFC,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F014,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F030,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F04C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F064,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F07C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D04,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F094,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F0AC,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F0C0,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D08,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F0D8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F0F0,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F108,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F120,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F134,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F108,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F148,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F108,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F160,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F134,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F108,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F174,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F18C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F108,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F19C,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F1B4,
    (void *)0x0,
    (void *)0x0
};
extern "C" const char lbl_8039F548[] = "Basic Item";
extern "C" const char lbl_8039F554[] = "Received!";
extern "C" const char lbl_8039F560[] = "Gold Item";
extern "C" const char lbl_8039F56C[] = "Take card.";
extern "C" const char lbl_8039F578[] = "Your old card will";
extern "C" const char lbl_8039F58C[] = "be ejected.";
extern "C" const char lbl_8039F598[] = "Insert Mario card.";
extern "C" const char lbl_8039F5AC[] = "Saving game data.";
extern "C" const char lbl_8039F5C0[] = "Card readers are";
extern "C" const char lbl_8039F5D4[] = "not functional.";
extern "C" const char lbl_8039F5E4[] = "New cards are";
extern "C" const char lbl_8039F5F4[] = "not available";
extern "C" const char lbl_8039F604[] = "Your card must be renewed";
extern "C" const char lbl_8039F620[] = "Card can be renewed";
extern "C" const char lbl_8039F634[] = " during the next game.";
extern "C" const char lbl_8039F64C[] = "Your card cannot";
extern "C" const char lbl_8039F660[] = "be saved since ";
extern "C" const char lbl_8039F670[] = "it is not renewed.";
extern "C" const char lbl_8039F684[] = "Your card has";
extern "C" const char lbl_8039F694[] = "been updated.";
extern "C" const char lbl_8039F6A4[] = "This is a test version card.";
extern "C" const char lbl_8039F6C4[] = "Data cannot be saved since";
extern "C" const char lbl_8039F6E0[] = " this card is test version card.";
extern "C" const char lbl_8039F704[] = "There was no";
extern "C" const char lbl_8039F714[] = "challenging player.";
extern "C" const char lbl_8039F728[] = "Try again with a ";
extern "C" const char lbl_8039F73C[] = "different card.";
extern "C" const char lbl_8039F74C[] = "This card is no longer";
extern "C" const char lbl_8039F764[] = "valid. Try again with a";
extern "C" const char lbl_8039F77C[] = "This card is not valid.";
extern "C" const char lbl_8039F794[] = "Data may be corrupt.";
extern "C" const char lbl_8039F7AC[] = "Try again with a";
extern "C" const char lbl_8039F7C0[] = "Card data load error.";
extern "C" const char lbl_8039F7D8[] = "Check card position";
extern "C" const char lbl_8039F7EC[] = "and try again.";
extern "C" const char lbl_8039F7FC[] = "This card cannot be used.";
extern "C" const char lbl_8039F818[] = "Data transferred.";
extern "C" const char lbl_8039F82C[] = "Start game with out";
extern "C" const char lbl_8039F840[] = "using card.";
extern "C" const char lbl_8039F84C[] = "Please call an attendant.";
extern "C" const char lbl_8039F868[] = "Data save failure.";
extern "C" const char lbl_8039F87C[] = "Card jam.";
extern "C" const char lbl_8039F888[] = "Card printing has failed.";
extern "C" const char lbl_8039F8A4[] = "Card writer error.";
extern "C" const char lbl_8039F8B8[] = "Please confirm card";
extern "C" const char lbl_8039F8CC[] = "R/W connections.";
extern "C" const void *const clFlowKart_SetupTextLayout_rodata_8039F8E0[224] = {
    (void *)0x1AEB,
    (void *)0x1D04,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F548,
    (void *)&lbl_8039F554,
    (void *)0x0,
    (void *)0x0,
    (void *)0x1AEB,
    (void *)0x1D04,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F560,
    (void *)&lbl_8039F554,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1CFC,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F56C,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1CFC,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F578,
    (void *)&lbl_8039F58C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1CFD,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F598,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0xFFFFFFFF,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F5AC,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x3,
    (void *)0xFFFFFFFF,
    (void *)0x1D09,
    (void *)&lbl_8039F5C0,
    (void *)&lbl_8039F5D4,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D09,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F5E4,
    (void *)&lbl_8039F5F4,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D03,
    (void *)&lbl_8039F604,
    (void *)&lbl_8039F620,
    (void *)&lbl_8039F634,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D03,
    (void *)&lbl_8039F64C,
    (void *)&lbl_8039F660,
    (void *)&lbl_8039F670,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D04,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F684,
    (void *)&lbl_8039F694,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F6A4,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_8039F6C4,
    (void *)&lbl_8039F6E0,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x18D1,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x2,
    (void *)0xFFFFFFFF,
    (void *)0x18CF,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x2,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F704,
    (void *)&lbl_8039F714,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F728,
    (void *)&lbl_8039F73C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_8039F74C,
    (void *)&lbl_8039F764,
    (void *)&lbl_8039F73C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F77C,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_8039F794,
    (void *)&lbl_8039F7AC,
    (void *)&lbl_8039F73C,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F7C0,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F7D8,
    (void *)&lbl_8039F7EC,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F77C,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F7FC,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D04,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F818,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D06,
    (void *)&lbl_806DA1A8,
    (void *)&lbl_8039F82C,
    (void *)&lbl_8039F840,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D08,
    (void *)&lbl_806DA1A8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F0D8,
    (void *)&clFlowKart_SetupTextLayout_rodata_8039F0F0,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_8039F84C,
    (void *)&lbl_8039F868,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_8039F84C,
    (void *)&lbl_8039F87C,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_8039F84C,
    (void *)&lbl_8039F888,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_8039F84C,
    (void *)&lbl_8039F8A4,
    (void *)&lbl_806DA1A8,
    (void *)0x0,
    (void *)0x0,
    (void *)0xFFFFFFFF,
    (void *)0x1D00,
    (void *)&lbl_8039F84C,
    (void *)&lbl_8039F8B8,
    (void *)&lbl_8039F8CC,
    (void *)0x0,
    (void *)0x0
};
#include "game/types/Vec2.h"
static inline Vec2 operator+(const Vec2 &a, const Vec2 &b)
{
    Vec2 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    return r;
}
extern "C" {
extern FlowPanelEntry *clFlowKart_SetupTextLayout_data_806CFED0[2];
extern const float lbl_806DA1C8;
int isJapanese(void);
void TexMgr_SetPos(TextManager *tm, float x, float y);
void TexMgr_SetScale(TextManager *tm, float x, float y);
}

extern "C" void clFlowKart_SetupTextLayout(FlowPanel *self, int kind)
{
    if (FlowPanel_Open(self, &clFlowKart_SetupTextLayout_data_806CFED0[isJapanese()][kind]) == 1) {
        self->layout = kind;
    } else {
        self->nextLayout = kind;
    }
    if (isJapanese() == 1 && self->layout == 8) {
        Vec2 p;
        p = ((const Vec2 *)lbl_8039FC60)[0] + ((const Vec2 *)lbl_8039FC60)[4];
        TexMgr_SetPos(self->texts[0], p.x - lbl_806DA1C8, p.y);
        p = ((const Vec2 *)lbl_8039FC60)[0] + ((const Vec2 *)lbl_8039FC60)[5];
        TexMgr_SetPos(self->texts[1], p.x - lbl_806DA1C8, p.y);
        p = ((const Vec2 *)lbl_8039FC60)[0] + ((const Vec2 *)lbl_8039FC60)[6];
        TexMgr_SetPos(self->texts[2], p.x - lbl_806DA1C8, p.y);
        for (int i = 0; i < 3; i++) {
            TexMgr_SetScale(self->texts[i], 0.7f, 0.7f);
        }
    }
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#include "game/types/ResCtrl.h"

extern "C" {
void SpriteHandle_DrawOnce(ResCtrl *rc, int layer);
void SpriteAnim_Draw(void *label);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, void *text, int layer);
}

extern "C" void FlowPanel_Draw(FlowPanel *self) {
    int i;

    if (self->showBg == 1) {
        ResCtrl rc;
        unsigned int color;
        rc.mode = 2;
        rc.width = 640.0f;
        rc.height = 480.0f;
        rc.flag = 1;
        rc.x = 320.0f;
        rc.y = 240.0f;
        rc.z = 1.0f;
        color = (unsigned char)self->alpha;
        rc.colors[0] = color;
        rc.colors[1] = color;
        rc.colors[2] = color;
        rc.colors[3] = color;
        SpriteHandle_DrawOnce(&rc, self->layer);
    }
    if (self->labelA != 0) {
        SpriteAnim_Draw(self->labelA);
    }
    if (self->labelB != 0) {
        SpriteAnim_Draw(self->labelB);
    }
    for (i = 0; i < 3; i++) {
        ResCtrl *icon = self->icons[i];
        if (icon != 0 && self->state == 2 && (int)icon->resId != -1) {
            SpriteHandle_DrawOnce(icon, self->layer);
        }
    }
    {
        void *mgr = TextRenderer_GetInstance();
        for (i = 0; i < 3; i++) {
            TextRenderer_Draw(mgr, self->texts[i], self->layer);
        }
    }
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#include "game/FlowPanelNative.h"
extern "C" {
extern const float lbl_806DA1C0, lbl_806DA1C4, lbl_806DA1C8;
extern const float lbl_806DA1E0, lbl_806DA1E4, lbl_806DA1E8, lbl_806DA1EC;
extern const float lbl_806DA1F0, lbl_806DA1F4;
unsigned char SpriteAnim_IsPlaying(Sprite *);
void SpriteAnim_Release(Sprite *);
void Sprite_SetupAnim(Sprite *, int, int, int);
void Sprite_SetAnimTime(Sprite *, float);
unsigned char Sprite_AdvanceAnim(Sprite *, float);
void UiSE_PanelClose();
unsigned char FlowPanel_Open(FlowPanel *, const FlowPanelEntry *);
}
static inline void ClosePanel(FlowPanel *self) {
    if (self->state != 0 && self->state != 3) {
        self->state = 3;
        self->timer = 0;
        self->alpha = 128;
        self->layout = -1;
        if (self->labelA) Sprite_SetupAnim(self->labelA, 15, 1, 0);
        else self->labelA = new Sprite(15, 1, 0);
        Sprite_SetAnimTime(self->labelA, lbl_806DA1C4);
        self->labelA->layer = self->layer;
        for (int i = 0; i < 3; i++) {
            TexMgr_SetTexture(self->texts[i], lbl_806DA1AC);
            self->texts[i]->color = 0xFFFFFF00;
        }
        ResCtrl_Clear(self->icons[1]);
        ResCtrl_Clear(self->icons[0]);
        ResCtrl_Clear(self->icons[2]);
        if (self->labelB) SpriteAnim_Release(self->labelB);
        UiSE_PanelClose();
    }
}
extern "C" void FlowPanel_Update(FlowPanel *self, unsigned char pressed) {
    switch (self->state) {
    case 0: self->timer = 0; break;
    case 1:
        if (self->timer <= 10) {
            self->alpha = (int)(lbl_806DA1E0 * (self->timer / lbl_806DA1C8));
        }
        if (self->timer >= 8) {
            float t = ((float)self->timer - 8.0f) * lbl_806DA1E8;
            if (t > 1.0f) t = 1.0f;
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(lbl_806DA1EC * t), 0, 24, 31);
            self->texts[0]->color = c;
            self->texts[1]->color = c;
            self->texts[2]->color = c;
        }
        if (!SpriteAnim_IsPlaying(self->labelA)) {
            self->state = 2;
            self->timer = 0;
            SpriteAnim_Release(self->labelA);
            self->icons[0]->resId = 0x1E86;
            self->texts[0]->color = -1;
            self->texts[1]->color = -1;
            self->texts[2]->color = -1;
        }
        break;
    case 2:
        if ((self->timer >= 180 || pressed) && self->autoClose == 1) ClosePanel(self);
        break;
    case 3:
        if (self->timer <= 15) {
            self->alpha = (int)(lbl_806DA1E0 * (lbl_806DA1C0 - self->timer / lbl_806DA1F0));
        }
        {
            float t = 1.0f - self->timer / lbl_806DA1F0;
            if (t < 0.0f) t = 0.0f;
            unsigned int c = __rlwimi(0xFFFFFF00, (int)(lbl_806DA1EC * t), 0, 24, 31);
            self->texts[0]->color = c;
            self->texts[1]->color = c;
            self->texts[2]->color = c;
        }
        if (!SpriteAnim_IsPlaying(self->labelA) || self->timer >= 20) {
            self->state = 0;
            self->timer = 0;
            SpriteAnim_Release(self->labelA);
            if (self->queued == 1) {
                FlowPanel_Open(self, &self->pending);
                self->layout = self->nextLayout;
                self->nextLayout = -1;
                self->queued = 0;
                self->pending.resource[0] = 0;
                self->pending.resource[1] = 0;
                self->pending.text[0] = lbl_806DA1AC;
                self->pending.text[1] = lbl_806DA1AC;
                self->pending.text[2] = lbl_806DA1AC;
                self->pending.mode = 0;
                self->pending.state = -1;
            }
        }
        break;
    }
    if (self->labelA) Sprite_AdvanceAnim(self->labelA, lbl_806DA1F4);
    if (self->labelB) Sprite_AdvanceAnim(self->labelB, lbl_806DA1F4);
    self->timer++;
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
extern "C" void MemoryManager_TimedFree(void *);
extern "C" void Sprite_Destroy(void *sprite, int arg);

static inline void FreeBuffer(void *p) {
    if (p != 0) {
        MemoryManager_TimedFree(p);
    }
}

extern "C" void *FlowPanel_Destroy(FlowPanel *self, short flag) {
    int i;

    if (self != 0) {
        if (self->labelB != 0) {
            Sprite_Destroy(self->labelB, 1);
            self->labelB = 0;
        }
        if (self->labelA != 0) {
            Sprite_Destroy(self->labelA, 1);
            self->labelA = 0;
        }
        for (i = 0; i < 3; i++) {
            if (self->icons[i] != 0) {
                FreeBuffer(self->icons[i]);
                self->icons[i] = 0;
            }
        }
        for (i = 0; i < 3; i++) {
            if (self->texts[i] != 0) {
                FreeBuffer(self->texts[i]);
                self->texts[i] = 0;
            }
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
#pragma pop
#pragma cplusplus reset

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
extern "C" {
extern const float lbl_806DA1B0, lbl_806DA1B4, lbl_806DA1B8, lbl_806DA1BC;
}
static inline void InitIcons(FlowPanel *panel) {
    FlowPanel *cursor = panel;
    panel->state = 0;
    panel->layout = 0;
    panel->timer = 0;
    panel->alpha = 0;
    panel->layer = 5;
    panel->showBg = 0;
    panel->autoClose = 1;
    panel->labelB = 0;
    panel->labelA = 0;
    for (int i = 0; i < 3; i++) {
        cursor->icons[0] = new ResCtrl;
        cursor = (FlowPanel *)((char *)cursor + sizeof(ResCtrl *));
    }
}

FlowPanel::FlowPanel() {
    InitIcons(this);
    float scale;
    float spacing;
    spacing = lbl_806DA1B0;
    scale = lbl_806DA1B4;
    if (isJapanese()) {
        scale = lbl_806DA1B8;
        spacing = lbl_806DA1BC;
    }
    for (int i = 0; i < 3; i++) {
        texts[i] = new TextManager;
        TexMgr_SetTexture(texts[i], lbl_806DA1AC);
        texts[i]->advance = scale;
        texts[i]->font = 1;
        TexMgr_SetScale(texts[i], spacing, spacing);
    }
    nextLayout = -1;
    queued = 0;
    pending.resource[0] = 0;
    pending.resource[1] = 0;
    pending.text[0] = lbl_806DA1AC;
    pending.text[1] = lbl_806DA1AC;
    pending.text[2] = lbl_806DA1AC;
    pending.mode = 0;
    pending.state = -1;
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif
