#ifndef GAME_TYPES_FLOWENTRY_H
#define GAME_TYPES_FLOWENTRY_H

struct clJobRunner;

/* One row of the scene table the dispatcher runs (main.cpp's
 * g_sceneDefs; ends with create == 0): the scene's constructor, its name in
 * the debug scene list and its flags. */
typedef struct FlowEntry FlowEntry;
struct FlowEntry {
    /* 0x000 */ struct clJobRunner *(*create)(void);
    /* 0x004 */ const char *name;
    /* 0x008 */ unsigned int flags;
};

#endif /* GAME_TYPES_FLOWENTRY_H */
