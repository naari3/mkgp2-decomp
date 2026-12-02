/* clTitle, clStageSelect and clSeqEnding modes (one header each, built
 * with -sym on: each mode is its own .text, its inline virtuals are
 * generated after every create function, last mode first).
 * Nondeferred generation emits class data in reverse. */
#include "game/singleton.h"

struct VObj {
    virtual ~VObj();
    virtual void Vf0C();
    virtual void Update();
    virtual void Draw();
    unsigned char done;
};

typedef struct InputView {
    void **vt;
    unsigned char enabled;
    unsigned char flag5;
    unsigned char flag6;
    unsigned char pad7;
    int fields[8];
} InputView;

#include "game/types/clJobRunner.h"
#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *);

extern "C" {
extern void *Alloc(unsigned long size);
extern void DEMOPuts(int x, int y, int color, const char *text);
extern VObj *fn_8015CB5C(int arg);
extern void fn_801A1280(void);
extern void fn_8011FAB8(void);
extern char lbl_80328DC8[];
extern char lbl_80328DB8[];
extern void *lbl_803FDF28[];
extern void *lbl_803FDF40[];
extern InputView *g_pInputState;
extern int g_characterId;
}

static inline InputView *input_state(void)
{
    return SINGLETON_INSTANCE(g_pInputState);
}

static inline void CreateInputState(void)
{
    InputView *p = (InputView *)Alloc(0x28);
    if (p != 0) {
        p->vt = lbl_803FDF28;
        g_pInputState = p;
        p->vt = lbl_803FDF40;
        p->enabled = 0;
        p->flag5 = 1;
        p->flag6 = 1;
        p->fields[0] = 0;
        p->fields[1] = 0;
        p->fields[2] = 0;
        p->fields[3] = 0;
        p->fields[4] = 0;
        p->fields[5] = 0;
        p->fields[6] = 0;
        p->fields[7] = 0;
    }
}

#include "game/types/clTitle.h"
#include "game/types/clStageSelect.h"
#include "game/types/clSeqEnding.h"
