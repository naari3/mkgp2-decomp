#ifndef GAME_PRELOAD_ITEM_RESOURCES_PRIVATE_H
#define GAME_PRELOAD_ITEM_RESOURCES_PRIVATE_H

#include "game/ItemModelTables.h"

struct FileLoader;
extern int ItemAlias_DestToSource(unsigned int item, void *alias);
extern struct FileLoader *FileLoader_Open(const char *path);
extern void PreloadEffectResources(int set);
extern void PreloadResource(int resource);

#endif
