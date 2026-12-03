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

extern "C" void TextRow_AddText(TextRow *row, const char *text, unsigned char r, unsigned char g, unsigned char b, float spacing) {
    row->dirty = 1;
    TextManager *t = new TextManager;
    SetText(t, text);
    t->color = PackColor(r, g, b, row->alpha);
    SetPos(t, row->x, row->y);
    TexMgr_SetScale(t, row->sx, row->sy);
    t->font = row->font;
    SetAlign(t, row->align);
    t->advance = spacing;
    row->sprites.push_back(t);
}

