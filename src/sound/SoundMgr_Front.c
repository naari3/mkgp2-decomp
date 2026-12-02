#include "game/types/reg_args.h"
/*
 * 0x8016C0A4..0x8016C3FC: sound manager front-end wrappers. Each one is a
 * no-op while the weather/sound system is not created, and the SE starters
 * are suppressed while its +0x2C flag is set.
 */

typedef struct WeatherSystem {
    char pad[0x2C];
    unsigned char suppress;
} WeatherSystem;

extern WeatherSystem *g_weatherSystem;
extern int ClSound_SetPitch(int, int);
extern int ClSound_SetSurround(int, int);
extern int ClSound_SetPan(int, int);
extern int ClSound_SetVolume(int, int);
extern int ClSound_SetVolumeScale(int MORE_REG_ARGS1(float));
extern int ClSound_SetPosNearest(int, int, int);
extern int ClSound_SetPos(int, int);
extern int ClSound_SetPosXYZ(int MORE_REG_ARGS3(float, float, float));
extern int fn_80191F1C(int);
extern int ClSound_IsActive(int);
extern int ClSound_Stop(int);
extern int fn_80192688(int MORE_REG_ARGS1(int));
extern int ClSound_Calc3DParams(int MORE_REG_ARGS4(const void *, unsigned char *, unsigned char *, unsigned char *));

#pragma exceptions on

/* The callers of these four pass the full argument list of the function
 * behind them; the extra arguments stay in their registers on the way through. */
int SoundMgr_Calc3DParams(int a0 MORE_REG_ARGS4(const void *position, unsigned char *volume, unsigned char *pan, unsigned char *surround)) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    return ClSound_Calc3DParams(a0 MORE_REG_ARGS4(position, volume, pan, surround));
}

int SoundMgr_SetPitch(int a0, int a1) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 1;
    }
    return ClSound_SetPitch(a0, a1);
}

int SoundMgr_SetSurround(int a0, int a1) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 1;
    }
    return ClSound_SetSurround(a0, a1);
}

int SoundMgr_SetPan(int a0, int a1) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 1;
    }
    return ClSound_SetPan(a0, a1);
}

int SoundMgr_SetVolume(int a0, int a1) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 1;
    }
    return ClSound_SetVolume(a0, a1);
}

int SoundMgr_SetVolumeScale(int a0 MORE_REG_ARGS1(float f)) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 1;
    }
    return ClSound_SetVolumeScale(a0 MORE_REG_ARGS1(f));
}

int SoundMgr_SetPosNearest(int a0, int a1, int a2) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 1;
    }
    return ClSound_SetPosNearest(a0, a1, a2);
}

int SoundMgr_SetPos(int a0, int a1) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 1;
    }
    return ClSound_SetPos(a0, a1);
}

int SoundMgr_SetPosXYZ(int a0 MORE_REG_ARGS3(float x, float y, float z)) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 1;
    }
    return ClSound_SetPosXYZ(a0 MORE_REG_ARGS3(x, y, z));
}

int fn_8016C318(int a0) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->suppress) {
        return 0;
    }
    return fn_80191F1C(a0);
}

int SoundMgr_IsActive(int a0) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    return ClSound_IsActive(a0);
}

int SoundMgr_Stop(int a0) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    return ClSound_Stop(a0);
}

int fn_8016C3C8(int a0 MORE_REG_ARGS1(int v)) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    return fn_80192688(a0 MORE_REG_ARGS1(v));
}

#pragma exceptions reset
