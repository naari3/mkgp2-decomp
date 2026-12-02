/* Resource-set dependencies, 0x800DEF74..0x800DF56C. */
#include "game/ItemModelTables.h"

struct FileLoader;
extern struct FileLoader *FileLoader_Open(const char *name);

void PreloadEffectResources(int set) {
    switch (set) {
    case 1:
        FileLoader_Open(lbl_8041BC00[109].archive);
        PreloadEffectResources(12);
        PreloadEffectResources(13);
        PreloadEffectResources(14);
        break;
    case 2:
        FileLoader_Open(lbl_8041BC00[109].archive);
        FileLoader_Open(lbl_8041BC00[117].archive);
        FileLoader_Open(lbl_8041BC00[18].archive);
        PreloadEffectResources(14);
        PreloadEffectResources(15);
        PreloadEffectResources(12);
        PreloadEffectResources(16);
        break;
    case 4:
        PreloadEffectResources(12);
        PreloadEffectResources(13);
        PreloadEffectResources(17);
        break;
    case 5:
        FileLoader_Open(lbl_8041BC00[117].archive);
        PreloadEffectResources(12);
        PreloadEffectResources(14);
        break;
    case 8:
        PreloadEffectResources(13);
        PreloadEffectResources(15);
        break;
    case 9:
        FileLoader_Open(lbl_8041BC00[140].archive);
        FileLoader_Open(lbl_8041BC00[114].archive);
        FileLoader_Open(lbl_8041BC00[131].archive);
        FileLoader_Open(lbl_8041BC00[92].archive);
        FileLoader_Open(lbl_8041BC00[93].archive);
        FileLoader_Open(lbl_8041BC00[94].archive);
        FileLoader_Open(lbl_8041BC00[9].archive);
        FileLoader_Open(lbl_8041BC00[10].archive);
        FileLoader_Open(lbl_8041BC00[11].archive);
        FileLoader_Open(lbl_8041BC00[47].archive);
        FileLoader_Open(lbl_8041BC00[45].archive);
        FileLoader_Open(lbl_8041BC00[46].archive);
        FileLoader_Open(lbl_8041BC00[48].archive);
        FileLoader_Open(lbl_8041BC00[28].archive);
        break;
    case 10:
        FileLoader_Open(lbl_8041BC00[31].archive);
        FileLoader_Open(lbl_8041BC00[32].archive);
        FileLoader_Open(lbl_8041BC00[33].archive);
        FileLoader_Open(lbl_8041BC00[34].archive);
        FileLoader_Open(lbl_8041BC00[35].archive);
        FileLoader_Open(lbl_8041BC00[36].archive);
        FileLoader_Open(lbl_8041BC00[27].archive);
        FileLoader_Open(lbl_8041BC00[14].archive);
        FileLoader_Open(g_itemDescriptorTable[156].model);
        PreloadEffectResources(21);
        break;
    case 12:
        FileLoader_Open(lbl_8041BC00[28].archive);
        PreloadEffectResources(27);
        break;
    case 13:
        FileLoader_Open(lbl_8041BC00[109].archive);
        FileLoader_Open(lbl_8041BC00[28].archive);
        PreloadEffectResources(27);
        break;
    case 14:
        FileLoader_Open(lbl_8041BC00[109].archive);
        FileLoader_Open(lbl_8041BC00[28].archive);
        PreloadEffectResources(27);
        break;
    case 15:
        FileLoader_Open(lbl_8041BC00[29].archive);
        FileLoader_Open(lbl_8041BC00[30].archive);
        FileLoader_Open(lbl_8041BC00[132].archive);
        FileLoader_Open(lbl_8041BC00[133].archive);
        FileLoader_Open(lbl_8041BC00[134].archive);
        break;
    case 16:
        FileLoader_Open(lbl_8041BC00[20].archive);
        FileLoader_Open(lbl_8041BC00[19].archive);
        break;
    case 17:
        FileLoader_Open(lbl_8041BC00[15].archive);
        FileLoader_Open(lbl_8041BC00[16].archive);
        break;
    case 18:
        FileLoader_Open(lbl_8041BC00[124].archive);
        break;
    case 19:
        FileLoader_Open(lbl_8041BC00[1].archive);
        break;
    case 20:
        FileLoader_Open(lbl_8041BC00[125].archive);
        FileLoader_Open(lbl_8041BC00[113].archive);
        break;
    case 21:
        FileLoader_Open(lbl_8041BC00[2].archive);
        FileLoader_Open(lbl_8041BC00[110].archive);
        FileLoader_Open(lbl_8041BC00[85].archive);
        FileLoader_Open(lbl_8041BC00[84].archive);
        FileLoader_Open(lbl_8041BC00[110].archive);
        break;
    case 22:
        FileLoader_Open(lbl_8041BC00[77].archive);
        break;
    case 23:
        FileLoader_Open(lbl_8041BC00[13].archive);
        break;
    case 24:
        FileLoader_Open(lbl_8041BC00[76].archive);
        FileLoader_Open(lbl_8041BC00[109].archive);
        break;
    case 25:
        FileLoader_Open(lbl_8041BC00[138].archive);
        FileLoader_Open(lbl_8041BC00[137].archive);
        break;
    case 26:
        FileLoader_Open(lbl_8041BC00[127].archive);
        break;
    case 27:
        FileLoader_Open(lbl_8041BC00[109].archive);
        FileLoader_Open(lbl_8041BC00[111].archive);
        FileLoader_Open(lbl_8041BC00[110].archive);
        break;
    case 28:
        FileLoader_Open(lbl_8041BC00[85].archive);
        FileLoader_Open(lbl_8041BC00[84].archive);
        PreloadEffectResources(25);
        PreloadEffectResources(27);
        break;
    case 29:
        PreloadEffectResources(27);
        FileLoader_Open(lbl_8041BC00[92].archive);
        FileLoader_Open(lbl_8041BC00[93].archive);
        FileLoader_Open(lbl_8041BC00[94].archive);
        break;
    case 30:
        FileLoader_Open(lbl_8041BC00[37].archive);
        FileLoader_Open(lbl_8041BC00[4].archive);
        FileLoader_Open(lbl_8041BC00[5].archive);
        FileLoader_Open(lbl_8041BC00[6].archive);
        break;
    case 31:
        FileLoader_Open(lbl_8041BC00[38].archive);
        FileLoader_Open(lbl_8041BC00[39].archive);
        PreloadEffectResources(26);
        FileLoader_Open(lbl_8041BC00[3].archive);
        break;
    case 32:
        FileLoader_Open(lbl_8041BC00[143].archive);
        break;
    }
}
