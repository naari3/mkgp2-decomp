/* Item models, their animation frame ranges, and effect models. */
#include "game/ItemModelTables.h"

extern char lbl_8032A9F8[];
extern char lbl_8032AA04[];
extern char lbl_8032AA1C[];
extern char lbl_8032AA30[];
extern char lbl_8032AA48[];
extern char lbl_8032AA5C[];
extern char lbl_8032AA78[];
extern char lbl_8032AA90[];
extern char lbl_8032AAAC[];
extern char lbl_8032AAC0[];
extern char lbl_8032AAD8[];
extern char lbl_8032AAF4[];
extern char lbl_8032AB10[];
extern char lbl_8032AB28[];
extern char lbl_8032AB3C[];
extern char lbl_8032AB54[];
extern char lbl_8032AB6C[];
extern char lbl_8032AB84[];
extern char lbl_8032AB98[];
extern char lbl_8032ABB0[];
extern char lbl_8032ABC8[];
extern char lbl_8032ABE0[];
extern char lbl_8032ABF8[];
extern char lbl_8032AC0C[];
extern char lbl_8032AC24[];
extern char lbl_8032AC44[];
extern char lbl_8032AC58[];
extern char lbl_8032AC74[];
extern char lbl_8032AC90[];
extern char lbl_8032ACA8[];
extern char lbl_8032ACC4[];
extern char lbl_8032ACDC[];
extern char lbl_8032ACF8[];
extern char lbl_8032AD10[];
extern char lbl_8032AD2C[];
extern char lbl_8032AD48[];
extern char lbl_8032AD60[];
extern char lbl_8032AD78[];
extern char lbl_8032AD90[];
extern char lbl_8032ADA8[];
extern char lbl_8032ADBC[];
extern char lbl_8032ADD8[];
extern char lbl_8032ADEC[];
extern char lbl_8032AE08[];
extern char lbl_8032AE24[];
extern char lbl_8032AE38[];
extern char lbl_8032AE54[];
extern char lbl_8032AE6C[];
extern char lbl_8032AE80[];
extern char lbl_8032AE94[];
extern char lbl_8032AEAC[];
extern char lbl_8032AEC0[];
extern char lbl_8032AEDC[];
extern char lbl_8032AEF4[];
extern char lbl_8032AF10[];
extern char lbl_8032AF2C[];
extern char lbl_8032AF44[];
extern char lbl_8032AF64[];
extern char lbl_8032AF7C[];
extern char lbl_8032AF98[];
extern char lbl_8032AFB4[];
extern char lbl_8032AFD8[];
extern char lbl_8032AFF0[];
extern char lbl_8032B004[];
extern char lbl_8032B028[];
extern char lbl_8032B040[];
extern char lbl_8032B05C[];
extern char lbl_8032B084[];
extern char lbl_8032B0A0[];
extern char lbl_8032B0B4[];
extern char lbl_8032B0D0[];
extern char lbl_8032B0E8[];
extern char lbl_8032B0FC[];
extern char lbl_8032B114[];
extern char lbl_8032B128[];
extern char lbl_8032B140[];
extern char lbl_8032B15C[];
extern char lbl_8032B174[];
extern char lbl_8032B190[];
extern char lbl_8032B1A8[];
extern char lbl_8032B1C4[];
extern char lbl_8032B1DC[];
extern char lbl_8032B1F4[];
extern char lbl_8032B208[];
extern char lbl_8032B21C[];
extern char lbl_8032B234[];
extern char lbl_8032B248[];
extern char lbl_8032B260[];
extern char lbl_8032B274[];
extern char lbl_8032B28C[];
extern char lbl_8032B2A0[];
extern char lbl_8032B2B4[];
extern char lbl_8032B2C8[];
extern char lbl_8032B2E4[];
extern char lbl_8032B300[];
extern char lbl_8032B318[];
extern char lbl_8032B32C[];
extern char lbl_8032B344[];
extern char lbl_8032B358[];
extern char lbl_8032B36C[];
extern char lbl_8032B378[];
extern char lbl_8032B388[];
extern char lbl_8032B3A0[];
extern char lbl_8032B3B8[];
extern char lbl_8032B3D4[];
extern char lbl_8032B3EC[];
extern char lbl_8032B404[];
extern char lbl_8032B418[];
extern char lbl_8032B434[];
extern char lbl_8032B45C[];
extern char lbl_8032B474[];
extern char lbl_8032B490[];
extern char lbl_8032B4A4[];
extern char lbl_8032B4BC[];
extern char lbl_8032B4DC[];
extern char lbl_8032B4F8[];
extern char lbl_8032B510[];
extern char lbl_8032B528[];
extern char lbl_8032B548[];
extern char lbl_8032B560[];
extern char lbl_8032B574[];
extern char lbl_8032B588[];
extern char lbl_8032B59C[];
extern char lbl_8032B5AC[];
extern char lbl_8032B5C8[];
extern char lbl_8032B5E4[];
extern char lbl_8032B5FC[];
extern char lbl_8032B614[];
extern char lbl_8032B630[];
extern char lbl_8032B64C[];
extern char lbl_8032B66C[];
extern char lbl_8032B688[];
extern char lbl_8032B6A4[];
extern char lbl_8032B6B8[];
extern char lbl_8032B6D4[];
extern char lbl_8032B6F0[];
extern char lbl_8032B70C[];
extern char lbl_8032B728[];
extern char lbl_8032B744[];
extern char lbl_8032B760[];
extern char lbl_8032B778[];
extern char lbl_8032B794[];
extern char lbl_8032B7B0[];
extern char lbl_8032B7C4[];
extern char lbl_8032B7DC[];
extern char lbl_8032B7F8[];
extern char lbl_8032B814[];
extern char lbl_8032B824[];
extern char lbl_8032B844[];
extern char lbl_8032B860[];
extern char lbl_8032B880[];
extern char lbl_8032B89C[];
extern char lbl_8032B8BC[];
extern char lbl_8032B8D4[];
extern char lbl_8032B8F4[];
extern char lbl_8032B910[];
extern char lbl_8032B930[];
extern char lbl_8032B944[];
extern char lbl_8032B958[];
extern char lbl_8032B96C[];
extern char lbl_8032B980[];
extern char lbl_8032B990[];
extern char lbl_8032B9A4[];
extern char lbl_8032B9B8[];
extern char lbl_8032B9D4[];
extern char lbl_8032B9E4[];
extern char lbl_8032B9FC[];
extern char lbl_8032BA10[];
extern char lbl_8032BA24[];
extern char lbl_8032BA38[];
extern char lbl_8032BA4C[];
extern char lbl_8032BA60[];
extern char lbl_8032BA78[];
extern char lbl_8032BA8C[];
extern char lbl_8032BAA0[];
extern char lbl_8032BAB4[];
extern char lbl_8032BACC[];
extern char lbl_8032BAE4[];
extern char lbl_8032BAF8[];
extern char lbl_8032BB0C[];
extern char lbl_8032BB24[];
extern char lbl_8032BB3C[];
extern char lbl_8032BB50[];
extern char lbl_8032BB60[];
extern char lbl_8032BB70[];
extern char lbl_8032BB80[];
extern char lbl_8032BB90[];
extern char lbl_8032BBA0[];
extern char lbl_8032BBB0[];
extern char lbl_8032BBC0[];
extern char lbl_8032BBD0[];
extern char lbl_8032BBE0[];
extern char lbl_8032BBF0[];
extern char lbl_8032BC00[];
extern char lbl_8032BC14[];
extern char lbl_8032BC28[];
extern char lbl_8032BC3C[];
extern char lbl_8032BC4C[];
extern char lbl_8032BC60[];
extern char lbl_8032BC78[];
extern char lbl_8032BC90[];
extern char lbl_8032BCA8[];
extern char lbl_8032BCC0[];
extern char lbl_8032BCDC[];
extern char lbl_8032BCF0[];
extern char lbl_8032BD08[];
extern char lbl_8032BD20[];
extern char lbl_8032BD3C[];
extern char lbl_8032BD54[];
extern char lbl_8032BD6C[];
extern char lbl_8032BD7C[];
extern char lbl_8032BD98[];
extern char lbl_8032BDB4[];
extern char lbl_8032BDCC[];
extern char lbl_8032BDD8[];
extern char lbl_8032BDF8[];
extern char lbl_8032BE14[];
extern char lbl_8032BE30[];
extern char lbl_8032BE48[];
extern char lbl_8032BE58[];
extern char lbl_8032BE70[];
extern char lbl_8032BE88[];
extern char lbl_8032BEA0[];
extern char lbl_8032BEB4[];
extern char lbl_8032BEC4[];
extern char lbl_8032BED4[];
extern char lbl_8032BEF0[];
extern char lbl_8032BF0C[];
extern char lbl_8032BF28[];
extern char lbl_8032BF44[];
extern char lbl_8032BF60[];
extern char lbl_8032BF78[];
extern char lbl_8032BF8C[];
extern char lbl_8032BF98[];
extern char lbl_8032BFA4[];
extern char lbl_8032BFB4[];
extern char lbl_8032BFC4[];
extern char lbl_8032BFD4[];
extern char lbl_8032BFF0[];
extern char lbl_8032C000[];
extern char lbl_8032C010[];
extern char lbl_8032C020[];
extern char lbl_8032C030[];
extern char lbl_8032C040[];
extern char lbl_8032C054[];
extern char lbl_8032C064[];
extern char lbl_8032C078[];
extern char lbl_8032C084[];
extern char lbl_8032C090[];
extern char lbl_8032C09C[];
extern char lbl_8032C0A8[];
extern char lbl_8032C0B4[];
extern char lbl_8032C0C0[];
extern char lbl_8032C0CC[];
extern char lbl_8032C0D8[];
extern char lbl_8032C0E4[];
extern char lbl_8032C0F0[];
extern char lbl_8032C100[];
extern char lbl_8032C110[];
extern char lbl_8032C124[];
extern char lbl_8032C138[];
extern char lbl_8032C14C[];
extern char lbl_8032C15C[];
extern char lbl_8032C16C[];
extern char lbl_8032C17C[];
extern char lbl_8032C18C[];
extern char lbl_8032C19C[];
extern char lbl_8032C1B4[];
extern char lbl_8032C1C8[];
extern char lbl_8032C1DC[];
extern char lbl_8032C1F0[];
extern char lbl_8032C200[];
extern char lbl_8032C214[];
extern char lbl_8032C224[];
extern char lbl_8032C238[];
extern char lbl_8032C248[];
extern char lbl_8032C258[];
extern char lbl_8032C268[];
extern char lbl_8032C278[];
extern char lbl_8032C294[];
extern char lbl_8032C2B4[];
extern char lbl_8032C2D8[];
extern char lbl_8032C2FC[];
extern char lbl_8032C31C[];
extern char lbl_8032C33C[];
extern char lbl_8032C350[];
extern char lbl_8032C364[];
extern char lbl_8032C378[];
extern char lbl_8032C388[];
extern char lbl_8032C39C[];
extern char lbl_8032C3AC[];
extern char lbl_8032C3BC[];
extern char lbl_8032C3D8[];
extern char lbl_8032C3F8[];
extern char lbl_8032C418[];
extern char lbl_8032C438[];
extern char lbl_8032C458[];
extern char lbl_8032C478[];
extern char lbl_8032C498[];
extern char lbl_8032C4B8[];
extern char lbl_8032C4D8[];
extern char lbl_8032C4F8[];
extern char lbl_8032C518[];
extern char lbl_8032C524[];
extern char lbl_8032C538[];
extern char lbl_8032C548[];
extern char lbl_8032C554[];
extern char lbl_8032C564[];
extern char lbl_8032C574[];
extern char lbl_8032C590[];
extern char lbl_8032C59C[];
extern char lbl_8032C5A8[];
extern char lbl_8032C5B4[];
extern char lbl_8032C5C0[];
extern char lbl_8032C5D4[];
extern char lbl_8032C5E8[];
extern char lbl_8032C5FC[];
extern char lbl_8032C60C[];
extern char lbl_8032C61C[];
extern char lbl_8032C630[];
extern char lbl_8032C64C[];
extern char lbl_8032C664[];
extern char lbl_8032C678[];
extern char lbl_8032C68C[];
extern char lbl_8032C6A0[];
extern char lbl_8032C6B0[];
extern char lbl_8032C6C4[];
extern char lbl_8032C6D8[];
extern char lbl_8032C6E4[];
extern char lbl_8032C700[];
extern char lbl_8032C710[];
extern char lbl_8032C734[];
extern char lbl_8032C758[];
extern char lbl_8032C778[];
extern char lbl_8032C798[];
extern char lbl_8032C7B0[];
extern char lbl_8032C7C8[];
extern char lbl_8032C7E0[];
extern char lbl_8032C7F8[];
extern char lbl_8032C810[];
extern char lbl_8032C82C[];
extern char lbl_8032C848[];
extern char lbl_8032C85C[];
extern char lbl_8032C86C[];
extern char lbl_8032C880[];
extern char lbl_8032C88C[];
extern char lbl_8032C8A4[];
extern char lbl_8032C8B4[];
extern char lbl_8032C8C8[];
extern char lbl_8032C8D4[];
extern char lbl_8032C8E4[];
extern char lbl_8032C8F4[];
extern char lbl_8032C904[];
extern char lbl_8032C91C[];
extern char lbl_8032C930[];
extern char lbl_8032C944[];
extern char lbl_8032C950[];
extern char lbl_8032C960[];
extern char lbl_8032C970[];
extern char lbl_8032C980[];
extern char lbl_8032C9A0[];
extern char lbl_8032C9B4[];
extern char lbl_8032C9C8[];
extern char lbl_8032C9DC[];
extern char lbl_8032C9F4[];
extern char lbl_8032CA0C[];
extern char lbl_8032CA20[];
extern char lbl_8032CA34[];
extern char lbl_8032CA44[];
extern char lbl_8032CA5C[];
extern char lbl_8032CA70[];
extern char lbl_8032CA80[];
extern char lbl_8032CA90[];
extern char lbl_8032CAA4[];
extern char lbl_8032CAB8[];
extern char lbl_8032CACC[];
extern char lbl_8032CAE0[];
extern char lbl_8032CAF4[];
extern char lbl_8032CB0C[];
extern char lbl_8032CB20[];
extern char lbl_806D5850[];
extern char lbl_806D5858[];
extern char lbl_806D5860[];

