#ifndef GAME_TYPES_CSCSPARTSMSGWINDOW_H
#define GAME_TYPES_CSCSPARTSMSGWINDOW_H
#include "game/CSParts.h"
#include "game/types/MnPromptPair.h"


struct clCSPartsMsgWindow : clCSPartsInerface {
    int state;
    float t;
    float px, py;
    float sx, sy;
    float px2, py2;
    float sx2, sy2;
    float fade;
    MnPromptPair *prompts;  /* pedal and wheel prompts */

    clCSPartsMsgWindow();
    virtual ~clCSPartsMsgWindow();
    virtual void Update();
    virtual void Draw();
    virtual void Render();
    /* Called from Draw after the window sprite: draws the message itself
     * (empty here; clCSPartsAppearGhost puts its icon and two text lines). */
    virtual void DrawMessage();
    void Print(float x, float y, float w, float h, float r, float g, float b, float a, const char *fmt, ...);
    void Put(int id, int flag, float x, float y, float w, float h, float r, float g, float b, float a);
};



#endif
