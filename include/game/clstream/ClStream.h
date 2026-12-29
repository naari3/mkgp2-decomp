#ifndef GAME_CLSTREAM_CLSTREAM_H
#define GAME_CLSTREAM_CLSTREAM_H

/* game/clstream/ClStream.cpp: the streamed music and voice channels. A stream
 * is named by its slot index; the Play functions return it (the left one of
 * a stereo pair), or -1 when no slot is free or a file does not open.
 * setVolume, stop and fade return 0 only for a slot number above 5
 * (they let 5 through, though g_ClStreams has slots 0 to 4 only). */

#include "dolphin/types_base.h"

/* The game logs name the class and its members: "clStream::stop( %d ) is
 * failed.", "clStream::fade", "clStream::setVolume". */
class clStream {
public:
    static void init(void);
    static void shutdown(void);
    static void updateAll(void);
    static unsigned char isActive(unsigned int i);
    static unsigned char setVolume(unsigned int i, unsigned char vol);
    static unsigned char setPan(unsigned int i, unsigned char pan);   /* ASSUMED, dropped */
    static unsigned char setSpeed(unsigned int i, unsigned char speed); /* ASSUMED, dropped */
    static unsigned char stop(unsigned int i);
    static unsigned char fade(unsigned int index, unsigned char speed);
    static int playStereo(const char *left, const char *right, unsigned char rate);
    static int playMono(const char *path, unsigned char rate, unsigned char bus);
    static void setAttractMode(unsigned char on);
    static void setBus1Volume(unsigned char volume);
    static void setBus0Volume(unsigned char volume);
    static void setAttractVolume(unsigned char volume);
    static void setGameVolume(unsigned char volume);
    /* The MusyX stream callback each slot is opened with. */
    static u32 fillCallback(void *buffer1, u32 avail, void *buffer2, u32 extra, u32 user);
};

#endif /* GAME_CLSTREAM_CLSTREAM_H */
