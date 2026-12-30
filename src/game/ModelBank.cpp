/* The item models of the item boxes (ItemModelSet) and the characters' demo
 * and select-screen models (clCharSelTank, the model bank), each a lazily
 * made singleton, and the item id to table index map. */
#include "game/ModelBank.h"
#include "game/clNormal3D.h"
#include "game/types/HSD_JObj.h"
#include "game/GameIds.h"
#include "game/types/ObjEntry.h"
#include "sysdolphin/baselib/aobj.h"
#include "game/types/ItemModelSet.h"
#include "game/types/operator_new.h"
#include "game/speed_curves.h"
#include "game/Debug.h"
#include "game/BootDispatcher.h"
#include "game/ItemUnlockGrid.h"
#include "game/HideJointInline.h"
#include "game/SafeDelete.h"

static const char *const characterNames[CHARA_COUNT] = {"MARIO", "LUIGI", "WARIO", "PEACH", "KOOPA", "KINOPIO", "DONKEY", "YOSHI", "PACMAN", "MSPACMAN", "MONSTER", "WALUIGI", "MAMETCH"};
static const char *const demoModels[CHARA_COUNT] = {"kart_demo_mario.dat", "kart_demo_luigi.dat", "kart_demo_wario.dat", "kart_demo_peach.dat", "kart_demo_koopa.dat", "kart_demo_kinopio.dat", "kart_demo_donkey.dat", "kart_demo_yoshi.dat", "kart_demo_pacman.dat", "kart_demo_mspacman.dat", "kart_demo_monster.dat", "kart_demo_waluigi.dat", "kart_demo_mametch.dat"};
static const char *const selectModels[CHARA_COUNT] = {"select_mario.dat", "select_luigi.dat", "select_wario.dat", "select_peach.dat", "select_koopa.dat", "select_kinopio.dat", "select_donkey.dat", "select_yoshi.dat", "select_pacman.dat", "select_mspacman.dat", "select_monster.dat", "select_waluigi.dat", "select_mametch.dat"};

struct ItemModelSet;
extern "C" {
ItemModelSet *g_itemModelSet;
clCharSelTank *g_modelBank;
}
extern "C" clCharSelTank *g_modelBank;

/* The item id to table index map, and the models (item, count) of the item
 * boxes, ending with { -1, -1 }: three sets for play with the card reader
 * fitted and on, three for play without it. The counts are not read here. */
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
static ObjEntry sCardModels0[] = { { ITEM_TARAI, 18 }, { ITEM_TERESA, 18 }, { ITEM_HARISENBON, 16 }, { ITEM_KAKUKAKU_TIYA, 16 }, { ITEM_DEKATIBI_TIYA, 16 }, { ITEM_ONBORO_HANDLE, 16 }, { -1, -1 } };
static ObjEntry sCardModels1[] = { { ITEM_BANANA, 25 }, { ITEM_GABYOU, 25 }, { ITEM_NEBANEBA_OIL, 25 }, { ITEM_PIE, 25 }, { -1, -1 } };
static ObjEntry sCardModels2[] = { { ITEM_DENGEKI_STICK, 20 }, { ITEM_MIDORI_KOURA, 35 }, { ITEM_TATUMAKI, 35 }, { ITEM_JIGEN_BAKUDAN_SMALL, 10 }, { -1, -1 } };
static ObjEntry sDefaultModels0[] = { { ITEM_TERESA, 15 }, { ITEM_HARISENBON, 15 }, { ITEM_KAKUKAKU_TIYA, 15 }, { ITEM_DEKATIBI_TIYA, 15 }, { ITEM_ONBORO_HANDLE, 15 }, { ITEM_AMA_GUMO, 6 }, { ITEM_YUKI_GUMO, 6 }, { ITEM_RAI_UN, 13 }, { -1, -1 } };
static ObjEntry sDefaultModels1[] = { { ITEM_TARAI, 12 }, { ITEM_BANANA_HOU_2, 12 }, { ITEM_ONCHI_SPEAKER, 12 }, { ITEM_RAKUGAKI_PEN, 12 }, { ITEM_TATUMAKI, 11 }, { ITEM_MIDORI_KOURA, 12 }, { ITEM_BLACK_KOURA, 12 }, { ITEM_GOLD_TARAI, 2 }, { ITEM_JIGEN_BAKUDAN_SMALL, 5 }, { ITEM_HANDLE_KIN, 5 }, { ITEM_MEMAI_KIN, 5 }, { -1, -1 } };
static ObjEntry sDefaultModels2[] = { { ITEM_BANANA, 14 }, { ITEM_KANNSYAKU_DAMA, 13 }, { ITEM_NEBANEBA_OIL, 13 }, { ITEM_ENRAKU, 13 }, { ITEM_PIE, 14 }, { ITEM_DENGEKI_STICK, 13 }, { ITEM_TOUMEI_KINOKO, 9 }, { ITEM_KYODAIKA_KINOKO, 9 }, { ITEM_HEAVY_KINOKO, 2 }, { -1, -1 } };
extern "C" ObjEntry *g_itemModelSetsCard[3] = { sCardModels0, sCardModels1, sCardModels2 };
extern "C" ObjEntry *g_itemModelSetsDefault[3] = { sDefaultModels0, sDefaultModels1, sDefaultModels2 };

