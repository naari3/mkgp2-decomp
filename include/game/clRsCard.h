#ifndef GAME_CLRSCARD_H
#define GAME_CLRSCARD_H

/* What clRsCard.cpp gives other units: the card screen after a race and
 * its print error captions. */

#include "game/types/PrintErrorCaption.h"

extern "C" {

/* The error number and caption texture of each card print error. */
extern const PrintErrorCaption g_printErrorCaptions[7];

}

struct clSceneInterface;
/* The card screen of the continue flow (clRsContinue.cpp starts it). */
clSceneInterface *clRsCard_Create();

#endif /* GAME_CLRSCARD_H */
