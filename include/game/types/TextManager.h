#ifndef GAME_TYPES_TEXTMANAGER_H
#define GAME_TYPES_TEXTMANAGER_H

/*
 * A line of glyph text drawn by TextRenderer_Draw. The setters are the
 * TexMgr_* functions (TexMgr_SetPos,
 * TexMgr_SetPosZ, TexMgr_SetScale, TexMgr_SetAngle, TexMgr_SetAlign,
 * fn_801F8FF0 = mode, TexMgr_SetTexture / TexMgr_SetTextureW = glyphs).
 *
 * Constructor: TexMgr_Init (0x801F93F8). fn_80149214 only calls it and
 * returns this: the weak copy of an inline constructor of a TextManager
 * subclass (NamCamText, BdText), emitted where new[] needs its address. Many
 * units still map __ct__11TextManagerFv to it in
 * tools/extab_user_renames.json, and some still spell the class TexMgr /
 * TextSprite / ...Text.
 *
 * The empty destructor is inline; units that use it emit a weak copy
 * (dtor_800869D0). A unit that did not emit one defines
 * TEXTMANAGER_EXTERN_DTOR to see an out-of-line declaration instead.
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
#ifdef TEXTMANAGER_EXTERN_DTOR
    ~TextManager();
#else
    ~TextManager() {}
#endif
};

#endif /* GAME_TYPES_TEXTMANAGER_H */
