#ifndef GAME_TYPES_TEXTMANAGER_H
#define GAME_TYPES_TEXTMANAGER_H

/*
 * A line of glyph text drawn by TextRenderer_Draw. The setters are the
 * TexMgr_* functions (TexMgr_SetPos,
 * TexMgr_SetPosZ, TexMgr_SetScale, TexMgr_SetAngle, TexMgr_SetAlign,
 * TexMgr_SetMode = mode, TexMgr_SetTexture / TexMgr_SetTextureW = glyphs).
 *
 * The constructor is inline: TexMgr_Init (0x801F93F8, a plain function: it
 * does not return this) fills the fields. Where a unit needs it out of line
 * (new[], arrays) the weak copy is __ct__11TextManagerFv (kept from
 * clCSResultChallenge), which tools/extab_user_renames.json maps
 * __ct__11TextManagerFv to. Units whose copy the linker must not see
 * (they were built against an out-of-line declaration) define
 * TEXTMANAGER_EXTERN_CTOR. Some units still spell the class TexMgr /
 * TextSprite / ...Text, with a constructor mapped to TexMgr_Init.
 *
 * The empty destructor is inline; units that use it emit a weak copy
 * (TextManager_Dtor). A unit that did not emit one defines
 * TEXTMANAGER_EXTERN_DTOR to see an out-of-line declaration instead.
 * With TEXTMANAGER_STRINGNODE_DTOR the inline definition is in
 * game/flowcard/string_node.hpp (clFlowCard: see there).
 * C units (TexMgr_Init.c) see the members only.
 */
#ifdef __cplusplus
extern "C" void TexMgr_Init(void *self);
#else
void TexMgr_Init(void *self);
typedef struct TextManager TextManager;
#endif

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
#ifdef __cplusplus
#ifdef TEXTMANAGER_EXTERN_CTOR
    TextManager();
#else
    TextManager() { TexMgr_Init(this); }
#endif
#if defined(TEXTMANAGER_EXTERN_DTOR) || defined(TEXTMANAGER_STRINGNODE_DTOR)
    ~TextManager();
#else
    ~TextManager() {}
#endif
    /* The setters (TextRenderer_Draw.cpp; their symbols keep the old C
     * names TexMgr_*, which C units and callers with their own view of
     * the object still use). */
    void ApplyAlign();
    void SetAlign(int align);
    void SetMode(int mode);
    void SetTextureW(const void *format, ...); /* callers pass SJIS strings and UTF-16 names alike */
    void SetTexture(const char *format, ...);
    void SetAngle(float angle);
    void SetScale(float sx, float sy);
    void SetPosZ(float x, float y, float z);
    void SetPos(float x, float y);
    /* 0x18 is set to 1 with the colour (clCSPartsChallenge, clCSPartsConquer). */
    void SetColor(unsigned int c) {
        font = 1;
        color = c;
    }
#endif /* __cplusplus */
};

#endif /* GAME_TYPES_TEXTMANAGER_H */
