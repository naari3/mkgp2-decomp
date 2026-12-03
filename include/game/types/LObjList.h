#ifndef GAME_TYPES_LOBJLIST_H
#define GAME_TYPES_LOBJLIST_H

struct LObjScene;

/* A scene archive with its lights (0x28 bytes): SceneModel_Init is the
 * constructor (path, chain the lights), LObjList_Destroy the destructor. */
typedef struct LObjList LObjList;
struct LObjList {
    /* 0x000 */ void *archive;
    /* 0x004 */ struct LObjScene *scene;
    /* 0x008 */ void *lights[8];
#ifdef __cplusplus
    LObjList(const char *path, unsigned char chainLights);
    ~LObjList();
#endif
};

#endif /* GAME_TYPES_LOBJLIST_H */
