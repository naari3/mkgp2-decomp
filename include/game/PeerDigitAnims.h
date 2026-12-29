#ifndef GAME_PEERDIGITANIMS_H
#define GAME_PEERDIGITANIMS_H

#include "game/GameIds.h"

/* The digit of the versus entry screens for 0 to 4 other cabinets. A static
 * table of the header: clFlowEntry, clFlowFigure, clFlowEntryBT and
 * clFlowFigureBT each have a copy. */
static int kPeerDigitAnims[5] = {
    RES_VS_WAIT_DIGIT_0, RES_VS_WAIT_DIGIT_0 + 1, RES_VS_WAIT_DIGIT_0 + 2, RES_VS_WAIT_DIGIT_0 + 3,
    RES_VS_WAIT_DIGIT_4
};

#endif