extern "C" {
extern ItemModelSet *g_itemModelSet;

}

static void ItemModelList(ObjEntry **e, int i) {
    if (CardRwAvailable_Get() && !CardRwOff_Get()) {
        *e = g_itemModelSetsCard[i];
    } else {
        *e = g_itemModelSetsDefault[i];
    }
}

/* Deletes each set's item box and its item models. */
inline ItemModelSet::~ItemModelSet() {
    ObjEntry *e;
    clNormal3D **o;
    for (int i = 0; i < 3; i++) {
        delete extra[i];
        extra[i] = 0;
        ItemModelList(&e, i);
        for (o = objs[i]; e->id != -1; o++, e++) {
            if (*o != 0) {
                delete *o;
                *o = 0;
            }
        }
    }
    DebugPrintf("Destroy item model...\n");
}

/* The item models of the 3 item sets, from the card-play lists when the card
 * reader is fitted and on, else the default lists, each with an item box
 * (its broken-shell joint hidden). */
inline ItemModelSet::ItemModelSet() {
    for (int i = 0; i < 3; i++) {
        clNormal3D **o;
        ObjEntry *e;
        ItemModelList(&e, i);
        o = objs[i];
        for (; e->id != -1; e++, o++) {
            const void *desc = ItemRes_GetDatPathByKey(e->id);
            if (desc) {
                *o = new clNormal3D((const char *)desc, 1);
            } else {
                *o = 0;
            }
            if (*o) {
                (*o)->SetColorAlphaOnly(1.0f);
            }
        }
        extra[i] = new clNormal3D("./item_box.dat", 1);
        Model_HideJoint(extra[i], "item_box_hahen_null1_joint");
    }
    DebugPrintf("Create item model...\n");
}

ItemModelSet *ItemModelSet_GetInstance() {
    if (!g_itemModelSet) {
        g_itemModelSet = new ItemModelSet;
    }
    return g_itemModelSet;
}

void ItemModelSet_Destroy(void) {
    SAFE_DELETE(g_itemModelSet);
}

inline ModelPair::~ModelPair() {
    for (int i = 0; i < 2; i++) {
        SAFE_DELETE(models[i]);
    }
}

inline clCharSelTank::~clCharSelTank() {
    ModelPair *p;

    for (int i = 12; i >= 0; i--) {
        p = pairs[i];
        delete p;
        pairs[i] = 0;
    }
    DebugPrintf("clCharSelTank _dt\n");
}

/* Character n's demo and select-screen models (character 0's for a bad n). */
inline ModelPair::ModelPair(int n) : id(n) {
    models[0] = 0;
    models[1] = 0;
    const char *desc;
    for (int i = 0; i < 2; i++) {
        desc = 0;
        int index = id;
        if (!models[i]) {
            switch (i) {
            case 0:
                if (!(index > -1 && index < CHARA_COUNT)) {
                    index = 0;
                }
                desc = demoModels[index];
                break;
            case 1:
                if (!(index > -1 && index < CHARA_COUNT)) {
                    index = 0;
                }
                desc = selectModels[index];
                break;
            }
            if (desc) {
                models[i] = new clNormal3D(desc, 0);
            }
        }
    }
}

inline clCharSelTank::clCharSelTank() {
    DebugPrintf("clCharSelTank _ct\n");
    for (int i = 0; i < CHARA_COUNT; i++) {
        pairs[i] = new ModelPair(i);
    }
}

clCharSelTank *ModelBank_GetInstance() {
    if (!g_modelBank) {
        g_modelBank = new clCharSelTank;
    }
    return g_modelBank;
}

void ModelBank_Destroy(void) {
    SAFE_DELETE(g_modelBank);
}
