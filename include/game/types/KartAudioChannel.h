#ifndef GAME_TYPES_KARTAUDIOCHANNEL_H
#define GAME_TYPES_KARTAUDIOCHANNEL_H

struct SoundSource;

/* KartAudioChannel::mode (KartAudioChannel_SetMode): the kart's looping
 * tyre SE, 0x51 while gripping, 0x52 while drifting (clCarObject::StartDrift). */
enum KartAudioMode {
    KARTAUDIO_GRIP = 0,
    KARTAUDIO_DRIFT = 1
};

/* A kart's sounds (KartAudioChannel.cpp): the engine, the tyres on the
 * ground, jumps, voices and the item sounds, played at the kart. */
typedef struct KartAudioChannel KartAudioChannel;
struct KartAudioChannel {
    /* 0x000 */ int charId;  /* indexes the voice base table */
    /* 0x004 */ unsigned char muted;  /* the player's own kart: no positional copy */
    /* 0x005 */ unsigned char enabled;
    /* 0x006 */ unsigned char voicesOn;  /* character voices on */
    /* 0x007 */ unsigned char pad_007[0x1];
    /* 0x008 */ int channel;
    /* 0x00C */ struct SoundSource *source;  /* also: mtx */
    /* 0x010 */ float loopTarget;  /* level of mode's looping SE (0x51 / 0x52): MediaBoard_PollCompletion */
    /* 0x014 */ float loopLevel;   /* ramps to loopTarget by 0.1; above 0 plays the loop, also its pitch */
    /* 0x018 */ unsigned char loopPlaying;
    /* 0x019 */ unsigned char pad_019[0x3];
    /* 0x01C */ float engineTarget;  /* engine SE (0x50) level: KartAudioChannel_SetEngineVolume */
    /* 0x020 */ float engineLevel;   /* ramps to engineTarget by 0.1; the engine pitch */
    /* 0x024 */ int mode;  /* KartAudioMode: which looping SE plays */
    /* 0x028 */ int pendingStopSE;  /* the voice dispatchers reset it to -1 */
    /* 0x02C */ int stopTimer;
    /* 0x030 */ int skidState;  /* also: jumpKind */
    /* 0x034 */ int surfaceSE;
#ifdef __cplusplus
    /* player: the player's own kart (enabled and muted); enabled: with voices */
    KartAudioChannel(int chara, unsigned char player, unsigned char enabled, int slot, float *mtx);
    ~KartAudioChannel();
#endif
};

#endif /* GAME_TYPES_KARTAUDIOCHANNEL_H */
