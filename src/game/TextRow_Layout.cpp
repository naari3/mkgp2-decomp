#include "game/CoinMilestone.h"
#include "game/FadeLogo.h"



/* ---- text sprite row ---- */

#include "game/types/TextManager.h"

extern "C" {
void PtrVec_InsertFill(void *v, void *pos, int n, const void *val);
void TexMgr_SetScale(TextManager *t, float sx, float sy);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *list, TextManager *t, int layer);
extern const float lbl_806DAEC0;
extern const float lbl_806DAEC4;
extern const float lbl_806DAEC8;
extern const float lbl_806DAECC;
extern const float lbl_806DAED0;
}

/* FlowScene.h declares these on TextManager; same object. */
static inline void SetText(TextManager *t, const char *s) {
    TexMgr_SetTexture((TextManager *)t, s);
}
static inline void SetPos(TextManager *t, float x, float y) {
    TexMgr_SetPos((TextManager *)t, x, y);
}
static inline void SetAlign(TextManager *t, int mode) {
    TexMgr_SetAlign((TextManager *)t, mode);
}

template <class T> struct PtrVecData {
    int cap;
    int count;
    T *data;
    PtrVecData() : cap(0), count(0), data(0) {}
    ~PtrVecData() {
        if (data) {
            operator delete(data);
        }
    }
};

template <class T> struct PtrVecBase : PtrVecData<T> {
    PtrVecBase() {}
    ~PtrVecBase() {}
};

template <class T> struct PtrVec : PtrVecBase<T> {
    PtrVec() {}
    ~PtrVec() {}
    T *begin() { return this->data; }
    T *end() { return this->data + this->count; }
    void push_back(const T &v) { PtrVec_InsertFill(this, end(), 1, &v); }
};

static inline unsigned int PackColor(int r, int g, int b, int a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

#include "game/types/TextRow.h"

static inline float Advance(TextManager *t, float gap) {
    float delta = gap - t->cursorX;
    return delta + t->advance;
}

extern "C" void TextRow_Layout(TextRow *row) {
    float gap;
    float width = lbl_806DAEC0;
    float x = row->x;
    TextManager **it;
    if (row->font == 0) {
        gap = lbl_806DAEC4;
    } else {
        gap = lbl_806DAEC8;
    }
    row->dirty = 0;
    for (it = row->sprites.begin(); it != row->sprites.end(); it++) {
        (*it)->font = row->font;
        SetAlign(*it, 2);
        TexMgr_ApplyAlign(*it);
        width += (*it)->cursorX;
    }
    if (row->align == 1) {
        x -= lbl_806DAECC * width;
    } else if (row->align == 2) {
        x -= width;
    }
    for (it = row->sprites.begin(); it != row->sprites.end(); it++) {
        SetAlign(*it, 0);
        SetPos(*it, x, row->y);
        x += Advance(*it, gap);
        TexMgr_ApplyAlign(*it);
    }
}

