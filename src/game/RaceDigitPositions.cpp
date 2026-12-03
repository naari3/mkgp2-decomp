/* Build the repeated horizontal/vertical offsets used by the digit HUD. */
#include "game/RaceDigitsPrivate.h"
extern "C" void RaceDigits_BuildPositions() {
    g_recDigitOffsets[0][1][0]=11.0f+g_recDigitOffsets[0][0][0];
    g_recDigitOffsets[0][2][0]=11.0f+g_recDigitOffsets[0][1][0];
    g_recDigitOffsets[0][3][0]=7.0f+g_recDigitOffsets[0][2][0];
    g_recDigitOffsets[0][4][0]=11.0f+g_recDigitOffsets[0][3][0];
    g_recDigitOffsets[0][5][0]=11.0f+g_recDigitOffsets[0][4][0];
    g_recDigitOffsets[0][6][0]=7.0f+g_recDigitOffsets[0][5][0];
    g_recDigitOffsets[0][7][0]=11.0f+g_recDigitOffsets[0][6][0];
    g_recDigitOffsets[0][8][0]=11.0f+g_recDigitOffsets[0][7][0];
    g_recDigitOffsets[0][9][0]=11.0f+g_recDigitOffsets[0][8][0];
    g_recDigitOffsets[1][1][0]=11.0f+g_recDigitOffsets[1][0][0];
    g_recDigitOffsets[1][2][0]=11.0f+g_recDigitOffsets[1][1][0];
    g_recDigitOffsets[1][3][0]=7.0f+g_recDigitOffsets[1][2][0];
    g_recDigitOffsets[1][4][0]=11.0f+g_recDigitOffsets[1][3][0];
    g_recDigitOffsets[1][5][0]=11.0f+g_recDigitOffsets[1][4][0];
    g_recDigitOffsets[1][6][0]=7.0f+g_recDigitOffsets[1][5][0];
    g_recDigitOffsets[1][7][0]=11.0f+g_recDigitOffsets[1][6][0];
    g_recDigitOffsets[1][8][0]=11.0f+g_recDigitOffsets[1][7][0];
    g_recDigitOffsets[1][9][0]=11.0f+g_recDigitOffsets[1][8][0];
    g_recDigitOffsets[2][1][0]=24.0f+g_recDigitOffsets[2][0][0];
    g_recDigitOffsets[2][2][0]=18.0f+g_recDigitOffsets[2][1][0];
    g_recDigitOffsets[2][3][0]=18.0f+g_recDigitOffsets[2][2][0];
    g_recDigitOffsets[2][4][0]=24.0f+g_recDigitOffsets[2][3][0];
    g_recDigitOffsets[2][5][0]=18.0f+g_recDigitOffsets[2][4][0];
    g_recDigitOffsets[2][6][0]=12.0f+g_recDigitOffsets[2][5][0];
    g_recDigitOffsets[2][7][0]=16.8f+g_recDigitOffsets[2][6][0];
    g_recDigitOffsets[2][8][0]=16.8f+g_recDigitOffsets[2][7][0];
    g_recDigitOffsets[2][9][0]=16.8f+g_recDigitOffsets[2][8][0];
    g_recDigitPanelPositions[0][3].y=18.0f+g_recDigitPanelPositions[0][2].y;
    g_recDigitPanelPositions[0][4].y=18.0f+g_recDigitPanelPositions[0][3].y;
    g_recDigitPanelPositions[0][5].y=18.0f+g_recDigitPanelPositions[0][4].y;
    g_recDigitPanelPositions[0][6].y=18.0f+g_recDigitPanelPositions[0][5].y;
    g_recDigitPanelPositions[0][7].y=18.0f+g_recDigitPanelPositions[0][6].y;
    g_recDigitPanelPositions[0][8].y=18.0f+g_recDigitPanelPositions[0][7].y;
    g_recDigitPanelPositions[0][9].y=18.0f+g_recDigitPanelPositions[0][8].y;
    g_recDigitPanelPositions[1][3].y=18.0f+g_recDigitPanelPositions[1][2].y;
    g_recDigitPanelPositions[1][4].y=18.0f+g_recDigitPanelPositions[1][3].y;
    g_recDigitPanelPositions[1][5].y=18.0f+g_recDigitPanelPositions[1][4].y;
    g_recDigitPanelPositions[1][6].y=18.0f+g_recDigitPanelPositions[1][5].y;
    g_recDigitPanelPositions[1][7].y=18.0f+g_recDigitPanelPositions[1][6].y;
    g_recDigitPanelPositions[1][8].y=18.0f+g_recDigitPanelPositions[1][7].y;
    g_recDigitPanelPositions[1][9].y=18.0f+g_recDigitPanelPositions[1][8].y;
}

/* Register the digit-position initialization at startup. */
__declspec(section ".ctors") static void (*const initDigitPositions)() = RaceDigits_BuildPositions;
