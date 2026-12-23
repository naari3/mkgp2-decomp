#ifndef GAME_CHOICEPANEL_H
#define GAME_CHOICEPANEL_H

/* The yes/no panel's functions (game/resultscene/resultscene_nm1.cpp,
 * written there as the inline bodies of resultscene_gettitle_panel.h), the
 * way the card, continue and result screens call them. The panel type is
 * game/types/ChoicePanel.h.
 *
 * A unit that defines CHOICEPANEL_INLINE includes the bodies themselves
 * (game/ChoicePanelInline.h), as the original units did, and skips these
 * declarations.
 *
 * ChoicePanel_Update(panel, dir, confirm) is left to each caller: the
 * definition takes a bool, and the callers pass the flag as a bool, a byte
 * or an int, which the compiler converts differently. */

struct ChoicePanel;

#ifdef __cplusplus
extern "C" {
#endif

#ifndef CHOICEPANEL_INLINE
void ChoicePanel_dtor(struct ChoicePanel *p, int flag);
void ChoicePanel_Draw(struct ChoicePanel *p);
int ChoicePanel_Choose(struct ChoicePanel *p, int v, int unused);
void ChoicePanel_Close(struct ChoicePanel *p);

#endif
#ifdef __cplusplus
}
#endif

#endif /* GAME_CHOICEPANEL_H */
