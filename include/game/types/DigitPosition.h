#ifndef GAME_TYPES_DIGITPOSITION_H
#define GAME_TYPES_DIGITPOSITION_H

struct DigitPosition {
    float x;
    float y;
    float GetX() const;
    float GetY() const;
};

/* clRecDisp's digit panels: the total time and one line per lap. */
struct RecPanelPositions {
    DigitPosition total;
    DigitPosition laps[9];
};

#endif /* GAME_TYPES_DIGITPOSITION_H */
