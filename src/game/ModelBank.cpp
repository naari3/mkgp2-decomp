/* ---- ModelBank.cpp ---- */
/* ---- ModelBank_Destroy.cpp ---- */
/* Frees the global model bank and every model pair it holds. */
#include "game/types/clNormal3D.h"

#include "game/types/ModelBank.h"
inline ModelPair::~ModelPair() {
    int i;

    for (i = 0; i < 2; i++) {
        if (obj[i]) {
            delete obj[i];
            obj[i] = 0;
        }
    }
}

extern "C" {
extern const char lbl_803BFB08[];
#include "game/Debug.h"
}

inline ModelBank::~ModelBank() {
    ModelPair *p;
    int i;

    for (i = 12; i >= 0; i--) {
        p = pairs[i];
        delete p;
        pairs[i] = 0;
    }
    DebugPrintf(lbl_803BFB08);
}

struct ItemModelSet;
extern "C" {
ItemModelSet *g_itemModelSet;
ModelBank *g_modelBank;
}

extern "C" void ModelBank_Destroy(void) {
    if (g_modelBank) {
        delete g_modelBank;
        g_modelBank = 0;
    }
}

/* ---- ModelBank_GetInstance.cpp ---- */
#include "game/mapobject/mapobject.h"
/* Shared animation and model resource pool. */
static const float animationScale[3] = {1.0f, 0.7f, 0.9f};
struct AnimationKey { float frame, value; };
static const AnimationKey animationKeys[18][7] = {
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f} },
    { {0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f} },
    { {0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f} },
    { {0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f} },
    { {0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f} },
    { {0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f} },
    { {0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f} },
};
static const char *const characterNames[13] = {"MARIO", "LUIGI", "WARIO", "PEACH", "KOOPA", "KINOPIO", "DONKEY", "YOSHI", "PACMAN", "MSPACMAN", "MONSTER", "WALUIGI", "MAMETCH"};
static const char *const demoModels[13] = {"kart_demo_mario.dat", "kart_demo_luigi.dat", "kart_demo_wario.dat", "kart_demo_peach.dat", "kart_demo_koopa.dat", "kart_demo_kinopio.dat", "kart_demo_donkey.dat", "kart_demo_yoshi.dat", "kart_demo_pacman.dat", "kart_demo_mspacman.dat", "kart_demo_monster.dat", "kart_demo_waluigi.dat", "kart_demo_mametch.dat"};
static const char *const selectModels[13] = {"select_mario.dat", "select_luigi.dat", "select_wario.dat", "select_peach.dat", "select_koopa.dat", "select_kinopio.dat", "select_donkey.dat", "select_yoshi.dat", "select_pacman.dat", "select_mspacman.dat", "select_monster.dat", "select_waluigi.dat", "select_mametch.dat"};
#include "game/types/shared_data.h"
#ifndef __MWERKS__ /* the names other units use (tools/alias_census.py) */
#define destroyLog lbl_803BFB08
#endif
SHARED_STATIC const char destroyLog[] = "clCharSelTank _dt\n";

#include "game/types/ModelBank.h"
inline ModelPair::ModelPair(int n) : id(n) {
    obj[0] = 0;
    obj[1] = 0;
    const char *desc;
    for (int i = 0; i < 2; i++) {
        desc = 0;
        int index = id;
        if (!obj[i]) {
            switch (i) {
            case 0:
                if (!(index > -1 && index < 13)) index = 0;
                desc = demoModels[index];
                break;
            case 1:
                if (!(index > -1 && index < 13)) index = 0;
                desc = selectModels[index];
                break;
            }
            if (desc) obj[i] = new clNormal3D(desc, 0);
        }
    }
}
inline ModelBank::ModelBank() {
    DebugPrintf("clCharSelTank _ct\012");
    for (int i = 0; i < 13; i++) pairs[i] = new ModelPair(i);
}
extern "C" ModelBank *g_modelBank;
extern "C" ModelBank *ModelBank_GetInstance() {
    if (!g_modelBank) g_modelBank = new ModelBank;
    return g_modelBank;
}

/* ---- ItemModelSet.cpp ---- */
/* ---- ItemModelSet_Destroy.cpp ---- */
/* --- .data 0x804EB6B0..0x804EBD68: the item id to table index map, and the
 * models (item id, count) of the item boxes, ending with { -1, -1 }: three
 * sets for the service mode and three for normal play. --- */
