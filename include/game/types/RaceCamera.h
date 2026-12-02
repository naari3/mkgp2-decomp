#ifndef GAME_TYPES_RACECAMERA_H
#define GAME_TYPES_RACECAMERA_H

struct RaceCamera {
    unsigned char data[0x2C];
    RaceCamera (float fovy, float aspect, int width, int height, void *renderTarget);
};

#endif /* GAME_TYPES_RACECAMERA_H */
