#ifndef GAME_CLMAPEFFECT_H
#define GAME_CLMAPEFFECT_H

/* The out-of-line clMapEffect methods (types/clMapEffect.h). Its two empty
 * methods are the key functions, so the vtable and the RTTI are emitted
 * where this header is included; the destructor (0x800488F4) is a strong
 * function here, inline everywhere else. */
#define CLMAPEFFECT_OWNER
#include "game/types/clMapEffect.h"

void clMapEffect::Draw(int) {}

void clMapEffect::Update() {}

clMapEffect::~clMapEffect() {}

#endif /* GAME_CLMAPEFFECT_H */
