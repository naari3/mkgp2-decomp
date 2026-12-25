#include "game/FlowScene.h"
#include "game/types/clRsCardT1.h"
extern "C" {
#include "game/FlowPanel.h"
#include "game/CardSession.h"
#include "game/Sci2CardRW.h"
#include "game/Debug.h"
/* Sci2Card_BuildRetryReceiptLine.c defines this as unsigned int; the print
 * flow tests it as a byte. */
unsigned char card_is_ejected();
/* read-only for the card flow views (only CardPrintConfig writes it, with its own
   non-const declaration); const lets GC/2.6 hoist its load over self-> stores. */
extern const int g_cardFadeFrames;
}
