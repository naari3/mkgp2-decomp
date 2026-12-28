#ifndef GAME_TYPES_PREVIEWLIGHT_H
#define GAME_TYPES_PREVIEWLIGHT_H

/* The preview light set (PreviewLight.cpp): an HSD LObj and
 * whether it is the current light list. */
typedef struct PreviewLight {
    unsigned char active;
    void *lobj; /* HSD_LObj list: ambient, then the directional light */
    PreviewLight();
    void Free();

    void Deactivate();
    int Apply();
} PreviewLight;

#endif /* GAME_TYPES_PREVIEWLIGHT_H */
