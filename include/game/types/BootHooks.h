#ifndef GAME_TYPES_BOOTHOOKS_H
#define GAME_TYPES_BOOTHOOKS_H

/* The per-frame hook list (g_frameHooks): BootDispatcher ticks each hook
 * from begin to end. */
struct BootHook;
typedef struct BootHooks BootHooks;
struct BootHooks {
    /* 0x000 */ struct BootHook *begin;
    /* 0x004 */ struct BootHook *end;
};

#endif /* GAME_TYPES_BOOTHOOKS_H */
