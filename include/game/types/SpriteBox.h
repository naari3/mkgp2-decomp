#ifndef GAME_TYPES_SPRITEBOX_H
#define GAME_TYPES_SPRITEBOX_H

/*
 * SpriteBox: one 2D sprite handle (SpriteHandle_*), -1 when released. All
 * members are inline. The includer declares ResCtrl and the SpriteHandle_*
 * / SpriteLayer_SetResource functions first (their parameter types differ
 * between the units' declarations).
 */
struct SpriteBox {
    int handle;
    SpriteBox(ResCtrl *rc, int layer) { handle = SpriteHandle_CreateDefault(rc, layer); }
    ~SpriteBox() {
        if (handle >= 0) {
            SpriteHandle_Destroy(handle);
            handle = -1;
        }
    }
    void SetResource(int id) {
        if (handle >= 0) {
            SpriteLayer_SetResource(handle, id);
        }
    }
    void SetActive(unsigned char on) {
        if (handle >= 0) {
            SpriteHandle_SetActiveFlag(handle, on);
        }
    }
    void SetAlpha(int a) {
        if (handle >= 0) {
            SpriteHandle_SetCornerAlpha(handle, a);
        }
    }
    void Cull() {
        if (handle >= 0) {
            SpriteHandle_RecomputeCull(handle);
        }
    }
};

#endif /* GAME_TYPES_SPRITEBOX_H */
