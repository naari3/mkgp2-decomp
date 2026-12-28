#ifndef GAME_TYPES_VOICEITEMMAP_H
#define GAME_TYPES_VOICEITEMMAP_H

/* The race voice lines for one item id (g_voiceItemMap, ended by item -1):
 * the attack line and the response line. */
typedef struct VoiceItemMap {
    short item;
    short attack;
    short response;
} VoiceItemMap;

#endif /* GAME_TYPES_VOICEITEMMAP_H */