#pragma explicit_zero_data on   /* zero-initialised objects stay in the data section */
#pragma force_active on

SpriteAnimEntry g_itemDescriptorTable_data_8041A4F8[11] = {
    { 1, 0.0f, 0.0f },
    { 0, 0.0f, 39.0f },
    { 0, 0.0f, 29.0f },
    { 0, 0.0f, 59.0f },
    { 0, 0.0f, 3599.0f },
    { 0, 0.0f, 99.0f },
    { 0, 0.0f, 14.0f },
    { 0, 0.0f, 119.0f },
    { 0, 1.0f, 79.0f },
    { 0, 0.0f, 70.0f },
    { 0, 0.0f, 20.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A57C[2] = {
    { 0, 1.0f, 60.0f },
    { 0, 71.0f, 110.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A594[3] = {
    { 1, 0.0f, 0.0f },
    { 1, 0.0f, 15.0f },
    { 0, 91.0f, 150.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A5B8[2] = {
    { 1, 0.0f, 0.0f },
    { 0, 0.0f, 39.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A5D0[2] = {
    { 0, 1.0f, 60.0f },
    { 1, 121.0f, 260.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A5E8[3] = {
    { 0, 1.0f, 60.0f },
    { 1, 80.0f, 120.0f },
    { 0, 140.0f, 200.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A60C[6] = {
    { 1, 81.0f, 140.0f },
    { 0, 141.0f, 170.0f },
    { 1, 171.0f, 200.0f },
    { 0, 201.0f, 320.0f },
    { 1, 321.0f, 390.0f },
    { 0, 1.0f, 40.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A654[2] = {
    { 1, 0.0f, 0.0f },
    { 1, 0.0f, 14.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A66C[6] = {
    { 0, 0.0f, 69.0f },
    { 1, 71.0f, 80.0f },
    { 1, 81.0f, 140.0f },
    { 0, 141.0f, 210.0f },
    { 1, 211.0f, 297.0f },
    { 1, 297.0f, 297.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A6B4[6] = {
    { 0, 1.0f, 60.0f },
    { 1, 61.0f, 120.0f },
    { 0, 121.0f, 260.0f },
    { 1, 261.0f, 290.0f },
    { 1, 291.0f, 320.0f },
    { 0, 330.0f, 359.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A6FC[6] = {
    { 0, 1.0f, 60.0f },
    { 1, 61.0f, 120.0f },
    { 0, 121.0f, 290.0f },
    { 1, 291.0f, 320.0f },
    { 1, 321.0f, 350.0f },
    { 0, 360.0f, 419.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A744[10] = {
    { 1, 0.0f, 4.0f },
    { 1, 5.0f, 9.0f },
    { 1, 10.0f, 14.0f },
    { 1, 15.0f, 19.0f },
    { 1, 20.0f, 24.0f },
    { 1, 25.0f, 29.0f },
    { 1, 30.0f, 34.0f },
    { 1, 35.0f, 39.0f },
    { 1, 40.0f, 44.0f },
    { 1, 45.0f, 49.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A7BC[6] = {
    { 0, 1.0f, 60.0f },
    { 1, 61.0f, 140.0f },
    { 0, 1.0f, 60.0f },
    { 1, 141.0f, 170.0f },
    { 1, 171.0f, 200.0f },
    { 0, 211.0f, 239.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A804[6] = {
    { 0, 1.0f, 90.0f },
    { 1, 91.0f, 170.0f },
    { 0, 1.0f, 90.0f },
    { 1, 171.0f, 200.0f },
    { 1, 201.0f, 230.0f },
    { 0, 241.0f, 299.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A84C[7] = {
    { 1, 0.0f, 30.0f },
    { 0, 31.0f, 69.0f },
    { 1, 70.0f, 90.0f },
    { 0, 91.0f, 120.0f },
    { 1, 121.0f, 153.0f },
    { 1, 127.0f, 127.0f },
    { 1, 123.0f, 123.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A8A0[3] = {
    { 0, 0.0f, 4.0f },
    { 1, 4.0f, 12.0f },
    { 1, 12.0f, 17.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A8C4[3] = {
    { 0, 1.0f, 60.0f },
    { 0, 91.0f, 150.0f },
    { 0, 191.0f, 308.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A8E8[4] = {
    { 1, 0.0f, 0.0f },
    { 0, 1.0f, 80.0f },
    { 0, 81.0f, 160.0f },
    { 0, 161.0f, 240.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A918[3] = {
    { 0, 1.0f, 120.0f },
    { 1, 241.0f, 270.0f },
    { 0, 330.0f, 389.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A93C[7] = {
    { 0, 0.0f, 40.0f },
    { 1, 81.0f, 90.0f },
    { 0, 131.0f, 168.0f },
    { 1, 211.0f, 230.0f },
    { 0, 231.0f, 270.0f },
    { 1, 311.0f, 330.0f },
    { 0, 331.0f, 370.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A990[4] = {
    { 0, 1.0f, 60.0f },
    { 1, 60.0f, 80.0f },
    { 0, 81.0f, 140.0f },
    { 1, 160.0f, 189.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A9C0[7] = {
    { 0, 1.0f, 60.0f },
    { 1, 135.0f, 200.0f },
    { 0, 231.0f, 260.0f },
    { 1, 301.0f, 360.0f },
    { 1, 361.0f, 380.0f },
    { 1, 381.0f, 480.0f },
    { 1, 481.0f, 520.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AA14[4] = {
    { 0, 1.0f, 60.0f },
    { 0, 321.0f, 440.0f },
    { 1, 561.0f, 650.0f },
    { 1, 131.0f, 190.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AA44[5] = {
    { 0, 1.0f, 60.0f },
    { 1, 121.0f, 140.0f },
    { 0, 201.0f, 260.0f },
    { 0, 440.0f, 558.0f },
    { 1, 680.0f, 718.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AA80[5] = {
    { 0, 370.0f, 429.0f },
    { 1, 1.0f, 60.0f },
    { 0, 1.0f, 60.0f },
    { 0, 1.0f, 60.0f },
    { 1, 1.0f, 60.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AABC[4] = {
    { 0, 1.0f, 400.0f },
    { 1, 401.0f, 460.0f },
    { 0, 461.0f, 498.0f },
    { 1, 0.0f, 0.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AAEC[4] = {
    { 0, 1.0f, 140.0f },
    { 1, 141.0f, 200.0f },
    { 0, 201.0f, 240.0f },
    { 1, 0.0f, 0.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AB1C[3] = {
    { 0, 1.0f, 240.0f },
    { 1, 241.0f, 300.0f },
    { 0, 301.0f, 340.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AB40[5] = {
    { 0, 431.0f, 509.0f },
    { 0, 680.0f, 770.0f },
    { 0, 1.0f, 40.0f },
    { 0, 171.0f, 260.0f },
    { 0, 830.0f, 919.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AB7C[2] = {
    { 1, 0.0f, 0.0f },
    { 0, 1.0f, 79.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AB94[4] = {
    { 0, 1.0f, 60.0f },
    { 1, 121.0f, 150.0f },
    { 0, 211.0f, 270.0f },
    { 1, 331.0f, 360.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041ABC4[3] = {
    { 0, 1.0f, 60.0f },
    { 1, 140.0f, 170.0f },
    { 0, 201.0f, 229.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041ABE8[3] = {
    { 1, 0.0f, 30.0f },
    { 0, 60.0f, 90.0f },
    { 0, 0.0f, 30.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AC0C[2] = {
    { 0, 1.0f, 80.0f },
    { 0, 80.0f, 158.0f }
};

ItemModelRow g_itemDescriptorTable[203] = {
    { lbl_8032A9F8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AA04, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA1C },
    { lbl_8032AA30, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AA5C, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AA78, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AA90, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AAAC },
    { lbl_8032AAC0, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AAD8, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AAF4, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AB10 },
    { lbl_8032AB28, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AB3C, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AB54, g_itemDescriptorTable_data_8041A5B8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AB6C },
    { lbl_8032AB84, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AB98, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ABB0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ABC8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ABE0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ABF8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC0C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC24, g_itemDescriptorTable_data_8041A4F8, 13.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC44, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC58, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC74, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC90, g_itemDescriptorTable_data_8041A4F8, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ACA8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ACC4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ACDC, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ACF8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD10, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD2C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD48, g_itemDescriptorTable_data_8041A4F8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD60, g_itemDescriptorTable_data_8041A4F8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD78, g_itemDescriptorTable_data_8041A4F8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD90, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ADA8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ADBC, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ADD8, g_itemDescriptorTable_data_8041A4F8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ADEC, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE08, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE24, g_itemDescriptorTable_data_8041A5D0, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE38, g_itemDescriptorTable_data_8041A4F8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE54, g_itemDescriptorTable_data_8041A5E8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE6C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE80, g_itemDescriptorTable_data_8041A60C, 5.5f, 1, { 0, 0, 0 }, lbl_8032AE94 },
    { lbl_8032AEAC, g_itemDescriptorTable_data_8041A654, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AEC0, g_itemDescriptorTable_data_8041A66C, 5.0f, 1, { 0, 0, 0 }, lbl_8032AEDC },
    { lbl_8032AEF4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF10, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF2C, g_itemDescriptorTable_data_8041A6B4, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF44, g_itemDescriptorTable_data_8041A744, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF64, g_itemDescriptorTable_data_8041A6FC, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF7C, g_itemDescriptorTable_data_8041A744, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF98, g_itemDescriptorTable_data_8041A7BC, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AFB4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AFD8, g_itemDescriptorTable_data_8041A804, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AFF0, g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, lbl_8032B004 },
    { lbl_8032B028, g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, lbl_8032B004 },
    { lbl_8032B040, g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, lbl_8032B05C },
    { lbl_8032B084, g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, lbl_8032B004 },
    { lbl_8032B0A0, g_itemDescriptorTable_data_8041A4F8, 2.0f, 1, { 0, 0, 0 }, lbl_8032B0B4 },
    { lbl_8032B0D0, g_itemDescriptorTable_data_8041A4F8, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B0E8, g_itemDescriptorTable_data_8041A4F8, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B0FC, g_itemDescriptorTable_data_8041A4F8, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B114, g_itemDescriptorTable_data_8041A8A0, 4.0f, 1, { 0, 0, 0 }, lbl_8032B128 },
    { lbl_8032B140, g_itemDescriptorTable_data_8041A8C4, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B15C, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032B174 },
    { lbl_8032B190, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032B1A8 },
    { lbl_8032B1C4, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032B1DC },
    { lbl_8032B1F4, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032B208 },
    { lbl_8032B21C, g_itemDescriptorTable_data_8041A4F8, 3.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B234, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032B248 },
    { lbl_8032B260, g_itemDescriptorTable_data_8041A4F8, 3.0f, 1, { 0, 0, 0 }, lbl_8032B274 },
    { lbl_8032B28C, g_itemDescriptorTable_data_8041A4F8, 3.0f, 1, { 0, 0, 0 }, lbl_8032B2A0 },
    { lbl_8032B2B4, g_itemDescriptorTable_data_8041A8E8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B2C8, g_itemDescriptorTable_data_8041A4F8, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B2E4, g_itemDescriptorTable_data_8041A4F8, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B300, g_itemDescriptorTable_data_8041A4F8, 7.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B318, g_itemDescriptorTable_data_8041A918, 2.7f, 1, { 0, 0, 0 }, lbl_8032B32C },
    { lbl_8032B344, g_itemDescriptorTable_data_8041A93C, 17.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B358, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B36C, g_itemDescriptorTable_data_8041A4F8, 25.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B378, g_itemDescriptorTable_data_8041A4F8, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B388, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B3A0, g_itemDescriptorTable_data_8041A990, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B3B8, g_itemDescriptorTable_data_8041A9C0, 5.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B3D4, g_itemDescriptorTable_data_8041AA14, 1.5f, 1, { 0, 0, 0 }, lbl_8032B3EC },
    { lbl_8032B3D4, g_itemDescriptorTable_data_8041AA14, 5.0f, 1, { 0, 0, 0 }, lbl_8032B404 },
    { lbl_8032B418, g_itemDescriptorTable_data_8041A4F8, 3.0f, 1, { 0, 0, 0 }, lbl_8032B434 },
    { lbl_8032B45C, g_itemDescriptorTable_data_8041AA44, 2.0f, 1, { 0, 0, 0 }, lbl_8032B474 },
    { lbl_8032B490, g_itemDescriptorTable_data_8041AA80, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B4A4, g_itemDescriptorTable_data_8041AABC, 2.0f, 1, { 0, 0, 0 }, lbl_8032B4BC },
    { lbl_8032B4DC, g_itemDescriptorTable_data_8041AAEC, 2.0f, 1, { 0, 0, 0 }, lbl_8032B4F8 },
    { lbl_8032B510, g_itemDescriptorTable_data_8041AB1C, 2.0f, 1, { 0, 0, 0 }, lbl_8032B528 },
    { lbl_8032B548, g_itemDescriptorTable_data_8041AB40, 5.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B560, g_itemDescriptorTable_data_8041A4F8, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B574, g_itemDescriptorTable_data_8041A4F8, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B588, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B59C, g_itemDescriptorTable_data_8041A4F8, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B5AC, g_itemDescriptorTable_data_8041AB7C, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B5C8, g_itemDescriptorTable_data_8041A4F8, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B5E4, g_itemDescriptorTable_data_8041A4F8, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B5FC, g_itemDescriptorTable_data_8041A4F8, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B614, g_itemDescriptorTable_data_8041A4F8, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B630, g_itemDescriptorTable_data_8041A4F8, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B64C, g_itemDescriptorTable_data_8041A4F8, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B66C, g_itemDescriptorTable_data_8041A4F8, 1.8f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B688, g_itemDescriptorTable_data_8041A4F8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B6A4, g_itemDescriptorTable_data_8041A4F8, 3.5f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B6B8, g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, lbl_8032B6D4 },
    { lbl_8032B6F0, g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, lbl_8032B70C },
    { lbl_8032B728, g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, lbl_8032B744 },
    { lbl_8032B760, g_itemDescriptorTable_data_8041A4F8, 8.0f, 1, { 0, 0, 0 }, lbl_8032B778 },
    { lbl_8032B794, g_itemDescriptorTable_data_8041A4F8, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B7B0, g_itemDescriptorTable_data_8041ABC4, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B7C4, g_itemDescriptorTable_data_8041A4F8, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B7DC, g_itemDescriptorTable_data_8041ABE8, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B7F8, g_itemDescriptorTable_data_8041A4F8, 2.5f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B814, g_itemDescriptorTable_data_8041A4F8, 13.0f, 1, { 0, 0, 0 }, lbl_8032B824 },
    { lbl_8032B844, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B860, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B880, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B89C, g_itemDescriptorTable_data_8041A4F8, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B844, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC90, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B8BC, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B8D4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B8F4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B910, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B930, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B944, g_itemDescriptorTable_data_8041A4F8, 6.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B958, g_itemDescriptorTable_data_8041A4F8, 7.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B96C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B980, g_itemDescriptorTable_data_8041A4F8, 5.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B990, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B9A4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_8032B9B8 },
    { lbl_8032B9D4, g_itemDescriptorTable_data_8041A4F8, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B9E4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B9FC, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA10, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA24, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA38, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA4C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA60, g_itemDescriptorTable_data_8041A57C, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA78, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA8C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BAA0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BAB4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BACC, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BAE4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B880, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B89C, g_itemDescriptorTable_data_8041A4F8, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BAF8, g_itemDescriptorTable_data_8041A594, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB0C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB24, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB3C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032A9F8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB50, g_itemDescriptorTable_data_8041AC0C, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB60, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB70, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB80, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB90, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBA0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBB0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBC0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBD0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBE0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBF0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC00, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC14, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC28, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC3C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC4C, g_itemDescriptorTable_data_8041A4F8, 2.0f, 1, { 0, 0, 0 }, lbl_8032BC60 },
    { lbl_8032BC78, g_itemDescriptorTable_data_8041A4F8, 2.0f, 1, { 0, 0, 0 }, lbl_8032BC90 },
    { lbl_8032BCA8, g_itemDescriptorTable_data_8041A4F8, 2.0f, 1, { 0, 0, 0 }, lbl_8032BCC0 },
    { lbl_8032BCDC, g_itemDescriptorTable_data_8041A4F8, 2.0f, 1, { 0, 0, 0 }, lbl_8032BCF0 },
    { lbl_8032BD08, g_itemDescriptorTable_data_8041A4F8, 2.0f, 1, { 0, 0, 0 }, lbl_8032BD20 },
    { lbl_8032BD3C, g_itemDescriptorTable_data_8041A4F8, 2.0f, 1, { 0, 0, 0 }, lbl_8032BD54 },
    { lbl_8032BD6C, g_itemDescriptorTable_data_8041A4F8, 2.0f, 1, { 0, 0, 0 }, lbl_8032BD7C },
    { lbl_806D5858, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BD98, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BDB4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B084, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BDCC, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BDD8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BDF8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE14, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE30, g_itemDescriptorTable_data_8041A4F8, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE48, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE58, g_itemDescriptorTable_data_8041A4F8, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE70, g_itemDescriptorTable_data_8041A4F8, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE88, g_itemDescriptorTable_data_8041A4F8, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BEA0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BEB4, g_itemDescriptorTable_data_8041A4F8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD78, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD60, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BEC4, g_itemDescriptorTable_data_8041A4F8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BED4, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BEF0, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BF0C, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BF28, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032BF44, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032BF60, g_itemDescriptorTable_data_8041A4F8, 4.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032A9F8, g_itemDescriptorTable_data_8041A4F8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 }
};

EffectModelRow lbl_8041BC00[152] = {
    { lbl_8032A9F8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BF78, 1, { 0, 0, 0 }, 15, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BF8C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BF98, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BFA4, 1, { 0, 0, 0 }, 15, 1, { 0, 0, 0 }, 0 },
    { lbl_8032BFB4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BFC4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BFD4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_806D5860, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BFF0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C000, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C010, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C020, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C030, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C040, 1, { 0, 0, 0 }, 29, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C054, 1, { 0, 0, 0 }, 23, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C064, 1, { 0, 0, 0 }, 59, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C078, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C084, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C090, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C09C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0A8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0C0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0CC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0D8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0E4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0F0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C100, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C110, 1, { 0, 0, 0 }, 59, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C124, 1, { 0, 0, 0 }, 59, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C138, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C14C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C15C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C16C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C17C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C18C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C19C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C1B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C1C8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C1DC, 1, { 0, 0, 0 }, 30, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C1F0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C200, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C214, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C224, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C238, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C248, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C258, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C268, 1, { 0, 0, 0 }, 45, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C278, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C294, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C2B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C2D8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C2FC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C31C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C33C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C350, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C364, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C378, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C388, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C39C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C3AC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C3BC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C3D8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C3F8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C418, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C438, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C458, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C478, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C498, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C4B8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C4D8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C4F8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C518, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C524, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C538, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C548, 0, { 0, 0, 0 }, 30, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C554, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C564, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C574, 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C590, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C59C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5A8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5C0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5D4, 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C5E8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5FC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C60C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C61C, 1, { 0, 0, 0 }, 4, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C630, 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C64C, 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C664, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C678, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C68C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C6A0, 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C6B0, 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C6C4, 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C6D8, 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C6E4, 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C700, 1, { 0, 0, 0 }, 15, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C710, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C734, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C758, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C778, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C798, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C7B0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C7C8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C7E0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C7F8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C810, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C82C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C848, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C85C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C86C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C880, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C88C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8A4, 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C8B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8C8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8D4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8E4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8F4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C904, 1, { 0, 0, 0 }, 33, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C91C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C930, 1, { 0, 0, 0 }, 30, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C944, 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C950, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C960, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C970, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C980, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9A0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9C8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9DC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9F4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA0C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA20, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA34, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA44, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA5C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA70, 1, { 0, 0, 0 }, 27, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA80, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA90, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CAA4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CAB8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CACC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CAE0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CAF4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CB0C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CB20, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BB3C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 }
};

#pragma force_active reset
