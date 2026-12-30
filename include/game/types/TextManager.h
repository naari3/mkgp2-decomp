#ifndef GAME_TYPES_TEXTMANAGER_H
#define GAME_TYPES_TEXTMANAGER_H

/*
 * A line of glyph text drawn by TextRenderer_Draw. The setters are the
 * members below (SetPos, SetPosZ, SetScale, SetAngle, SetAlign, SetMode,
 * SetTexture / SetTextureW = glyphs).
 *
 * The constructor is inline: Init (0x801F93F8, a plain member: it does not
 * return this) fills the fields. Where a unit needs it out of line
 * (new[], arrays) it emits a weak copy; the one kept is clCSResultChallenge's.
 *
 * The empty destructor is inline; units that use it emit a weak copy.
 * With TEXTMANAGER_STRINGNODE_DTOR the inline definition is in
 * game/flowcard/string_node.hpp (clFlowCard: see there).
 */
struct Vec2;
struct TextManager {
    float x, y;                 /* 0x000 TextManager::SetPos */
    float cursorX;              /* 0x008 line start offset */
    float scaleX, scaleY;       /* 0x00C TextManager::SetScale */
    float angle;                /* 0x014 TextManager::SetAngle */
    int font;                   /* 0x018 1: large glyphs and advance table */
    int align;                  /* 0x01C TextManager::SetAlign: 0..2 */
    unsigned int color;         /* 0x020 */
    unsigned short glyphs[256]; /* 0x024 0xFFFF-terminated */
    float z;                    /* 0x224 TextManager::SetPosZ, used when mode == 1 */
    int mode;                   /* 0x228 0 or 1: 1 draws at z, depth-tested (ResCtrl::depthTest; EName3D's name tags) */
    float advance;              /* 0x22C extra advance per glyph */
    TextManager() { Init(); }
#ifdef TEXTMANAGER_STRINGNODE_DTOR
    ~TextManager();
#else
    ~TextManager() {}
#endif
    void Init();
    /* The setters (TextRenderer_Draw.cpp). */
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
    void PositionOffsetText(const Vec2 &position, float offset, float slide);
    void DecodeText(char *cursor);
    void SetText(const char *s);
    float Advance(float gap);
};

#endif /* GAME_TYPES_TEXTMANAGER_H */
