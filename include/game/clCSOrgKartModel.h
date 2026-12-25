#ifndef GAME_CLCSORGKARTMODEL_H
#define GAME_CLCSORGKARTMODEL_H

/* Declarations of this unit's functions that other units call (the
 * definitions' types; typedefs written as the builtins they name). */
struct clCSOrgKartModel;

#ifdef __cplusplus
extern "C" {
#endif
void ObjGroup_SetScale(struct clCSOrgKartModel *g, float x, float y, float z);
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/clCSOrgKartModel.h"

#ifdef __cplusplus
extern "C" {
#endif

void ObjGroup_SetAlpha(clCSOrgKartModel *m, float a);
void ObjGroup_SetColor(clCSOrgKartModel *m, float r, float g, float b, float a);
void ObjGroup_SetPos(clCSOrgKartModel*, float, float, float);
void ObjGroup_SetRotation(clCSOrgKartModel *m, float x, float y, float z);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCSORGKARTMODEL_H */
