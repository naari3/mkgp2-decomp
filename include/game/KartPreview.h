#ifndef GAME_KARTPREVIEW_H
#define GAME_KARTPREVIEW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void PreviewModel_FreeLists(void);
void PreviewModel_InitLists(void);
void PreviewModel_Queue(clCSModel *m, int layer);
void PreviewModel_RenderAll(void);
void PreviewModel_RenderLayer(int layer);

#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTPREVIEW_H */
