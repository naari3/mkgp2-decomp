#ifndef GAME_TYPES_FLOWENTRY_H
#define GAME_TYPES_FLOWENTRY_H

struct FlowObject;

/* One row of the flow table the dispatcher runs (ends with create == 0). */
typedef struct FlowEntry FlowEntry;
struct FlowEntry {
    /* 0x000 */ struct FlowObject *(*create)(void);
    /* 0x004 */ const char *name;
    /* 0x008 */ int pad_8;
};

#endif /* GAME_TYPES_FLOWENTRY_H */
