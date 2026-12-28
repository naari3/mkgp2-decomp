#ifndef GAME_PREVIEWMODEL_H
#define GAME_PREVIEWMODEL_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */



struct clCSModelInterface;

extern "C" {

void PreviewModel_ClearLists();
void PreviewModel_FreeLists();
int PreviewModel_InitLists();
void PreviewModel_Queue(clCSModelInterface *m, int layer);
void PreviewModel_RenderAll();
void PreviewModel_RenderLayer(int layer);

}

#endif /* GAME_PREVIEWMODEL_H */
