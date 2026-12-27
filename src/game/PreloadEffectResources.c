/* Resource-set dependencies, 0x800DEF74..0x800DF56C. */
#include "game/ItemModelTables.h"

struct clRom;
#include "game/clRom.h"

/* fakematch (unrolled): several cases open runs of consecutive table
 * entries one call at a time.
 * natural: a loop over each run (12-27, lane 2: the loops change the
 * function). */
void PreloadEffectResources(int set) {
    switch (set) {
    case 1:
        FileLoader_Open(g_effectModelTable[109].archive);
        PreloadEffectResources(12);
        PreloadEffectResources(13);
        PreloadEffectResources(14);
        break;
    case 2:
        FileLoader_Open(g_effectModelTable[109].archive);
        FileLoader_Open(g_effectModelTable[117].archive);
        FileLoader_Open(g_effectModelTable[18].archive);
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
        FileLoader_Open(g_effectModelTable[117].archive);
        PreloadEffectResources(12);
        PreloadEffectResources(14);
        break;
    case 8:
        PreloadEffectResources(13);
        PreloadEffectResources(15);
        break;
    case 9:
        FileLoader_Open(g_effectModelTable[140].archive);
        FileLoader_Open(g_effectModelTable[114].archive);
        FileLoader_Open(g_effectModelTable[131].archive);
        FileLoader_Open(g_effectModelTable[92].archive);
        FileLoader_Open(g_effectModelTable[93].archive);
        FileLoader_Open(g_effectModelTable[94].archive);
        FileLoader_Open(g_effectModelTable[9].archive);
        FileLoader_Open(g_effectModelTable[10].archive);
        FileLoader_Open(g_effectModelTable[11].archive);
        FileLoader_Open(g_effectModelTable[47].archive);
        FileLoader_Open(g_effectModelTable[45].archive);
        FileLoader_Open(g_effectModelTable[46].archive);
        FileLoader_Open(g_effectModelTable[48].archive);
        FileLoader_Open(g_effectModelTable[28].archive);
        break;
    case 10:
        FileLoader_Open(g_effectModelTable[31].archive);
        FileLoader_Open(g_effectModelTable[32].archive);
        FileLoader_Open(g_effectModelTable[33].archive);
        FileLoader_Open(g_effectModelTable[34].archive);
        FileLoader_Open(g_effectModelTable[35].archive);
        FileLoader_Open(g_effectModelTable[36].archive);
        FileLoader_Open(g_effectModelTable[27].archive);
        FileLoader_Open(g_effectModelTable[14].archive);
        FileLoader_Open(g_itemDescriptorTable[156].model);
        PreloadEffectResources(21);
        break;
    case 12:
        FileLoader_Open(g_effectModelTable[28].archive);
        PreloadEffectResources(27);
        break;
    case 13:
        FileLoader_Open(g_effectModelTable[109].archive);
        FileLoader_Open(g_effectModelTable[28].archive);
        PreloadEffectResources(27);
        break;
    case 14:
        FileLoader_Open(g_effectModelTable[109].archive);
        FileLoader_Open(g_effectModelTable[28].archive);
        PreloadEffectResources(27);
        break;
    case 15:
        FileLoader_Open(g_effectModelTable[29].archive);
        FileLoader_Open(g_effectModelTable[30].archive);
        FileLoader_Open(g_effectModelTable[132].archive);
        FileLoader_Open(g_effectModelTable[133].archive);
        FileLoader_Open(g_effectModelTable[134].archive);
        break;
    case 16:
        FileLoader_Open(g_effectModelTable[20].archive);
        FileLoader_Open(g_effectModelTable[19].archive);
        break;
    case 17:
        FileLoader_Open(g_effectModelTable[15].archive);
        FileLoader_Open(g_effectModelTable[16].archive);
        break;
    case 18:
        FileLoader_Open(g_effectModelTable[124].archive);
        break;
    case 19:
        FileLoader_Open(g_effectModelTable[1].archive);
        break;
    case 20:
        FileLoader_Open(g_effectModelTable[125].archive);
        FileLoader_Open(g_effectModelTable[113].archive);
        break;
    case 21:
        FileLoader_Open(g_effectModelTable[2].archive);
        FileLoader_Open(g_effectModelTable[110].archive);
        FileLoader_Open(g_effectModelTable[85].archive);
        FileLoader_Open(g_effectModelTable[84].archive);
        FileLoader_Open(g_effectModelTable[110].archive);
        break;
    case 22:
        FileLoader_Open(g_effectModelTable[77].archive);
        break;
    case 23:
        FileLoader_Open(g_effectModelTable[13].archive);
        break;
    case 24:
        FileLoader_Open(g_effectModelTable[76].archive);
        FileLoader_Open(g_effectModelTable[109].archive);
        break;
    case 25:
        FileLoader_Open(g_effectModelTable[138].archive);
        FileLoader_Open(g_effectModelTable[137].archive);
        break;
    case 26:
        FileLoader_Open(g_effectModelTable[127].archive);
        break;
    case 27:
        FileLoader_Open(g_effectModelTable[109].archive);
        FileLoader_Open(g_effectModelTable[111].archive);
        FileLoader_Open(g_effectModelTable[110].archive);
        break;
    case 28:
        FileLoader_Open(g_effectModelTable[85].archive);
        FileLoader_Open(g_effectModelTable[84].archive);
        PreloadEffectResources(25);
        PreloadEffectResources(27);
        break;
    case 29:
        PreloadEffectResources(27);
        FileLoader_Open(g_effectModelTable[92].archive);
        FileLoader_Open(g_effectModelTable[93].archive);
        FileLoader_Open(g_effectModelTable[94].archive);
        break;
    case 30:
        FileLoader_Open(g_effectModelTable[37].archive);
        FileLoader_Open(g_effectModelTable[4].archive);
        FileLoader_Open(g_effectModelTable[5].archive);
        FileLoader_Open(g_effectModelTable[6].archive);
        break;
    case 31:
        FileLoader_Open(g_effectModelTable[38].archive);
        FileLoader_Open(g_effectModelTable[39].archive);
        PreloadEffectResources(26);
        FileLoader_Open(g_effectModelTable[3].archive);
        break;
    case 32:
        FileLoader_Open(g_effectModelTable[143].archive);
        break;
    }
}
