#include "game/types/c_region.h"
C_REGION_BEGIN
/* Constructor-only observed lifetime views; no complete HUD class claimed.
 * Nontrivial owner and new expression generate the original cleanup actions. */
#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *);
struct clTimeupDisp { static void Preload(); };
extern "C" {
void DoublyLinkedList_Init(void *list);
void *memset(void *destination, int value, unsigned long size);
void clCSResultChallenge_Load(void);
void clCSResultGP_Load(void);
void clRaceCountNum_Load(void);
void clCoinDisp_Load(void);
void clCpopSuccess_Preload(void);
void clCpopFail_Preload(void);
void EnemyFace_Preload(void);
void clMrrDisp2_Load(void);
void clStartNum_Load(void);
void clStartGo_Load(void);
void clTitleDisp2_Load(void);
extern int g_cupId;
extern int g_gameMode;
extern const float lbl_806DC1DC;
extern const float lbl_806DC1E0;
}

struct HUDListBase {
    virtual void key();
    unsigned int list[3];
    HUDListBase() { DoublyLinkedList_Init(list); }
};
struct HUDList : HUDListBase {
    virtual void key();
    HUDList() {}
};
struct HUDListOwner {
    HUDList *pointer;
    HUDListOwner(HUDList *p) : pointer(p) {}
    ~HUDListOwner() throw();
};
struct HUDInitView {
    HUDListOwner owner;
    int phase;
    int warnSecond;
    int mode;
    unsigned char entries[0x5c];
    int lap;
    float timeLeft;
    float field74;
    float lapScale;
    int style;
    HUDInitView(int);
};

HUDInitView::HUDInitView(int value) : owner(new HUDList)
{
    phase = 3;
    warnSecond = 5;
    mode = value;
    lap = 0;
    timeLeft = lbl_806DC1DC;
    lapScale = lbl_806DC1E0;
    field74 = lbl_806DC1E0;
    style = -1;
    memset(entries, 0, sizeof(entries));
    if (g_cupId >= 9 && g_cupId <= 16) {
        clStartGo_Load();
        clCpopSuccess_Preload();
        clCpopFail_Preload();
        clCSResultChallenge_Load();
    } else {
        clStartNum_Load();
        clStartGo_Load();
        clRaceCountNum_Load();
        clTimeupDisp::Preload();
        EnemyFace_Preload();
        clTitleDisp2_Load();
        clMrrDisp2_Load();
        clCoinDisp_Load();
    }
    if (g_gameMode == 2) {
        clCSResultGP_Load();
    }
}
