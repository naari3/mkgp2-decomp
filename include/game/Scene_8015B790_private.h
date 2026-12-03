#ifndef SCENE_8015B790_PRIVATE_H
#define SCENE_8015B790_PRIVATE_H
/* Debug model viewer: select a resource and adjust rotation/camera. */
#include "game/types/clInputInterface.h"
struct CourseAdjModelEntry { const char *res; float scale; int icon; float iconScale; float field10, field14, field18, pad_1C; float iconY; };
struct CameraOwner { void *vtable; void *camera; };
#include "game/types/ViewerVec.h"
#endif
