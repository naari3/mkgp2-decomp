#ifndef GAME_TYPES_BOOTHOOKS_H
#define GAME_TYPES_BOOTHOOKS_H

/* The per-frame hook list (g_frameHooks): BootDispatcher ticks each hook
 * from begin to end (clCallback::Exec). */
class clCallback;
typedef struct BootHooks BootHooks;
struct BootHooks {
    /* 0x000 */ clCallback *begin;
    /* 0x004 */ clCallback *end;
};

#endif /* GAME_TYPES_BOOTHOOKS_H */
