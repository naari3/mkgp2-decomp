/*
 * A unit of its own between DrawNamCamImage.c and extlib.cpp,
 * 0x8007D0D4..0x8007D11C. Its original name is not known. What shows it:
 * - extlib.cpp and texPalette.cpp read g_lightingSetupFlags and
 *   g_texPaletteCompressed from memory. Defined in the file that reads them,
 *   a constant is folded into the code, so another file defines them, and
 *   they lie in .sdata2 in front of extlib.cpp's own constants.
 * - the weak clSceneInterface table (0x803FE0C8, the copy mwld kept for the
 *   whole game), its record, its name and its destructor were counted as
 *   extlib.cpp's first objects. The compiler emits the class record at the
 *   end of a file, so it would lie behind extlib.cpp's g_texPaletteHeap; it
 *   lies in front of it (.sdata 0x806CEF98, the variable at 0x806CEFA0).
 *   So the class belongs to this unit as well.
 */
#define CLSCENEINTERFACE_WEAK_TABLE
#include "game/types/clSceneInterface.h"

/*
 * ASSUMED, not in the target: something here used the class, which made the
 * compiler emit the weak table and the destructor; the linker dead-stripped
 * that user and this stands in for it. The virtual (unqualified) destructor
 * call makes the compiler emit the weak destructor right after it, as in the
 * target; without exceptions so that it has no extab entry, which the
 * target does not have either.
 */
#pragma exceptions off
void SceneInterfaceUser(clSceneInterface *p)
{
    p->~clSceneInterface();
}
#pragma exceptions reset

extern "C" {

/* 1: palette files on the disc are compressed (texPalette.cpp) */
extern const unsigned char g_texPaletteCompressed = 1;
/* what a lit joint adds to the matrix setup: 1 = SETUP_NORMAL (extlib.cpp) */
extern const int g_lightingSetupFlags = 1;

}
