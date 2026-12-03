#include "game/types/SoundEvent.h"
#include "game/types/ActiveStream.h"
extern unsigned char ClSound_Initialized;
extern SoundEvent g_soundQueue[37];
extern ActiveStream ClSound_ActiveStreams[4];
extern void ClSound_UpdateVoices(void);
extern unsigned char ClStream_IsActive(unsigned int);
extern void ClStream_UpdateAll(void);

static inline void UpdateSoundEvents(void) {
    SoundEvent *next;
    int i, j;

    i = 0;
    while (i < 37) {
        if (g_soundQueue[i].id == 0xffffffff) break;
        if (g_soundQueue[i].state == 1) {
            if (g_soundQueue[i].countdown != 0) g_soundQueue[i].countdown--;
            else g_soundQueue[i].state = 2;
        }
        if (g_soundQueue[i].state == 3) {
            if (g_soundQueue[i].countdown != 0) g_soundQueue[i].countdown--;
            else {
                for (j = i; j < 36; j++) {
                    next = &g_soundQueue[j + 1];
                    g_soundQueue[j].id = next->id;
                    g_soundQueue[j].state = next->state;
                    g_soundQueue[j].countdown = next->countdown;
                }
                continue;
            }
        }
        i++;
    }
}

static inline void UpdateActiveStreams(void) {
    int k;

    for (k = 0; k < 4; k++) {
        if (ClSound_ActiveStreams[k].handle != 0xffffffff && !ClStream_IsActive(ClSound_ActiveStreams[k].handle))
            ClSound_ActiveStreams[k].handle = 0xffffffff;
    }
}

void ClSound_Update(void) {
    if (ClSound_Initialized) {
        UpdateSoundEvents();
        ClSound_UpdateVoices();
        UpdateActiveStreams();
        ClStream_UpdateAll();
    }
}
