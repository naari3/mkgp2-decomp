#ifndef GAME_TYPES_CLSHADOW_H
#define GAME_TYPES_CLSHADOW_H

/* The course shadow (RTTI clShadow : clCallback, 0x2C bytes): an HSD shadow
 * rendered from a light. Its methods are in shadow.cpp; the games
 * create one per race and delete it through the virtual destructor. */
#include "game/types/clCallback.h"

struct HSD_LObj;
struct HSD_Shadow;
struct SRVec3 { float x, y, z; };

class clShadow : public clCallback {
public:
    clShadow(float far, float near, int width, int height, HSD_LObj *lobj);
    virtual ~clShadow();
    virtual void Exec();
    void SetViewport(float, float, float, float, float, float);
    void Render();
    void SetLight(HSD_LObj *lobj);
    void DeleteObject(void *);
    void AddObject(void *);

private:
    HSD_Shadow *m_shadow; /* 0x04 */
    HSD_LObj *m_lobj; /* 0x08 */
    int m_width; /* 0x0C */
    int m_height; /* 0x10 */
    SRVec3 interest; /* 0x14 */
    SRVec3 direction; /* 0x20 */
};

#endif /* GAME_TYPES_CLSHADOW_H */
