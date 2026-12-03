/*
 * 0x8016C444..0x8016C730: weather / ambience channel toggles forwarded to
 * fn_8016BF20, and the weather system destructor.
 */

typedef struct StreamPair {
    int a;
    int b;
} StreamPair;

typedef struct WeatherSystem {
    unsigned char kart;
    unsigned char variant;
    char pad02[2];
    StreamPair *streams;
} WeatherSystem;

extern WeatherSystem *g_weatherSystem;
extern void fn_8016BF20(WeatherSystem *, int, int);
extern void ClSound_Stop(int);
extern unsigned char clStream_IsPlaying(int);
extern void clStream_stop(int);
extern void ClSound_FadeOutGroup(int, int);
extern void MemoryManager_TimedFree(void *);


void fn_8016C444(unsigned char on) {
    if (g_weatherSystem) {
        fn_8016BF20(g_weatherSystem, 8, on != 0);
    }
}

void fn_8016C488(unsigned char on) {
    if (g_weatherSystem) {
        fn_8016BF20(g_weatherSystem, 7, on != 0);
    }
}

void fn_8016C4CC(unsigned char on) {
    if (g_weatherSystem) {
        fn_8016BF20(g_weatherSystem, 6, on != 0);
    }
}

void fn_8016C510(unsigned char on) {
    if (g_weatherSystem) {
        fn_8016BF20(g_weatherSystem, 5, on != 0);
    }
}

void fn_8016C554(unsigned char on) {
    if (g_weatherSystem) {
        fn_8016BF20(g_weatherSystem, 4, on != 0);
    }
}

void fn_8016C598(void) {
    if (g_weatherSystem) {
        fn_8016BF20(g_weatherSystem, 3, 0);
    }
}

void fn_8016C5CC(void) {
    if (g_weatherSystem) {
        fn_8016BF20(g_weatherSystem, 2, 0);
    }
}

void fn_8016C600(void) {
    if (g_weatherSystem) {
        fn_8016BF20(g_weatherSystem, 0, 0);
    }
}

WeatherSystem *WeatherSystem_Dtor(WeatherSystem *self, short flag) {
    if (self) {
        ClSound_Stop(0x40000050);
        ClSound_Stop(0x40000051);
        if (self->streams) {
            if (clStream_IsPlaying(self->streams->a)) {
                clStream_stop(self->streams->a);
            }
            if (clStream_IsPlaying(self->streams->b)) {
                clStream_stop(self->streams->b);
            }
        }
        self->streams = 0;
        ClSound_FadeOutGroup(2, 5);
        ClSound_FadeOutGroup(3, 5);
        ClSound_FadeOutGroup(4, 5);
        ClSound_FadeOutGroup(5, 5);
        ClSound_FadeOutGroup(6, 5);
        ClSound_FadeOutGroup(7, 5);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

