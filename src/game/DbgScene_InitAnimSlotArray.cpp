/* The debug menu's 500 particles (DbgMenu.cpp, `Particle`): a global array
 * of objects with a constructor (Particle::Particle, defined in
 * DbgMenu.cpp) and no destructor, so the static initializer at 0x800D2BEC
 * constructs them.
 *
 * It is DbgMenu.cpp's own initializer (it follows that unit's last function,
 * the clHidaka_base members). Folding it in is open: the compiler puts
 * __sinit after the last generated function, which is in DbgMenu.cpp's own
 * text and not in clHidaka_base.h's (docs/open_work.md, eighth round). */
#include "game/types/DbgParticle.h"
#include "game/types/DbgPaletteSet.h"

extern "C" {
Particle g_dbgParticles[500];
char g_dbgParticleUsed[500];
/* 0x50 bytes each, of which the code uses the first element (0x14 bytes);
 * the count of four is ASSUMED from the size */
PaletteSet g_dbgAkabeiPalette[4];
PaletteSet g_dbgJoutyuuPalette[4];
}
