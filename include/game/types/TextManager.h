#ifndef GAME_TYPES_TEXTMANAGER_H
#define GAME_TYPES_TEXTMANAGER_H

/*
 * A line of glyph text drawn by TextRenderer_Draw. The constructor is
 * TexMgr_Init; the setters are the TexMgr_* functions (TexMgr_SetPos,
 * TexMgr_SetPosZ, TexMgr_SetScale, TexMgr_SetAngle, TexMgr_SetAlign,
 * fn_801F8FF0 = mode, TexMgr_SetTexture / TexMgr_SetTextureW = glyphs).
 */
struct TextManager {
    float x, y;                 /* 0x000 TexMgr_SetPos */
    float cursorX;              /* 0x008 line start offset */
    float scaleX, scaleY;       /* 0x00C TexMgr_SetScale */
    float angle;                /* 0x014 TexMgr_SetAngle */
    int font;                   /* 0x018 1: large glyphs and advance table */
    int align;                  /* 0x01C TexMgr_SetAlign: 0..2 */
    unsigned int color;         /* 0x020 */
    unsigned short glyphs[256]; /* 0x024 0xFFFF-terminated */
    float z;                    /* 0x224 TexMgr_SetPosZ, used when mode == 1 */
    int mode;                   /* 0x228 0 or 1 */
    float advance;              /* 0x22C extra advance per glyph */
    TextManager();
    ~TextManager() {}
};

#endif /* GAME_TYPES_TEXTMANAGER_H */
