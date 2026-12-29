#ifndef GAME_PREVIEWMODEL_H
#define GAME_PREVIEWMODEL_H

struct clCSModelInterface;

void PreviewModel_ClearLists();
void PreviewModel_FreeLists();
void PreviewModel_Queue(clCSModelInterface *m, int layer);
void PreviewModel_RenderAll();
void PreviewModel_RenderLayer(int layer);
extern "C" {

int PreviewModel_InitLists();

}

#endif /* GAME_PREVIEWMODEL_H */
