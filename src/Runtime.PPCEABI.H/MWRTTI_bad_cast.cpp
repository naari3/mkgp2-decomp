/* "bad_cast" and the two RTTI names sit in game/autodata/rodata_803F1C9C.c.
 * Tried 12-23 (lane 1): with a literal here and that range as this unit's
 * .rodata, CW emits "std::bad_cast" before "std::exception" (the target has
 * exception first). Merged into MWRTTI.cpp the whole pool comes out in
 * another order too ("!std::exception!!std::bad_cast!!" last). GC/2.5,
 * 2.7 and 3.0a3, no -inline deferred, or the destructor defined first all
 * still give "std::bad_cast" first. */
extern "C" const char lbl_803F1CBC[9];

#include "PowerPC_EABI_Support/Runtime/MWRTTI.h"

namespace std {
const char* bad_cast::what() const { return lbl_803F1CBC; }
bad_cast::~bad_cast() { }
} // namespace std
