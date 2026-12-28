#ifndef GAME_TYPES_VIEWERENTRY_H
#define GAME_TYPES_VIEWERENTRY_H

#include "game/types/stCSItemData.h"

/* One row of g_itemViewerEntries (ItemViewer.cpp): a model file and its
 * transform. */
typedef struct ViewerEntry ViewerEntry;
struct ViewerEntry {
    /* 0x000 */ const char *file;
    /* 0x004 */ stCSItemData xf;
};

#endif /* GAME_TYPES_VIEWERENTRY_H */
