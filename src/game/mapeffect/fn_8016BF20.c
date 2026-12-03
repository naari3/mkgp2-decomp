#include "game/types/WeatherSystem.h"

extern WeatherSystem *g_weatherSystem;
extern void SoundMgr_Play(int id);
extern void ClSound_Stop(int id);

void WeatherSystem_Command(WeatherSystem *c, unsigned int cmd, int arg) {
    if (c->bgm == 0) return;
    switch (cmd) {
    case 0:
        c->mode = 2;
        c->phase = 0;
        break;
    case 1:
        c->mode = 1;
        c->phase = 0;
        break;
    case 2:
        c->mode = 3;
        c->phase = 0;
        break;
    case 3:
        c->mode = 4;
        c->phase = 0;
        break;
    case 4:
        if (arg != 0) {
            c->mode = 6;
            c->phase = 0;
        } else {
            c->mode = 5;
            c->phase = 0;
        }
        break;
    case 5:
        if (arg != 0) {
            if (g_weatherSystem != 0 && g_weatherSystem->muted == 0) SoundMgr_Play(0x47);
        } else {
            if (g_weatherSystem != 0) ClSound_Stop(0x47);
        }
        break;
    case 6:
        if (arg != 0) c->flag10 = 1;
        else c->flag10 = 0;
        break;
    case 7:
        if (arg != 0) c->flag18 = 1;
        else c->flag18 = 0;
        break;
    case 8:
        if (arg != 0) {
            c->level++;
        } else {
            c->level--;
            if (c->level < 0) c->level = 0;
        }
        break;
    }
}
