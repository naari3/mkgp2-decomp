#ifndef GAME_CLSOUND_CLSOUND_H
#define GAME_CLSOUND_CLSOUND_H

#include "game/Clamp.h"

/* The sound effect and BGM stream driver (src/game/clsound/ClSound.cpp):
 * MusyX voices addressed by sound id, their 3D placement against the
 * camera listener, the BGM stream slots and the volume settings. */

extern "C" {

struct Vec;

void *SoundHeap_Alloc(unsigned long size);
void SoundHeap_Free(void *ptr);
/* Plays sound id: 0 before the system is up, for an id past the table or
 * when all 32 voices are busy, else 1 (also when the id is still in its
 * replay delay, and is left playing). */
unsigned char SoundMgr_Play(unsigned int id);

}

/* The game logs name the class and its members: "clSound::playStream( %d )
 * return false.", "clSound::setSystemVolume( %d )". */
class clSound {
public:
    /* System. */
    static void initSoundSystem(void);
    static void shutdown(void);
    static void update(void);
    static void drawDebugEvents(void);

    /* Sound effects, by sound id. isReady is 0 while the id is in its replay
     * delay, isActive 1 while it plays. The others return 1, also when the id
     * is not playing. */
    static unsigned char stop(unsigned int id);
    static unsigned char stopGroup(unsigned int group);
    static unsigned char stopAll(void);
    static unsigned char fadeOut(unsigned int id, unsigned char speed);
    static unsigned char fadeOutGroup(unsigned int group, unsigned char speed);
    static unsigned char isReady(unsigned int id);
    static unsigned char isActive(unsigned int id);
    static unsigned char setVolume(unsigned int id, unsigned char volume);
    static unsigned char setVolumeScale(unsigned int id, float scale);
    static unsigned char setPan(unsigned int id, unsigned char pan);
    static unsigned char setSurround(unsigned int id, unsigned char surround);
    static unsigned char setPitch(unsigned int id, unsigned short pitch);
    static unsigned char getDefaultVolume(int i);
    static void setReverb(unsigned char on);

    /* 3D placement against the listener (the course camera). setPos and
     * setPosNearest return 0 without a position, otherwise 1. */
    static void updateListenerFromCourseCamera(void);
    static unsigned char setPos(unsigned int id, const struct Vec *pos);
    static unsigned char setPosXYZ(unsigned int id, float x, float y, float z);
    static unsigned char setPosNearest(unsigned int id, const struct Vec *points, int count);
    static unsigned char calc3DParams(unsigned int id, const struct Vec *position, unsigned char *volume, unsigned char *pan, unsigned char *surround);

    /* BGM stream slots. playStream returns 1 once the stream has started,
     * 0 otherwise. stopStream, stopAllStreams and fadeStream return 0 when
     * the stream driver fails, else 1; setStreamVolume likewise, and 0 before
     * the system is up. isStreamPlaying is 1 while a slot holds the id. */
    static unsigned char playStream(unsigned int id, unsigned char rate = 0);
    static unsigned char stopStream(unsigned int id);
    static unsigned char stopAllStreams(void);
    static unsigned char fadeStream(unsigned int id, unsigned char speed);
    static unsigned char setStreamVolume(unsigned int id, unsigned char vol);
    static unsigned char setStreamPan(unsigned int id, unsigned char pan);     /* ASSUMED, dropped */
    static unsigned char setStreamSpeed(unsigned int id, unsigned char speed); /* ASSUMED, dropped */
    static unsigned char isStreamPlaying(unsigned int id);

    /* Volume settings. */
    static unsigned char getBgmVolume(void);
    /* The stream volume for a card VOLUME setting 0..4 (0, 0x50, 0x5F, 0x73,
     * 0x7F); forcedId < 0 takes the inserted card's, 0x5F without a card. */
    static unsigned char cardVolumeLevel(int forcedId);
    static void setGameVolume(unsigned char volume);
    static void setAttractMode(unsigned char on);
    static void setAttractVolume(unsigned char volume);
    static void setSystemVolume(unsigned char volume);

    /* Inline helpers (below). */
    static void playBgm(unsigned int id);
    static void stopStreamIfPlaying(unsigned int id);

private:
    static unsigned char update3DVoice(int index, const struct Vec *position);
    static void updateVoices(void);
};

/* Starts a music stream at the volume set for the music. */
inline void clSound::playBgm(unsigned int id) {
    clSound::playStream(id);
    clSound::setStreamVolume(id, clSound::getBgmVolume());
}

inline void clSound::stopStreamIfPlaying(unsigned int id) {
    if (clSound::isStreamPlaying(id)) {
        clSound::stopStream(id);
    }
}

#endif /* GAME_CLSOUND_CLSOUND_H */
