#ifndef GAME_TYPES_DBGPARTICLE_H
#define GAME_TYPES_DBGPARTICLE_H

/* One of the debug menu's 500 animated sprites (DbgScene_bss_80618C68).
 * 0x100 bytes. The constructor is defined in DbgMenu.cpp; the array and
 * its static initializer are DbgScene_InitAnimSlotArray.cpp's. */
struct Particle {
    float x;
    float y;
    int id;
    int type;
    unsigned char done;
    unsigned char pad11[3];
    unsigned char anim[0xE8]; /* AnimState */
    int handle;
    Particle();
};

#endif /* GAME_TYPES_DBGPARTICLE_H */
