#ifndef GAME_TYPES_FXDATA_H
#define GAME_TYPES_FXDATA_H

/* No code uses it; clCSPartsConquer.cpp and clCSPartsPlatform.cpp only
 * include it. */
typedef struct FxData {
    int obj;
    unsigned char active;
    float x;
    float y;
    float alpha;
} FxData;

#endif /* GAME_TYPES_FXDATA_H */
