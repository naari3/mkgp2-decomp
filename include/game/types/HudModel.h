#ifndef GAME_TYPES_HUDMODEL_H
#define GAME_TYPES_HUDMODEL_H

struct HudModel {
    char data[0x90];
    HudModel(int kart, int flag) {
        __ct__13clCSKartModelFiUc(this, kart, flag);
    }
};

#endif /* GAME_TYPES_HUDMODEL_H */
