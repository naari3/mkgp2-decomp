#include "game/FlowScene.h"
#include "game/types/clRsCardT1.h"
extern "C" {
void FlowPanel_Close(FlowPanel *);
void clFlowKart_SetupTextLayout(FlowPanel *, int);
void FlowPanel_Update(FlowPanel *, int);
unsigned char CardSession_IsFinished();
unsigned char CardSession_IsRwDone();
unsigned char CardSession_IsRwStarted();
int Sci2Card_GetPrintErrorCode();
int CardSession_GetRwError();
int CardSession_GetEjectError();
unsigned char card_is_ejected();
int card_rw_get_substate();
void DebugPrintf(const char *, ...);
/* read-only for the card flow views (only CardPrintConfig writes it, with its own
   non-const declaration); const lets GC/2.6 hoist its load over self-> stores. */
extern const int g_cardFadeFrames;
}
