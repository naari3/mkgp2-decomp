#ifndef GAME_LOBJLIST_H
#define GAME_LOBJLIST_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SceneModel;

struct LObjList;

struct BuiltinSceneDesc;

/* A scene archive with its lights (0x28 bytes); the constructor takes the
 * path and whether to chain the lights. */
enum { LOBJ_LIST_LIGHTS = 8 };

typedef struct LObjList LObjList;
struct LObjList {
    /* 0x000 */ struct clRom *archive;
    /* 0x004 */ struct BuiltinSceneDesc *scene;
    /* 0x008 */ struct HSD_LObj *lights[LOBJ_LIST_LIGHTS];
    LObjList(const char *path, unsigned char chainLights);
    ~LObjList();
    int ApplyForCObj();
    void LoadSeparateLights();
    void LoadSceneLights(unsigned char chainLights);
};

#endif /* GAME_LOBJLIST_H */
