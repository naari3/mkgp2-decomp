#ifndef GAME_TYPES_VOICEQUEUEENTRY_H
#define GAME_TYPES_VOICEQUEUEENTRY_H

typedef struct VoiceQueueEntry {
    short id;
    short priority;
    unsigned char samePriorityOnly; /* only lines of this priority may follow it */
} VoiceQueueEntry;

#endif /* GAME_TYPES_VOICEQUEUEENTRY_H */
