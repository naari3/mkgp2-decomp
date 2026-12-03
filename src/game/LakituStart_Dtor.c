/*
 * LakituStart::~LakituStart @ 0x8003DAE0 (size 0x60): deletes the
 * Lakitu's model (clNormal3D, whose destructor is Object_DtorWithGXSync).
 *
 * `#pragma exceptions on` lets CW emit the matching extab (0x800060D0)
 * and extabindex (0x8001FCE8) entries.
 */
#pragma cplusplus on

#include "game/types/LakituStart.h"
#include "game/types/clNormal3D.h"

void operator delete(void *p);

#pragma exceptions on
LakituStart::~LakituStart() {
    if (model != 0) {
        delete model;
    }
}
