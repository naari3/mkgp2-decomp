#ifndef GAME_TYPES_CLSTREAMSLOT_H
#define GAME_TYPES_CLSTREAMSLOT_H

/* A streamed track ClSound started (ClSound_ActiveStreams): its ClStream
 * handle and its id; handle 0xFFFFFFFF and id -1 when the slot is free. */
struct ClStreamSlot {
    unsigned int handle;
    unsigned int id;
};

#endif /* GAME_TYPES_CLSTREAMSLOT_H */
