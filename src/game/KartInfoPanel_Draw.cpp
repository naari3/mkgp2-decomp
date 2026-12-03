#include "game/FlowKartDraw_private.h"
static inline unsigned int FKColor(unsigned char r,unsigned char g,unsigned char b,unsigned char a) { return (r<<24)|(g<<16)|(b<<8)|a; }
static inline void FKDrawText(KartInfoPanel *self,KartInfoLabel *part,unsigned char r,unsigned char g,unsigned char b) {
    float y=self->y+part->y;
    float x=self->x+part->x;
    const char *s=part->text;
    TextManager t;
    TexMgr_SetTexture(&t,s);
    TexMgr_SetPos(&t,x,y);
    unsigned char a=(int)(lbl_806DA190*self->alpha);
    t.advance=lbl_806DA194;
    t.color=FKColor(r,g,b,a);
    TextRenderer_Draw(TextRenderer_GetInstance(),&t,self->layer);
}
static inline void FKDrawWhiteText(KartInfoPanel *self,KartInfoLabel *part) {
    float y=self->y+part->y;
    float x=self->x+part->x;
    const char *s=part->text;
    TextManager t;
    TexMgr_SetTexture(&t,s);
    TexMgr_SetPos(&t,x,y);
    int a=(int)(lbl_806DA190*self->alpha);
    t.advance=lbl_806DA194;
    t.color=__rlwimi(0xFFFFFF00U,a,0,24,31);
    TextRenderer_Draw(TextRenderer_GetInstance(),&t,self->layer);
}
extern "C" void KartInfoPanel_Draw(KartInfoPanel *self) {
    SpriteAnim_Draw(self->sprite);
    if ((unsigned char)(g_kartInfoPanelEntries[self->kind].name >= 0) == 1)
        FKDrawText(self,&self->name,0xE0,0x20,0x20);
    for (int i=0;i<3;++i) {
        if ((unsigned char)(g_kartInfoPanelEntries[self->kind].text[i] >= 0) == 1) {
            FKDrawWhiteText(self,&self->subs[i]);
        }
    }
}
