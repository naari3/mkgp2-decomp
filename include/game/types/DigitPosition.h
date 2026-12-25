#ifndef GAME_TYPES_DIGITPOSITION_H
#define GAME_TYPES_DIGITPOSITION_H

typedef struct DigitPosition {
    float x;
    float y;
} DigitPosition;

/* clRecDisp's digit panels: the total time and one line per lap. */
typedef struct RecPanelPositions {
    DigitPosition total;
    DigitPosition laps[9];
} RecPanelPositions;

#endif /* GAME_TYPES_DIGITPOSITION_H */
