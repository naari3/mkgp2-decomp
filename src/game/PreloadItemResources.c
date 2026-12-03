/* Item resource dependencies, 0x800DD940..0x800DEF74. */
#include "game/PreloadItemResources_private.h"

void PreloadItemResources(unsigned int item) {
    switch (ItemAlias_DestToSource(item, 0)) {
    case 1:
        FileLoader_Open(g_itemDescriptorTable[1].model);
        break;
    case 2:
        FileLoader_Open(g_itemDescriptorTable[2].model);
        break;
    case 3:
        FileLoader_Open(g_itemDescriptorTable[3].model);
        break;
    case 4:
        FileLoader_Open(g_itemDescriptorTable[4].model);
        break;
    case 5:
        FileLoader_Open(g_itemDescriptorTable[5].model);
        break;
    case 6:
        FileLoader_Open(g_itemDescriptorTable[6].model);
        break;
    case 7:
        FileLoader_Open(g_itemDescriptorTable[7].model);
        break;
    case 8:
        FileLoader_Open(g_itemDescriptorTable[8].model);
        FileLoader_Open(g_effectModelTable[41].archive);
        FileLoader_Open(g_effectModelTable[40].archive);
        PreloadEffectResources(0x14);
        PreloadEffectResources(0x12);
        break;
    case 9:
        FileLoader_Open(g_itemDescriptorTable[9].model);
        break;
    case 10:
        FileLoader_Open(g_itemDescriptorTable[10].model);
        break;
    case 11:
        FileLoader_Open(g_itemDescriptorTable[11].model);
        break;
    case 12:
        FileLoader_Open(g_itemDescriptorTable[12].model);
        PreloadEffectResources(0x1e);
        break;
    case 13:
        FileLoader_Open(g_itemDescriptorTable[13].model);
        PreloadEffectResources(0x1e);
        break;
    case 14:
        FileLoader_Open(g_itemDescriptorTable[14].model);
        PreloadEffectResources(0x1f);
        break;
    case 15:
        FileLoader_Open(g_itemDescriptorTable[15].model);
        PreloadEffectResources(0x1e);
        break;
    case 16:
        FileLoader_Open(g_itemDescriptorTable[16].model);
        PreloadEffectResources(0x1f);
        break;
    case 17:
        FileLoader_Open(g_itemDescriptorTable[17].model);
        PreloadEffectResources(0x1e);
        break;
    case 18:
        FileLoader_Open(g_itemDescriptorTable[18].model);
        PreloadItemResources(0x45);
        break;
    case 19:
        FileLoader_Open(g_itemDescriptorTable[19].model);
        PreloadEffectResources(0x1e);
        break;
    case 20:
        FileLoader_Open(g_itemDescriptorTable[20].model);
        PreloadEffectResources(0x1e);
        break;
    case 21:
        FileLoader_Open(g_itemDescriptorTable[21].model);
        PreloadEffectResources(0x1f);
        break;
    case 22:
        FileLoader_Open(g_itemDescriptorTable[22].model);
        PreloadEffectResources(0x1f);
        break;
    case 23:
        FileLoader_Open(g_itemDescriptorTable[23].model);
        break;
    case 24:
        FileLoader_Open(g_itemDescriptorTable[24].model);
        PreloadEffectResources(0x1e);
        break;
    case 25:
        FileLoader_Open(g_itemDescriptorTable[25].model);
        break;
    case 26:
        FileLoader_Open(g_itemDescriptorTable[26].model);
        FileLoader_Open(g_effectModelTable[42].archive);
        FileLoader_Open(g_effectModelTable[43].archive);
        FileLoader_Open(g_effectModelTable[44].archive);
        break;
    case 27:
        FileLoader_Open(g_itemDescriptorTable[27].model);
        FileLoader_Open(g_effectModelTable[7].archive);
        break;
    case 28:
        FileLoader_Open(g_itemDescriptorTable[28].model);
        break;
    case 29:
        FileLoader_Open(g_itemDescriptorTable[29].model);
        break;
    case 30:
        FileLoader_Open(g_itemDescriptorTable[30].model);
        PreloadEffectResources(0x1f);
        PreloadEffectResources(0x13);
        break;
    case 31:
        FileLoader_Open(g_itemDescriptorTable[31].model);
        PreloadEffectResources(0x1f);
        PreloadEffectResources(0x13);
        break;
    case 32:
        FileLoader_Open(g_itemDescriptorTable[32].model);
        PreloadEffectResources(0x1f);
        PreloadEffectResources(0x13);
        break;
    case 33:
        FileLoader_Open(g_itemDescriptorTable[33].model);
        break;
    case 34:
        FileLoader_Open(g_itemDescriptorTable[34].model);
        FileLoader_Open(g_effectModelTable[49].archive);
        break;
    case 35:
        FileLoader_Open(g_itemDescriptorTable[35].model);
        FileLoader_Open(g_effectModelTable[52].archive);
        FileLoader_Open(g_effectModelTable[50].archive);
        FileLoader_Open(g_effectModelTable[51].archive);
        break;
    case 36:
        FileLoader_Open(g_itemDescriptorTable[36].model);
        PreloadEffectResources(0x1f);
        break;
    case 37:
        FileLoader_Open(g_itemDescriptorTable[37].model);
        PreloadEffectResources(0x1e);
        break;
    case 38:
        FileLoader_Open(g_itemDescriptorTable[38].model);
        PreloadEffectResources(0x1e);
        break;
    case 39:
        FileLoader_Open(g_itemDescriptorTable[39].model);
        PreloadEffectResources(0x1a);
        PreloadEffectResources(0x1e);
        break;
    case 40:
        FileLoader_Open(g_itemDescriptorTable[40].model);
        PreloadEffectResources(0x1f);
        break;
    case 41:
        FileLoader_Open(g_itemDescriptorTable[41].model);
        FileLoader_Open(g_effectModelTable[53].archive);
        FileLoader_Open(g_effectModelTable[54].archive);
        break;
    case 42:
        FileLoader_Open(g_itemDescriptorTable[42].model);
        break;
    case 43:
        FileLoader_Open(g_itemDescriptorTable[43].model);
        PreloadEffectResources(0x1b);
        break;
    case 44:
        FileLoader_Open(g_itemDescriptorTable[44].model);
        FileLoader_Open(g_effectModelTable[58].archive);
        FileLoader_Open(g_effectModelTable[58].archive);
        FileLoader_Open(g_effectModelTable[55].archive);
        FileLoader_Open(g_effectModelTable[56].archive);
        FileLoader_Open(g_effectModelTable[57].archive);
        FileLoader_Open(g_effectModelTable[59].archive);
        break;
    case 45:
        FileLoader_Open(g_itemDescriptorTable[45].model);
        FileLoader_Open(g_itemDescriptorTable[46].model);
        FileLoader_Open(g_itemDescriptorTable[47].model);
        FileLoader_Open(g_effectModelTable[17].archive);
        PreloadEffectResources(0x17);
        break;
    case 46:
        FileLoader_Open(g_itemDescriptorTable[48].model);
        FileLoader_Open(g_itemDescriptorTable[49].model);
        PreloadEffectResources(0x20);
        PreloadItemResources(0x64);
        break;
    case 47:
        FileLoader_Open(g_itemDescriptorTable[50].model);
        FileLoader_Open(g_itemDescriptorTable[49].model);
        PreloadEffectResources(0x20);
        PreloadItemResources(0x63);
        break;
    case 48:
        FileLoader_Open(g_itemDescriptorTable[52].model);
        FileLoader_Open(g_itemDescriptorTable[53].model);
        PreloadEffectResources(0x1b);
        break;
    case 49:
        FileLoader_Open(g_itemDescriptorTable[54].model);
        FileLoader_Open(g_effectModelTable[60].archive);
        FileLoader_Open(g_effectModelTable[61].archive);
        PreloadEffectResources(0x1b);
        break;
    case 50:
        FileLoader_Open(g_itemDescriptorTable[55].model);
        PreloadEffectResources(0x12);
        break;
    case 51:
        FileLoader_Open(g_itemDescriptorTable[56].model);
        PreloadEffectResources(0x1a);
        PreloadEffectResources(0x12);
        PreloadEffectResources(0x16);
        break;
    case 52:
        FileLoader_Open(g_itemDescriptorTable[57].model);
        PreloadEffectResources(0x12);
        break;
    case 53:
        FileLoader_Open(g_itemDescriptorTable[55].model);
        PreloadEffectResources(0x12);
        break;
    case 54:
        FileLoader_Open(g_itemDescriptorTable[58].model);
        PreloadEffectResources(0x12);
        PreloadEffectResources(0x1c);
        break;
    case 55:
        FileLoader_Open(g_itemDescriptorTable[59].model);
        PreloadEffectResources(0x1b);
        break;
    case 56:
        FileLoader_Open(g_itemDescriptorTable[60].model);
        PreloadEffectResources(0x1b);
        break;
    case 57:
        FileLoader_Open(g_itemDescriptorTable[61].model);
        FileLoader_Open(g_effectModelTable[123].archive);
        FileLoader_Open(g_effectModelTable[17].archive);
        break;
    case 58:
        FileLoader_Open(g_itemDescriptorTable[62].model);
        FileLoader_Open(g_effectModelTable[123].archive);
        FileLoader_Open(g_effectModelTable[17].archive);
        break;
    case 59:
        FileLoader_Open(g_itemDescriptorTable[63].model);
        FileLoader_Open(g_effectModelTable[141].archive);
        FileLoader_Open(g_effectModelTable[142].archive);
        break;
    case 60:
        FileLoader_Open(g_itemDescriptorTable[64].model);
        FileLoader_Open(g_effectModelTable[62].archive);
        FileLoader_Open(g_effectModelTable[55].archive);
        FileLoader_Open(g_effectModelTable[56].archive);
        FileLoader_Open(g_effectModelTable[57].archive);
        FileLoader_Open(g_effectModelTable[62].archive);
        break;
    case 61:
        FileLoader_Open(g_itemDescriptorTable[65].model);
        PreloadEffectResources(0x19);
        FileLoader_Open(g_effectModelTable[63].archive);
        FileLoader_Open(g_effectModelTable[64].archive);
        FileLoader_Open(g_effectModelTable[65].archive);
        FileLoader_Open(g_effectModelTable[66].archive);
        FileLoader_Open(g_effectModelTable[67].archive);
        break;
    case 62:
        FileLoader_Open(g_itemDescriptorTable[66].model);
        PreloadEffectResources(0x19);
        PreloadItemResources(0x63);
        break;
    case 63:
        FileLoader_Open(g_itemDescriptorTable[67].model);
        PreloadEffectResources(0x19);
        PreloadEffectResources(0x1a);
        FileLoader_Open(g_effectModelTable[68].archive);
        FileLoader_Open(g_effectModelTable[69].archive);
        FileLoader_Open(g_effectModelTable[70].archive);
        FileLoader_Open(g_effectModelTable[71].archive);
        FileLoader_Open(g_effectModelTable[72].archive);
        break;
    case 64:
        FileLoader_Open(g_itemDescriptorTable[68].model);
        FileLoader_Open(g_effectModelTable[109].archive);
        PreloadItemResources(0x65);
        break;
    case 65:
        FileLoader_Open(g_itemDescriptorTable[69].model);
        PreloadEffectResources(0x1b);
        break;
    case 66:
        FileLoader_Open(g_itemDescriptorTable[70].model);
        FileLoader_Open(g_effectModelTable[73].archive);
        break;
    case 67:
        FileLoader_Open(g_itemDescriptorTable[71].model);
        PreloadEffectResources(0x1b);
        break;
    case 68:
        FileLoader_Open(g_itemDescriptorTable[72].model);
        PreloadEffectResources(0x1b);
        break;
    case 69:
        FileLoader_Open(g_effectModelTable[75].archive);
        FileLoader_Open(g_effectModelTable[74].archive);
        PreloadEffectResources(0x18);
        break;
    case 70:
        FileLoader_Open(g_itemDescriptorTable[73].model);
        FileLoader_Open(g_effectModelTable[127].archive);
        PreloadEffectResources(0x17);
        break;
    case 71:
        FileLoader_Open(g_itemDescriptorTable[74].model);
        break;
    case 72:
        FileLoader_Open(g_itemDescriptorTable[75].model);
        break;
    case 73:
        FileLoader_Open(g_itemDescriptorTable[23].model);
        break;
    case 74:
        FileLoader_Open(g_itemDescriptorTable[76].model);
        PreloadItemResources(0x4b);
        FileLoader_Open(g_effectModelTable[77].archive);
        PreloadEffectResources(0x16);
        break;
    case 75:
        FileLoader_Open(g_effectModelTable[78].archive);
        break;
    case 76:
        FileLoader_Open(g_itemDescriptorTable[77].model);
        PreloadEffectResources(0x20);
        PreloadItemResources(0x63);
        break;
    case 77:
        FileLoader_Open(g_itemDescriptorTable[78].model);
        break;
    case 78:
        FileLoader_Open(g_itemDescriptorTable[79].model);
        PreloadItemResources(0x4f);
        break;
    case 79:
        FileLoader_Open(g_itemDescriptorTable[80].model);
        break;
    case 80:
        FileLoader_Open(g_itemDescriptorTable[81].model);
        FileLoader_Open(g_effectModelTable[128].archive);
        FileLoader_Open(g_effectModelTable[115].archive);
        FileLoader_Open(g_effectModelTable[116].archive);
        PreloadResource(0xc68);
        break;
    case 81:
        FileLoader_Open(g_effectModelTable[100].archive);
        PreloadItemResources(0x67);
        break;
    case 82:
        FileLoader_Open(g_itemDescriptorTable[82].model);
        PreloadItemResources(0x53);
        break;
    case 83:
        FileLoader_Open(g_effectModelTable[79].archive);
        FileLoader_Open(g_effectModelTable[138].archive);
        break;
    case 84:
        FileLoader_Open(g_itemDescriptorTable[83].model);
        break;
    case 85:
        FileLoader_Open(g_itemDescriptorTable[84].model);
        FileLoader_Open(g_effectModelTable[129].archive);
        FileLoader_Open(g_effectModelTable[80].archive);
        FileLoader_Open(g_effectModelTable[81].archive);
        FileLoader_Open(g_effectModelTable[82].archive);
        FileLoader_Open(g_effectModelTable[83].archive);
        FileLoader_Open(g_effectModelTable[130].archive);
        PreloadResource(0xc66);
        break;
    case 86:
        FileLoader_Open(g_itemDescriptorTable[85].model);
        PreloadItemResources(0x57);
        break;
    case 87:
        FileLoader_Open(g_itemDescriptorTable[86].model);
        break;
    case 88:
        FileLoader_Open(g_itemDescriptorTable[87].model);
        PreloadItemResources(0x66);
        break;
    case 89:
        FileLoader_Open(g_itemDescriptorTable[88].model);
        break;
    case 90:
        FileLoader_Open(g_itemDescriptorTable[89].model);
        break;
    case 91:
        FileLoader_Open(g_itemDescriptorTable[90].model);
        PreloadEffectResources(0x1c);
        break;
    case 92:
        FileLoader_Open(g_itemDescriptorTable[91].model);
        PreloadEffectResources(0x1c);
        break;
    case 93:
        FileLoader_Open(g_itemDescriptorTable[92].model);
        PreloadEffectResources(0x1c);
        break;
    case 94:
        FileLoader_Open(g_itemDescriptorTable[93].model);
        FileLoader_Open(g_effectModelTable[86].archive);
        break;
    case 95:
        FileLoader_Open(g_itemDescriptorTable[94].model);
        FileLoader_Open(g_effectModelTable[87].archive);
        FileLoader_Open(g_effectModelTable[87].archive);
        PreloadEffectResources(0x18);
        break;
    case 96:
        FileLoader_Open(g_itemDescriptorTable[95].model);
        FileLoader_Open(g_effectModelTable[88].archive);
        FileLoader_Open(g_effectModelTable[88].archive);
        PreloadEffectResources(0x18);
        break;
    case 97:
        FileLoader_Open(g_itemDescriptorTable[96].model);
        PreloadItemResources(0x62);
        break;
    case 98:
        FileLoader_Open(g_itemDescriptorTable[97].model);
        FileLoader_Open(g_effectModelTable[112].archive);
        PreloadEffectResources(0x12);
        break;
    case 99:
    case 100:
        FileLoader_Open(g_effectModelTable[119].archive);
        FileLoader_Open(g_effectModelTable[120].archive);
        FileLoader_Open(g_effectModelTable[121].archive);
        FileLoader_Open(g_effectModelTable[122].archive);
        FileLoader_Open(g_effectModelTable[114].archive);
        PreloadEffectResources(0x1b);
        break;
    case 101:
    case 102:
    case 103:
        FileLoader_Open(g_effectModelTable[109].archive);
        break;
    case 104:
        FileLoader_Open(g_effectModelTable[105].archive);
        FileLoader_Open(g_effectModelTable[107].archive);
        FileLoader_Open(g_effectModelTable[106].archive);
        FileLoader_Open(g_effectModelTable[108].archive);
        break;
    case 105:
        FileLoader_Open(g_itemDescriptorTable[98].model);
        FileLoader_Open(g_itemDescriptorTable[99].model);
        FileLoader_Open(g_itemDescriptorTable[100].model);
        FileLoader_Open(g_itemDescriptorTable[101].model);
        FileLoader_Open(g_itemDescriptorTable[102].model);
        FileLoader_Open(g_itemDescriptorTable[103].model);
        FileLoader_Open(g_itemDescriptorTable[104].model);
        FileLoader_Open(g_effectModelTable[89].archive);
        break;
    case 106:
        FileLoader_Open(g_itemDescriptorTable[105].model);
        break;
    case 107:
        FileLoader_Open(g_itemDescriptorTable[106].model);
        FileLoader_Open(g_effectModelTable[90].archive);
        FileLoader_Open(g_effectModelTable[91].archive);
        break;
    case 108:
        PreloadEffectResources(0x1d);
        PreloadItemResources(0x35);
        break;
    case 109:
        PreloadEffectResources(0x1d);
        PreloadItemResources(0x36);
        break;
    case 110:
        PreloadEffectResources(0x1d);
        PreloadItemResources(0x49);
        break;
    case 111:
        PreloadEffectResources(0x1d);
        PreloadItemResources(0x70);
        break;
    case 112:
        FileLoader_Open(g_itemDescriptorTable[107].model);
        FileLoader_Open(g_effectModelTable[118].archive);
        PreloadItemResources(0x64);
        PreloadEffectResources(0x18);
        break;
    case 113:
        FileLoader_Open(g_itemDescriptorTable[108].model);
        FileLoader_Open(g_effectModelTable[95].archive);
        PreloadEffectResources(0x1b);
        PreloadEffectResources(0x14);
        break;
    case 114:
        FileLoader_Open(g_itemDescriptorTable[109].model);
        FileLoader_Open(g_effectModelTable[98].archive);
        PreloadEffectResources(0x1b);
        FileLoader_Open(g_effectModelTable[12].archive);
        break;
    case 115:
        FileLoader_Open(g_itemDescriptorTable[110].model);
        FileLoader_Open(g_effectModelTable[126].archive);
        PreloadEffectResources(0x1b);
        FileLoader_Open(g_effectModelTable[134].archive);
        FileLoader_Open(g_effectModelTable[132].archive);
        FileLoader_Open(g_effectModelTable[133].archive);
        break;
    case 116:
        FileLoader_Open(g_itemDescriptorTable[111].model);
        FileLoader_Open(g_effectModelTable[99].archive);
        break;
    case 117:
        FileLoader_Open(g_itemDescriptorTable[112].model);
        PreloadResource(0xc6b);
        break;
    case 118:
        FileLoader_Open(g_itemDescriptorTable[113].model);
        FileLoader_Open(g_effectModelTable[104].archive);
        FileLoader_Open(g_effectModelTable[101].archive);
        FileLoader_Open(g_effectModelTable[102].archive);
        FileLoader_Open(g_effectModelTable[103].archive);
        break;
    case 119:
        FileLoader_Open(g_itemDescriptorTable[114].model);
        PreloadEffectResources(0x1b);
        PreloadItemResources(0x2b);
        PreloadItemResources(0x63);
        break;
    case 120:
        FileLoader_Open(g_itemDescriptorTable[115].model);
        FileLoader_Open(g_effectModelTable[136].archive);
        break;
    case 121:
        FileLoader_Open(g_itemDescriptorTable[116].model);
        PreloadItemResources(0x68);
        break;
    case 123:
        PreloadItemResources(0x3d);
        break;
    case 124:
        PreloadItemResources(0x32);
        break;
    case 125:
        PreloadItemResources(0x17);
        break;
    case 126:
        PreloadItemResources(0x50);
        break;
    case 127:
        PreloadItemResources(0x39);
        break;
    case 128:
        PreloadItemResources(0x40);
        break;
    case 129:
        PreloadItemResources(0x2b);
        break;
    case 130:
        PreloadItemResources(0x46);
        break;
    case 131:
        PreloadItemResources(0x5d);
        break;
    case 132:
        PreloadItemResources(0x2d);
        break;
    case 133:
        PreloadItemResources(0x55);
        break;
    case 134:
        PreloadItemResources(0x4e);
        break;
    case 135:
        PreloadItemResources(0x3e);
        break;
    case 136:
        FileLoader_Open(g_itemDescriptorTable[128].model);
        FileLoader_Open(g_effectModelTable[118].archive);
        PreloadEffectResources(0x1b);
        PreloadResource(0xc6a);
        break;
    case 137:
        FileLoader_Open(g_itemDescriptorTable[129].model);
        break;
    case 138:
        FileLoader_Open(g_itemDescriptorTable[130].model);
        PreloadItemResources(0x63);
        break;
    case 139:
        FileLoader_Open(g_itemDescriptorTable[131].model);
        PreloadEffectResources(0x1e);
        break;
    case 140:
    case 141:
        FileLoader_Open(g_itemDescriptorTable[132].model);
        PreloadEffectResources(0x17);
        break;
    case 142:
        FileLoader_Open(g_itemDescriptorTable[133].model);
        break;
    case 143:
        FileLoader_Open(g_itemDescriptorTable[134].model);
        PreloadResource(0xc67);
        break;
    case 144:
        FileLoader_Open(g_itemDescriptorTable[135].model);
        break;
    case 145:
        FileLoader_Open(g_itemDescriptorTable[136].model);
        PreloadEffectResources(0x1e);
        break;
    case 146:
        FileLoader_Open(g_itemDescriptorTable[137].model);
        PreloadEffectResources(0x1b);
        break;
    case 147:
        FileLoader_Open(g_itemDescriptorTable[138].model);
        FileLoader_Open(g_itemDescriptorTable[139].model);
        FileLoader_Open(g_itemDescriptorTable[140].model);
        PreloadEffectResources(0x1b);
        PreloadResource(0xc63);
        PreloadResource(0xc64);
        PreloadResource(0xc65);
        break;
    case 148:
        FileLoader_Open(g_itemDescriptorTable[141].model);
        break;
    case 149:
        FileLoader_Open(g_itemDescriptorTable[142].model);
        PreloadEffectResources(0x1b);
        break;
    case 150:
        FileLoader_Open(g_itemDescriptorTable[143].model);
        PreloadEffectResources(0x20);
        PreloadItemResources(0x64);
        break;
    case 151:
        FileLoader_Open(g_itemDescriptorTable[144].model);
        FileLoader_Open(g_itemDescriptorTable[145].model);
        break;
    case 152:
        FileLoader_Open(g_itemDescriptorTable[146].model);
        PreloadEffectResources(0x1b);
        break;
    case 153:
        FileLoader_Open(g_itemDescriptorTable[147].model);
        PreloadResource(0x14ab);
        PreloadEffectResources(0x1a);
        break;
    case 154:
        FileLoader_Open(g_itemDescriptorTable[148].model);
        FileLoader_Open(g_effectModelTable[144].archive);
        FileLoader_Open(g_effectModelTable[145].archive);
        FileLoader_Open(g_effectModelTable[42].archive);
        FileLoader_Open(g_effectModelTable[43].archive);
        FileLoader_Open(g_effectModelTable[44].archive);
        break;
    case 155:
    case 156:
        FileLoader_Open(g_itemDescriptorTable[149].model);
        FileLoader_Open(g_itemDescriptorTable[150].model);
        PreloadEffectResources(0x12);
        break;
    case 157:
    case 158:
        FileLoader_Open(g_itemDescriptorTable[151].model);
        FileLoader_Open(g_itemDescriptorTable[152].model);
        FileLoader_Open(g_itemDescriptorTable[153].model);
        FileLoader_Open(g_effectModelTable[146].archive);
        FileLoader_Open(g_effectModelTable[129].archive);
        FileLoader_Open(g_effectModelTable[80].archive);
        FileLoader_Open(g_effectModelTable[81].archive);
        FileLoader_Open(g_effectModelTable[82].archive);
        FileLoader_Open(g_effectModelTable[83].archive);
        FileLoader_Open(g_effectModelTable[130].archive);
        FileLoader_Open(g_effectModelTable[148].archive);
        PreloadResource(0xc69);
        break;
    }
}
