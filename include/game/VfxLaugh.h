#ifndef GAME_VFXLAUGH_H
#define GAME_VFXLAUGH_H

/* The laughing-bag effect (VfxLaugh.cpp), driven by Item_WaraiBukuro.cpp. */

#include "game/types/Vec.h"

struct DrawEffect;

#ifdef __cplusplus
extern "C" {
#endif

void VfxLaugh_Tick(struct DrawEffect *self, Vec pos, unsigned char visible, float scale, float alpha);
void VfxLaughInner_Tick(struct DrawEffect *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_VFXLAUGH_H */
