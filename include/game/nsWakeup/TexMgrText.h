#ifndef GAME_NSWAKEUP_TEXMGRTEXT_H
#define GAME_NSWAKEUP_TEXMGRTEXT_H
/* Text helpers of the nsWakeup checkers. */
extern "C" void TexMgr_DrawText_Format_Variant2(int font,float x,float y,const char *format,...) {
    CardStackText text;
    char buffer[0x200];
    va_list args;
    text.font=font; text.color=0xFFFFFFFF;
    TexMgr_SetPos((TextManager *)&text,x,y);
    int enabled=OSDisableInterrupts();
    va_start(args,format); vsprintf(buffer,format,args); va_end(args);
    OSRestoreInterrupts(enabled);
    TexMgr_SetTexture((TextManager *)&text,buffer);
    TextRenderer_Draw(TextRenderer_GetInstance(),(TextManager *)&text,0);
}
#pragma use_lmw_stmw on
extern "C" void TexMgr_DrawText_Format(float x, float y, int font,
    int r, int g, int b, int a, const char *format, ...) {
    CardStackText text;
    char buffer[0x200];
    va_list args;
    text.font=font; text.color=(r<<24)|(g<<16)|(b<<8)|a;
    TexMgr_SetPos((TextManager *)&text,x,y);
    int enabled=OSDisableInterrupts();
    va_start(args,format); vsprintf(buffer,format,args); va_end(args);
    OSRestoreInterrupts(enabled);
    TexMgr_SetTexture((TextManager *)&text,buffer);
    TextRenderer_Draw(TextRenderer_GetInstance(),(TextManager *)&text,0);
}
#pragma use_lmw_stmw reset
#endif
