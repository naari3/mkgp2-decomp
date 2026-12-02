/* The debug menu's 500 particles (DbgMenu.cpp, `Particle`): a global array
 * of objects with a constructor (DbgScene_AnimSlot_Init, defined in
 * DbgMenu.cpp) and no destructor, so the static initializer at 0x800D2BEC
 * constructs them.
 *
 * It is DbgMenu.cpp's own initializer (it follows that unit's last function,
 * the clHidaka_base members). Folding it in is open: the compiler puts
 * __sinit after the last generated function, which is in DbgMenu.cpp's own
 * text and not in clHidaka_base.h's (docs/open_work.md, eighth round). */
struct Particle {
    unsigned char data[0x100];
    Particle();
};

extern "C" {
Particle DbgScene_bss_80618C68[500];
}
