#ifndef GAME_TYPES_TEXMGR_H
#define GAME_TYPES_TEXMGR_H

/* TextManager (types/TextManager.h) under an older name, kept only for
 * PCBCheckRecv.c, whose C part declares TexMgr_Init with its own type. */
struct TexMgr {
    unsigned char pad0[0x18];
    int mode;
    unsigned char pad1C[4];
    unsigned int color;
    unsigned char pad24[0x208];
    float spacing; /* 0x22C letter spacing: -2 for Japanese, -2.5 otherwise in the character select */
    TexMgr();
    ~TexMgr() {}
    void SetColor(unsigned int c) {
        mode = 1;
        color = c;
    }
};

#endif /* GAME_TYPES_TEXMGR_H */
