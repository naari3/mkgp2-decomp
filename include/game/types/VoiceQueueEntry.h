#ifndef GAME_TYPES_VOICEQUEUEENTRY_H
#define GAME_TYPES_VOICEQUEUEENTRY_H

/* One race voice line waiting to play (g_voiceQueue) and its priority. */
struct VoiceQueueEntry {
    short id;
    short priority;
    unsigned char samePriorityOnly; /* only lines of this priority may follow it */
};

#endif /* GAME_TYPES_VOICEQUEUEENTRY_H */
