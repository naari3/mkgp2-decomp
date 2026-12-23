#ifndef GAME_FLOWPANEL_H
#define GAME_FLOWPANEL_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct FlowPanel;

#ifdef __cplusplus
extern "C" {
#endif

void FlowPanel_Close(struct FlowPanel *);
void FlowPanel_Destroy(struct FlowPanel *self, short flag);
void FlowPanel_Draw(struct FlowPanel *);
void FlowPanel_Update(struct FlowPanel *self, int pressed);
void clFlowKart_SetupTextLayout(struct FlowPanel *self, int layout);

#ifdef __cplusplus
}
#endif

#endif /* GAME_FLOWPANEL_H */
