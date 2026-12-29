#ifndef GAME_TYPES_CLSHADOW_H
#define GAME_TYPES_CLSHADOW_H

/* The course shadow (RTTI clShadow : clCallback, 0x2C bytes): an HSD shadow
 * rendered from a light. Its methods are in shadow.cpp; the games
 * create one per race and delete it through the virtual destructor. */
#include "game/types/clCallback.h"
#include "game/types/Vec.h"

struct HSD_LObj;
struct HSD_JObj;
struct HSD_Shadow;

class clShadow : public clCallback {
public:
    clShadow(float far, float near, int width, int height, HSD_LObj *lobj);
    virtual ~clShadow();
    virtual void Exec();
    void SetViewport(float, float, float, float, float, float);
    void Render();
    void SetLight(HSD_LObj *lobj);
    void DeleteObject(HSD_JObj *);
    void AddObject(HSD_JObj *);

private:
    HSD_Shadow *m_shadow; /* 0x04 */
    HSD_LObj *m_lobj; /* 0x08 */
    int m_width; /* 0x0C */
    int m_height; /* 0x10 */
    Vec interest; /* 0x14 */
    Vec direction; /* 0x20 */
};

#endif /* GAME_TYPES_CLSHADOW_H */