#include "game/types/ObjEntry.h"
extern "C" {
unsigned int g_itemIdToIndexTable[328] = {
    0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7,
    0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF,
    0x10, 0x11, 0x12, 0x13, 0x74, 0x75, 0x14, 0x15,
    0x16, 0x17, 0x19, 0x1A, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
    0x28, 0x76, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E,
    0x77, 0x78, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34,
    0x35, 0x36, 0x79, 0x37, 0x38, 0x39, 0x3A, 0x3B,
    0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43,
    0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B,
    0x4C, 0x7A, 0x4E, 0x4F, 0x7B, 0x50, 0x51, 0x52,
    0x53, 0x54, 0x4D, 0x55, 0x56, 0x57, 0x58, 0x59,
    0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61,
    0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
    0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71,
    0x72, 0x73, 0x8D, 0x80, 0x81, 0x82, 0x83, 0x84,
    0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C,
    0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95,
    0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D,
    0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5,
    0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD,
    0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5,
    0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD,
    0xBE, 0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5,
    0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD,
    0xCE, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5,
    0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD,
    0xDE, 0xDF, 0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5,
    0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED,
    0xEE, 0xEF, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5,
    0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD,
    0xFE, 0xFF, 0x100, 0x101, 0x102, 0x103, 0x104, 0x105,
    0x106, 0x107, 0x108, 0x109, 0x10A, 0x10B, 0x10C, 0x10D,
    0x10E, 0x10F, 0x110, 0x111, 0x112, 0x113, 0x114, 0x115,
    0x116, 0x117, 0x118, 0x119, 0x11A, 0x146, 0x11B, 0x11C,
    0x11D, 0x11E, 0x11F, 0x120, 0x121, 0x122, 0x123, 0x124,
    0x125, 0x126, 0x127, 0x128, 0x129, 0x12A, 0x12B, 0x12C,
    0x12D, 0x12E, 0x12F, 0x130, 0x131, 0x132, 0x133, 0x134,
    0x135, 0x136, 0x137, 0x138, 0x139, 0x13A, 0x13B, 0x13C,
    0x13D, 0x13E, 0x13F, 0x140, 0x141, 0x142, 0x143, 0x144,
    0x145, 0x18, 0x1B, 0x7C, 0x7D, 0x7E, 0x7F, 0x0
};
}
static ObjEntry sServiceModels0[] = { { 57, 18 }, { 43, 18 }, { 45, 16 }, { 93, 16 }, { 92, 16 }, { 91, 16 }, { -1, -1 } };
static ObjEntry sServiceModels1[] = { { 50, 25 }, { 70, 25 }, { 74, 25 }, { 80, 25 }, { -1, -1 } };
static ObjEntry sServiceModels2[] = { { 8, 20 }, { 61, 35 }, { 78, 35 }, { 46, 10 }, { -1, -1 } };
static ObjEntry sDefaultModels0[] = { { 43, 15 }, { 45, 15 }, { 93, 15 }, { 92, 15 }, { 91, 15 }, { 115, 6 }, { 114, 6 }, { 113, 13 }, { -1, -1 } };
static ObjEntry sDefaultModels1[] = { { 57, 12 }, { 108, 12 }, { 60, 12 }, { 85, 12 }, { 78, 11 }, { 61, 12 }, { 62, 12 }, { 58, 2 }, { 46, 5 }, { 48, 5 }, { 49, 5 }, { -1, -1 } };
static ObjEntry sDefaultModels2[] = { { 50, 14 }, { 105, 13 }, { 74, 13 }, { 64, 13 }, { 80, 14 }, { 8, 13 }, { 28, 9 }, { 25, 9 }, { 29, 2 }, { -1, -1 } };
extern "C" ObjEntry *g_itemModelSetsService[3] = { sServiceModels0, sServiceModels1, sServiceModels2 };
extern "C" ObjEntry *g_itemModelSetsDefault[3] = { sDefaultModels0, sDefaultModels1, sDefaultModels2 };

extern "C" /* Item box model set owned by g_itemModelSet; deleted through its inline dtor. */
struct HSD_Obj;
#include "game/types/ObjEntry.h"
#include "game/types/ItemModelSet.h"
extern "C" {
void Object_DtorWithGXSync(clNormal3D *obj, int del);
#include "game/BootDispatcher.h"
#include "game/Debug.h"
}

inline ItemModelSet::~ItemModelSet()
{
    ObjEntry *e;
    clNormal3D **o;
    int i;
    for (i = 0; i < 3; i++) {
        Object_DtorWithGXSync(extra[i], 1);
        extra[i] = 0;
        if (ServiceEnable_Get() && !ServiceValue_Get()) {
            e = g_itemModelSetsService[i];
        } else {
            e = g_itemModelSetsDefault[i];
        }
        for (o = objs[i]; e->id != -1; o++, e++) {
            if (*o != 0) {
                Object_DtorWithGXSync(*o, 1);
                *o = 0;
            }
        }
    }
    DebugPrintf("Destroy item model...\n");
}

extern "C" {
extern ItemModelSet *g_itemModelSet;
}

void operator delete(void *p);

extern "C" void ItemModelSet_Destroy(void)
{
    if (g_itemModelSet != 0) {
        delete g_itemModelSet;
        g_itemModelSet = 0;
    }
}

/* ---- ItemModelSet_GetInstance.cpp ---- */
#include "game/mapobject/mapobject.h"
#include "game/types/ObjEntry.h"
extern "C" {
const void *ItemRes_GetDatPathByKey(int);
void Object_SetColorAlphaOnly(struct clNormal3D *obj, float a, void *model);
void JObj_Hide(struct clNormal3D *unused, struct HSD_JObj *jobj, unsigned int flags);
}
#include "game/types/ItemModelSet.h"
inline ItemModelSet::ItemModelSet() {
    for (int i = 0; i < 3; i++) {
        clNormal3D **o;
        ObjEntry *e;
        if (ServiceEnable_Get() && !ServiceValue_Get()) e = g_itemModelSetsService[i];
        else e = g_itemModelSetsDefault[i];
        o = objs[i];
        for (; e->id != -1; e++, o++) {
            const void *desc = ItemRes_GetDatPathByKey(e->id);
            if (desc) *o = new clNormal3D((const char *)desc, 1);
            else *o = 0;
            if (*o) Object_SetColorAlphaOnly(*o, 1.0f, 0);
        }
        extra[i] = new clNormal3D("./item_box.dat", 1);
        JObj_Hide(extra[i], ResolveJointByName(extra[i], "item_box_hahen_null1_joint"), 0x10);
    }
    DebugPrintf("Create item model...\n");
}
extern "C" ItemModelSet *g_itemModelSet;
extern "C" ItemModelSet *ItemModelSet_GetInstance() {
    if (!g_itemModelSet) g_itemModelSet = new ItemModelSet;
    return g_itemModelSet;
}
