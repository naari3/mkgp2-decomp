#ifndef GAME_TYPES_CUPSIDE_H
#define GAME_TYPES_CUPSIDE_H

/* The left (0) and right (1) arrow position and turn for one cup tile of the
 * cup select (g_cupArrowPositions). */
typedef struct CupSide {
    float x0;
    float y0;
    float rot0;
    float x1;
    float y1;
    float rot1;
} CupSide;

#endif /* GAME_TYPES_CUPSIDE_H */
