#ifndef GAME_PREVIEWLIGHT_H
#define GAME_PREVIEWLIGHT_H

/* The preview light set's functions (game/PreviewLight.cpp). */
/* The preview light set (PreviewLight.cpp): an HSD LObj and
 * whether it is the current light list. */
struct PreviewLight {
    unsigned char active;
    void *lobj; /* HSD_LObj list: ambient, then the directional light */
    PreviewLight();
    void Free();

    void Deactivate();
    int Apply();
};

int PreviewLight_Acquire(void);
extern "C" {

PreviewLight *PreviewLight_Get(void);
void PreviewLight_Release(void);

}

#endif /* GAME_PREVIEWLIGHT_H */
