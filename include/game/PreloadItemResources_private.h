#ifndef GAME_PRELOAD_ITEM_RESOURCES_PRIVATE_H
#define GAME_PRELOAD_ITEM_RESOURCES_PRIVATE_H

#include "game/ItemModelTables.h"

struct clRom;
#ifdef __cplusplus
extern "C" {
#endif
extern int ItemAlias_DestToSource(int destId, signed char *foundOut);
extern struct clRom *FileLoader_Open(const char *path);
extern void PreloadEffectResources(int set);
extern unsigned char PreloadResource(int id);
#ifdef __cplusplus
}
#endif

#endif
