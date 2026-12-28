#ifndef GAME_TYPES_SOUNDEVENT_H
#define GAME_TYPES_SOUNDEVENT_H

/* SoundEvent::state in g_soundQueue (ClSound.cpp). A pushed id waits out its
 * countdown, then counts as active; a removed id keeps its slot for a
 * countdown before the queue closes up over it. */
enum SoundEventState {
    SOUNDEVENT_PENDING = 1,
    SOUNDEVENT_ACTIVE = 2,
    SOUNDEVENT_RELEASED = 3
};

#define SOUND_QUEUE_LEN 37

/* One queued sound request of ClSound (g_soundQueue); id 0xFFFFFFFF marks a
 * free entry. */
typedef struct SoundEvent {
    unsigned int id;
    int state; /* SoundEventState */
    int countdown;
} SoundEvent;

#endif /* GAME_TYPES_SOUNDEVENT_H */
