#ifndef OBJECT_CHAIN_RENDER_PRIVATE_H
#define OBJECT_CHAIN_RENDER_PRIVATE_H
#include "sysdolphin/baselib/jobj.h"
typedef float ChainMtx[3][4];
#include "game/types/Vec.h"
typedef struct ChainCamera { char pad[0x74]; ChainMtx view; Vec eye; } ChainCamera;
extern void __assert(const char *, int, const char *);
#include "game/types/mtx_fns.h"
#include "game/clNormal3D.h"
#endif
