/* The race-context unit, 0x80099994..0x8009DD64: the card-name check,
 * the per-course tables, the race/rank/kart-slot accessors, SetCourseParams,
 * the cold reset and clGame (teSingleton<clGame>, names from the game's
 * RTTI, tools/rtti_classes.py) with its singleton. One TU: the class names
 * sit in this unit's .rodata/.sdata2 and its tables follow the unit's .data.
 *
 * -inline deferred: the functions are defined in reverse address order;
 * the data definitions come first, in address order. The C parts are
 * compiled as C (C_REGION, `#pragma cplusplus`). */
#include "game/types/text_word.h"
#include "game/types/c_region.h"
C_REGION_BEGIN

/* ==== per-course tables (0x80401118..0x8040E1C4) ==== */
extern const char lbl_8031866C[];
extern const char lbl_8031867C[];
extern const char lbl_80318690[];
extern const char lbl_803186A4[];
extern const char lbl_803186B4[];
extern const char lbl_803186C8[];
extern const char lbl_803186DC[];
extern const char lbl_803186EC[];
extern const char lbl_80318700[];
extern const char lbl_80318714[];
extern const char lbl_80318724[];
extern const char lbl_80318738[];
extern const char lbl_8031874C[];
extern const char lbl_8031875C[];
extern const char lbl_80318770[];
extern const char lbl_80318784[];
extern const char lbl_80318798[];
extern const char lbl_803187B0[];
extern const char lbl_803187C8[];
extern const char lbl_803187D8[];
extern const char lbl_803187EC[];
extern const char lbl_80318800[];
extern const char lbl_80318810[];
extern const char lbl_80318824[];
extern const char lbl_80318838[];
extern const char lbl_80318848[];
extern const char lbl_8031885C[];
extern const char lbl_80318870[];
extern const char lbl_80318884[];
extern const char lbl_8031889C[];
extern const char lbl_803188B4[];
extern const char lbl_803188C8[];
extern const char lbl_803188E0[];
extern const char lbl_803188F8[];
extern const char lbl_8031890C[];
extern const char lbl_80318924[];
extern const char lbl_8031893C[];
extern const char lbl_80318950[];
extern const char lbl_80318968[];
extern const char lbl_80318980[];
extern const char lbl_80318990[];
extern const char lbl_803189A4[];
extern const char lbl_803189B8[];
extern const char lbl_803189C8[];
extern const char lbl_803189DC[];
extern const char lbl_803189F0[];
extern const char lbl_80318A00[];
extern const char lbl_80318A14[];
extern const char lbl_80318A28[];
extern const char lbl_80318A38[];
extern const char lbl_80318A4C[];
extern const char lbl_80318A60[];
extern const char lbl_80318A70[];
extern const char lbl_80318A84[];
extern const char lbl_80318A98[];
extern const char lbl_80318AAC[];
extern const char lbl_80318AC4[];
extern const char lbl_80318ADC[];
extern const char lbl_80318AEC[];
extern const char lbl_80318B00[];
extern const char lbl_80318B14[];
extern const char lbl_80318B24[];
extern const char lbl_80318B38[];
extern const char lbl_80318B4C[];
extern const char lbl_80318B5C[];
extern const char lbl_80318B70[];
extern const char lbl_80318B84[];
extern const char lbl_80318B98[];
extern const char lbl_80318BB0[];
extern const char lbl_80318BC8[];
extern const char lbl_80318BDC[];
extern const char lbl_80318BF4[];
extern const char lbl_80318C0C[];
extern const char lbl_80318C20[];
extern const char lbl_80318C38[];
extern const char lbl_80318C50[];
extern const char lbl_80318C64[];
extern const char lbl_80318C7C[];
extern const char lbl_80318C94[];
extern const char lbl_80318CA8[];
extern const char lbl_80318CC0[];
extern const char lbl_80318CD8[];
extern const char lbl_80318CEC[];
extern const char lbl_80318D04[];
extern const char lbl_80318D1C[];
extern const char lbl_80318D30[];
extern const char lbl_80318D48[];
extern const char lbl_80318D60[];
extern const char lbl_80318D74[];
extern const char lbl_80318D8C[];
extern const char lbl_80318DA4[];
extern const char lbl_80318DB8[];
extern const char lbl_80318DD0[];
extern const char lbl_80318DE8[];
extern const char lbl_80318DFC[];
extern const char lbl_80318E14[];
extern const char lbl_80318E2C[];
extern const char lbl_80318E40[];
extern const char lbl_80318E58[];
extern const char lbl_80318E70[];
extern const char lbl_80318E84[];
extern const char lbl_80318E9C[];
extern const char lbl_80318EB4[];
extern const char lbl_80318EC8[];
extern const char lbl_80318EE0[];
extern const char lbl_80318EF8[];
extern const char lbl_80318F10[];
extern const char lbl_80318F2C[];
extern const char lbl_80318F48[];
extern const char lbl_80318F5C[];
extern const char lbl_80318F74[];
extern const char lbl_80318F8C[];
extern const char lbl_80318FA0[];
extern const char lbl_80318FB8[];
extern const char lbl_80318FD0[];
extern const char lbl_80318FE4[];
extern const char lbl_80318FFC[];
extern const char lbl_80319014[];
extern const char lbl_80319028[];
extern const char lbl_80319040[];
extern const char lbl_80319054[];
extern const char lbl_8031906C[];
extern const char lbl_80319084[];
extern const char lbl_80319098[];
extern const char lbl_803190B4[];
extern const char lbl_803190D0[];
extern const char lbl_803190E4[];
extern const char lbl_80319100[];
extern const char lbl_8031911C[];
extern const char lbl_80319130[];
extern const char lbl_80319140[];
extern const char lbl_80319150[];
extern const char lbl_80319168[];
extern const char lbl_80319178[];
extern const char lbl_8031918C[];
extern const char lbl_803191A4[];
extern const char lbl_803191B8[];
extern const char lbl_803191D4[];
extern const char lbl_803191E4[];
extern const char lbl_803191FC[];
extern const char lbl_80319210[];
extern const char lbl_80319228[];
extern const char lbl_80319238[];
extern const char lbl_80319250[];
extern const char lbl_80319264[];
extern const char lbl_80319278[];
extern const char lbl_80319288[];
extern const char lbl_80319298[];
extern const char lbl_803192A8[];
extern const char lbl_803192C0[];
extern const char lbl_803192D4[];
extern const char lbl_803192EC[];
extern const char lbl_80319300[];
extern const char lbl_80319318[];
extern const char lbl_80319330[];
extern const char lbl_80319344[];
extern const char lbl_80319360[];
extern const char lbl_8031937C[];
extern const char lbl_80319390[];
extern const char lbl_803193AC[];
extern const char lbl_803193C8[];
extern const char lbl_803193DC[];
extern const char lbl_803193EC[];
extern const char lbl_803193FC[];
extern const char lbl_80319414[];
extern const char lbl_80319424[];
extern const char lbl_80319438[];
extern const char lbl_80319450[];
extern const char lbl_80319464[];
extern const char lbl_80319480[];
extern const char lbl_80319490[];
extern const char lbl_803194A8[];
extern const char lbl_803194BC[];
extern const char lbl_803194D4[];
extern const char lbl_803194E4[];
extern const char lbl_803194FC[];
extern const char lbl_80319510[];
extern const char lbl_80319524[];
extern const char lbl_80319534[];
extern const char lbl_80319544[];
extern const char lbl_80319554[];
extern const char lbl_8031956C[];
extern const char lbl_80319580[];
extern const char lbl_80319598[];
extern const char lbl_803195B0[];
extern const char lbl_803195C8[];
extern const char lbl_803195DC[];
extern const char lbl_803195F4[];
extern const char lbl_8031960C[];
extern const char lbl_80319624[];
extern const char lbl_8031963C[];
extern const char lbl_80319650[];
extern const char lbl_8031966C[];
extern const char lbl_80319688[];
extern const char lbl_803196A0[];
extern const char lbl_803196B8[];
extern const char lbl_803196CC[];
extern const char lbl_803196E8[];
extern const char lbl_80319704[];
extern const char lbl_8031971C[];
extern const char lbl_80319734[];
extern const char lbl_80319748[];
extern const char lbl_80319758[];
extern const char lbl_80319768[];
extern const char lbl_80319780[];
extern const char lbl_80319790[];
extern const char lbl_803197A4[];
extern const char lbl_803197B8[];
extern const char lbl_803197CC[];
extern const char lbl_803197E4[];
extern const char lbl_803197F8[];
extern const char lbl_80319814[];
extern const char lbl_80319824[];
extern const char lbl_8031983C[];
extern const char lbl_80319850[];
extern const char lbl_80319868[];
extern const char lbl_80319880[];
extern const char lbl_80319898[];
extern const char lbl_803198A8[];
extern const char lbl_803198C0[];
extern const char lbl_803198D4[];
extern const char lbl_803198E8[];
extern const char lbl_803198F8[];
extern const char lbl_80319908[];
extern const char lbl_80319918[];
extern const char lbl_80319930[];
extern const char lbl_80319948[];
extern const char lbl_8031995C[];
extern const char lbl_80319974[];
extern const char lbl_80319988[];
extern const char lbl_803199A0[];
extern const char lbl_803199B4[];
extern const char lbl_803199CC[];
extern const char lbl_803199E4[];
extern const char lbl_803199F8[];
extern const char lbl_80319A14[];
extern const char lbl_80319A30[];
extern const char lbl_80319A44[];
extern const char lbl_80319A60[];
extern const char lbl_80319A7C[];
extern const char lbl_80319A90[];
extern const char lbl_80319AA0[];
extern const char lbl_80319AB0[];
extern const char lbl_80319AC8[];
extern const char lbl_80319AD8[];
extern const char lbl_80319AEC[];
extern const char lbl_80319B04[];
extern const char lbl_80319B18[];
extern const char lbl_80319B34[];
extern const char lbl_80319B44[];
extern const char lbl_80319B5C[];
extern const char lbl_80319B70[];
extern const char lbl_80319B88[];
extern const char lbl_80319B98[];
extern const char lbl_80319BB0[];
extern const char lbl_80319BC4[];
extern const char lbl_80319BD8[];
extern const char lbl_80319BE8[];
extern const char lbl_80319BF8[];
extern const char lbl_80319C08[];
extern const char lbl_80319C20[];
extern const char lbl_80319C38[];
extern const char lbl_80319C4C[];
extern const char lbl_80319C64[];
extern const char lbl_80319C78[];
extern const char lbl_80319C90[];
extern const char lbl_80319CA8[];
extern const char lbl_80319CBC[];
extern const char lbl_80319CD8[];
extern const char lbl_80319CF4[];
extern const char lbl_80319D08[];
extern const char lbl_80319D24[];
extern const char lbl_80319D40[];
extern const char lbl_80319D54[];
extern const char lbl_80319D64[];
extern const char lbl_80319D74[];
extern const char lbl_80319D8C[];
extern const char lbl_80319D9C[];
extern const char lbl_80319DB0[];
extern const char lbl_80319DC8[];
extern const char lbl_80319DDC[];
extern const char lbl_80319DF8[];
extern const char lbl_80319E08[];
extern const char lbl_80319E20[];
extern const char lbl_80319E34[];
extern const char lbl_80319E4C[];
extern const char lbl_80319E5C[];
extern const char lbl_80319E74[];
extern const char lbl_80319E88[];
extern const char lbl_80319E9C[];
extern const char lbl_80319EAC[];
extern const char lbl_80319EBC[];
extern const char lbl_80319ECC[];
extern const char lbl_80319EE4[];
extern const char lbl_80319EF8[];
extern const char lbl_80319F0C[];
extern const char lbl_80319F24[];
extern const char lbl_80319F38[];
extern const char lbl_80319F50[];
extern const char lbl_80319F68[];
extern const char lbl_80319F84[];
extern const char lbl_80319FA0[];
extern const char lbl_80319FB4[];
extern const char lbl_80319FD0[];
extern const char lbl_80319FEC[];
extern const char lbl_8031A000[];
extern const char lbl_8031A01C[];
extern const char lbl_8031A038[];
extern const char lbl_8031A04C[];
extern const char lbl_8031A060[];
extern const char lbl_8031A074[];
extern const char lbl_8031A08C[];
extern const char lbl_8031A0A0[];
extern const char lbl_8031A0B8[];
extern const char lbl_8031A0D4[];
extern const char lbl_8031A0EC[];
extern const char lbl_8031A108[];
extern const char lbl_8031A11C[];
extern const char lbl_8031A134[];
extern const char lbl_8031A14C[];
extern const char lbl_8031A168[];
extern const char lbl_8031A178[];
extern const char lbl_8031A190[];
extern const char lbl_8031A1A4[];
extern const char lbl_8031A1B8[];
extern const char lbl_8031A1CC[];
extern const char lbl_8031A1DC[];
extern const char lbl_8031A1F0[];
extern const char lbl_8031A208[];
extern const char lbl_8031A21C[];
extern const char lbl_8031A234[];
extern const char lbl_8031A250[];
extern const char lbl_8031A264[];
extern const char lbl_8031A27C[];
extern const char lbl_8031A298[];
extern const char lbl_8031A2B4[];
extern const char lbl_8031A2C8[];
extern const char lbl_8031A2E4[];
extern const char lbl_8031A300[];
extern const char lbl_8031A31C[];
extern const char lbl_8031A330[];
extern const char lbl_8031A34C[];
extern const char lbl_8031A368[];
extern const char lbl_8031A384[];
extern const char lbl_8031A398[];
extern const char lbl_8031A3AC[];
extern const char lbl_8031A3C0[];
extern const char lbl_8031A3D8[];
extern const char lbl_8031A3E8[];
extern const char lbl_8031A400[];
extern const char lbl_8031A418[];
extern const char lbl_8031A434[];
extern const char lbl_8031A44C[];
extern const char lbl_8031A468[];
extern const char lbl_8031A47C[];
extern const char lbl_8031A494[];
extern const char lbl_8031A4A8[];
extern const char lbl_8031A4C4[];
extern const char lbl_8031A4E0[];
extern const char lbl_8031A4F0[];
extern const char lbl_8031A508[];
extern const char lbl_8031A51C[];
extern const char lbl_8031A530[];
extern const char lbl_8031A540[];
extern const char lbl_8031A550[];
extern const char lbl_8031A564[];
extern const char lbl_8031A57C[];
extern const char lbl_8031A594[];
extern const char lbl_8031A5B0[];
extern const char lbl_8031A5C4[];
extern const char lbl_8031A5D8[];
extern const char lbl_8031A5EC[];
extern const char lbl_8031A604[];
extern const char lbl_8031A61C[];
extern const char lbl_8031A630[];
extern const char lbl_8031A648[];
extern const char lbl_8031A660[];
extern const char lbl_8031A678[];
extern const char lbl_8031A68C[];
extern const char lbl_8031A6A8[];
extern const char lbl_8031A6C4[];
extern const char lbl_8031A6DC[];
extern const char lbl_8031A6F0[];
extern const char lbl_8031A70C[];
extern const char lbl_8031A728[];
extern const char lbl_8031A740[];
extern const char lbl_8031A754[];
extern const char lbl_8031A764[];
extern const char lbl_8031A774[];
extern const char lbl_8031A78C[];
extern const char lbl_8031A79C[];
extern const char lbl_8031A7B0[];
extern const char lbl_8031A7C4[];
extern const char lbl_8031A7DC[];
extern const char lbl_8031A7F0[];
extern const char lbl_8031A80C[];
extern const char lbl_8031A81C[];
extern const char lbl_8031A834[];
extern const char lbl_8031A848[];
extern const char lbl_8031A860[];
extern const char lbl_8031A878[];
extern const char lbl_8031A888[];
extern const char lbl_8031A8A0[];
extern const char lbl_8031A8B4[];
extern const char lbl_8031A8C8[];
extern const char lbl_8031A8D8[];
extern const char lbl_8031A8E8[];
extern const char lbl_8031A8F8[];
extern const char lbl_8031A910[];
extern const char lbl_8031A928[];
extern const char lbl_8031A93C[];
extern const char lbl_8031A954[];
extern const char lbl_8031A968[];
extern const char lbl_8031A980[];
extern const char lbl_8031A99C[];
extern const char lbl_8031A9B0[];
extern const char lbl_8031A9CC[];
extern const char lbl_8031A9E8[];
extern const char lbl_8031A9FC[];
extern const char lbl_8031AA18[];
extern const char lbl_8031AA34[];
extern const char lbl_8031AA48[];
extern const char lbl_8031AA5C[];
extern const char lbl_8031AA70[];
extern const char lbl_8031AA88[];
extern const char lbl_8031AA98[];
extern const char lbl_8031AAB0[];
extern const char lbl_8031AACC[];
extern const char lbl_8031AAE4[];
extern const char lbl_8031AB00[];
extern const char lbl_8031AB14[];
extern const char lbl_8031AB2C[];
extern const char lbl_8031AB40[];
extern const char lbl_8031AB5C[];
extern const char lbl_8031AB6C[];
extern const char lbl_8031AB84[];
extern const char lbl_8031AB98[];
extern const char lbl_8031ABAC[];
extern const char lbl_8031ABBC[];
extern const char lbl_8031ABCC[];
extern const char lbl_8031ABE0[];
extern const char lbl_8031ABF8[];
extern const char lbl_8031AC0C[];
extern const char lbl_8031AC28[];
extern const char lbl_8031AC40[];
extern const char lbl_8031AC5C[];
extern const char lbl_8031AC78[];
extern const char lbl_8031AC8C[];
extern const char lbl_8031ACA8[];
extern const char lbl_8031ACC8[];
extern const char lbl_8031ACDC[];
extern const char lbl_8031ACF8[];
extern const char lbl_8031AD18[];
extern const char lbl_8031AD2C[];
extern const char lbl_8031AD40[];
extern const char lbl_8031AD54[];
extern const char lbl_8031AD70[];
extern const char lbl_8031AD84[];
extern const char lbl_8031AD9C[];
extern const char lbl_8031ADB8[];
extern const char lbl_8031ADD0[];
extern const char lbl_8031ADEC[];
extern const char lbl_8031AE00[];
extern const char lbl_8031AE18[];
extern const char lbl_8031AE30[];
extern const char lbl_8031AE4C[];
extern const char lbl_8031AE60[];
extern const char lbl_8031AE78[];
extern const char lbl_8031AE90[];
extern const char lbl_8031AEA4[];
extern const char lbl_8031AEB8[];
extern const char lbl_8031AECC[];
extern const char lbl_8031AEE0[];
extern const char lbl_8031AEFC[];
extern const char lbl_8031AF10[];
extern const char lbl_8031AF28[];
extern const char lbl_8031AF40[];
extern const char lbl_8031AF5C[];
extern const char lbl_8031AF78[];
extern const char lbl_8031AF8C[];
extern const char lbl_8031AFA8[];
extern const char lbl_8031AFC4[];
extern const char lbl_8031AFD8[];
extern const char lbl_8031AFF4[];
extern const char lbl_8031B010[];
extern const char lbl_8031B024[];
extern const char lbl_8031B038[];
extern const char lbl_8031B04C[];
extern const char lbl_8031B064[];
extern const char lbl_8031B078[];
extern const char lbl_8031B090[];
extern const char lbl_8031B0AC[];
extern const char lbl_8031B0C4[];
extern const char lbl_8031B0E0[];
extern const char lbl_8031B0F4[];
extern const char lbl_8031B10C[];
extern const char lbl_8031B124[];
extern const char lbl_8031B140[];
extern const char lbl_8031B150[];
extern const char lbl_8031B168[];
extern const char lbl_8031B17C[];
extern const char lbl_8031B190[];
extern const char lbl_8031B1A4[];
extern const char lbl_8031B1B4[];
extern const char lbl_8031B1C8[];
extern const char lbl_8031B1E0[];
extern const char lbl_8031B1F8[];
extern const char lbl_8031B20C[];
extern const char lbl_8031B224[];
extern const char lbl_8031B23C[];
extern const char lbl_8031B258[];
extern const char lbl_8031B274[];
extern const char lbl_8031B288[];
extern const char lbl_8031B2A4[];
extern const char lbl_8031B2C0[];
extern const char lbl_8031B2D4[];
extern const char lbl_8031B2F0[];
extern const char lbl_8031B30C[];
extern const char lbl_8031B320[];
extern const char lbl_8031B334[];
extern const char lbl_8031B348[];
extern const char lbl_8031B360[];
extern const char lbl_8031B374[];
extern const char lbl_8031B38C[];
extern const char lbl_8031B3A8[];
extern const char lbl_8031B3C0[];
extern const char lbl_8031B3DC[];
extern const char lbl_8031B3F0[];
extern const char lbl_8031B408[];
extern const char lbl_8031B420[];
extern const char lbl_8031B43C[];
extern const char lbl_8031B44C[];
extern const char lbl_8031B464[];
extern const char lbl_8031B478[];
extern const char lbl_8031B48C[];
extern const char lbl_8031B4A0[];
extern const char lbl_8031B4B0[];
extern const char lbl_8031B4C4[];
extern const char lbl_8031B4DC[];
extern const char lbl_8031B4F0[];
extern const char lbl_8031B508[];
extern const char lbl_8031B520[];
extern const char lbl_8031B53C[];
extern const char lbl_8031B558[];
extern const char lbl_8031B56C[];
extern const char lbl_8031B588[];
extern const char lbl_8031B5A4[];
extern const char lbl_8031B5B8[];
extern const char lbl_8031B5D4[];
extern const char lbl_8031B5F0[];
extern const char lbl_8031B604[];
extern const char lbl_8031B618[];
extern const char lbl_8031B62C[];
extern const char lbl_8031B644[];
extern const char lbl_8031B658[];
extern const char lbl_8031B670[];
extern const char lbl_8031B68C[];
extern const char lbl_8031B6A4[];
extern const char lbl_8031B6C0[];
extern const char lbl_8031B6D4[];
extern const char lbl_8031B6EC[];
extern const char lbl_8031B704[];
extern const char lbl_8031B720[];
extern const char lbl_8031B730[];
extern const char lbl_8031B748[];
extern const char lbl_8031B75C[];
extern const char lbl_8031B770[];
extern const char lbl_8031B784[];
extern const char lbl_8031B794[];
extern const char lbl_8031B7A8[];
extern const char lbl_8031B7C0[];
extern const char lbl_8031B7CC[];
extern const char lbl_8031B7E0[];
extern const char lbl_8031B7F4[];
extern const char lbl_8031B808[];
extern const char lbl_8031B818[];
extern const char lbl_8031B82C[];
extern const char lbl_8031B838[];
extern const char lbl_8031B84C[];
extern const char lbl_8031B860[];
extern const char lbl_8031B874[];
extern const char lbl_8031B884[];
extern const char lbl_8031B898[];
extern const char lbl_8031B8A4[];
extern const char lbl_8031B8B8[];
extern const char lbl_8031B8CC[];
extern const char lbl_8031B8E0[];
extern const char lbl_8031B8F0[];
extern const char lbl_8031B904[];
extern const char lbl_8031B910[];
extern const char lbl_8031B924[];
extern const char lbl_8031B938[];
extern const char lbl_8031B94C[];
extern const char lbl_8031B95C[];
extern const char lbl_8031B970[];
extern const char lbl_8031B97C[];
extern const char lbl_8031B990[];
extern const char lbl_8031B9A4[];
extern const char lbl_8031B9B8[];
extern const char lbl_8031B9C8[];
extern const char lbl_8031B9DC[];
extern const char lbl_8031B9E8[];
extern const char lbl_8031B9FC[];
extern const char lbl_8031BA10[];
extern const char lbl_8031BA24[];
extern const char lbl_8031BA34[];
extern const char lbl_8031BA48[];
extern const char lbl_8031BA54[];
extern const char lbl_8031BA68[];
extern const char lbl_8031BA7C[];
extern const char lbl_8031BA90[];
extern const char lbl_8031BAA0[];
extern const char lbl_8031BAB4[];
extern const char lbl_8031BAC0[];
extern const char lbl_8031BAD4[];
extern const char lbl_8031BAE8[];
extern const char lbl_8031BAFC[];
extern const char lbl_8031BB0C[];
extern const char lbl_8031BB20[];
extern const char lbl_8031BB2C[];
extern const char lbl_8031BB40[];
extern const char lbl_8031BB54[];
extern const char lbl_8031BB68[];
extern const char lbl_8031BB78[];
extern const char lbl_8031BB8C[];
extern const char lbl_8031BB98[];
extern const char lbl_8031BBAC[];
extern const char lbl_8031BBC0[];
extern const char lbl_8031BBD4[];
extern const char lbl_8031BBE8[];
extern const char lbl_8031BBFC[];
extern const char lbl_8031BC08[];
extern const char lbl_8031BC1C[];
extern const char lbl_8031BC30[];
extern const char lbl_8031BC44[];
extern const char lbl_8031BC54[];
extern const char lbl_8031BC68[];
extern const char lbl_8031BC74[];
extern const char lbl_8031BC88[];
extern const char lbl_8031BC9C[];
extern const char lbl_8031BCB0[];
extern const char lbl_8031BCC0[];
extern const char lbl_8031BCD4[];
extern const char lbl_8031BCE0[];
extern const char lbl_8031BCF4[];
extern const char lbl_8031BD08[];
extern const char lbl_8031BD1C[];
extern const char lbl_8031BD2C[];
extern const char lbl_8031BD40[];
extern const char lbl_8031BD4C[];
extern const char lbl_8031BD60[];
extern const char lbl_8031BD7C[];
extern const char lbl_8031BD90[];
extern const char lbl_8031BDAC[];
extern const char lbl_8031BDC4[];
extern const char lbl_8031BDD4[];
extern const char lbl_8031BDE4[];
extern const char lbl_8031BDF8[];
extern const char lbl_8031BE0C[];
extern const char lbl_8031BE1C[];
extern const char lbl_8031BE30[];
extern const char lbl_8031BE3C[];
extern const char lbl_8031BE48[];
extern const char lbl_8031BE54[];
extern const char lbl_8031BE60[];
extern const char lbl_8031BE6C[];
extern const char lbl_8031BE84[];
extern const char lbl_8031BE98[];
extern const char lbl_8031BEAC[];
extern const char lbl_8031BEC0[];
extern const char lbl_8031BED4[];
extern const char lbl_8031BEE8[];
extern const char lbl_8031BEFC[];
extern const char lbl_8031BF14[];
extern const char lbl_8031BF30[];
extern const char lbl_8031BF4C[];
extern const char lbl_8031BF68[];
extern const char lbl_8031BF88[];
extern const char lbl_8031BFA8[];
extern const char lbl_8031BFCC[];
extern const char lbl_8031BFEC[];
extern const char lbl_8031C004[];
extern const char lbl_8031C01C[];
extern const char lbl_8031C03C[];
extern const char lbl_8031C058[];
extern const char lbl_8031C078[];
extern const char lbl_8031C098[];
extern const char lbl_8031C0B8[];
extern const char lbl_8031C0D8[];
extern const char lbl_8031C0F4[];
extern const char lbl_8031C110[];
extern const char lbl_8031C12C[];
extern const char lbl_8031C14C[];
extern const char lbl_8031C168[];
extern const char lbl_8031C188[];
extern const char lbl_8031C1A8[];
extern const char lbl_8031C1C0[];
extern const char lbl_8031C1D8[];
extern const char lbl_8031C1F4[];
extern const char lbl_8031C210[];
extern const char lbl_8031C230[];
extern const char lbl_8031C24C[];
extern const char lbl_8031C26C[];
extern const char lbl_8031C28C[];
extern const char lbl_8031C2A8[];
extern const char lbl_8031C2C4[];
extern const char lbl_8031C2E0[];
extern const char lbl_8031C2FC[];
extern const char lbl_8031C318[];
extern const char lbl_8031C338[];
extern const char lbl_8031C358[];
extern const char lbl_8031C36C[];
extern const char lbl_8031C384[];
extern const char lbl_8031C3A0[];
extern const char lbl_8031C3BC[];
extern const char lbl_8031C3D8[];
extern const char lbl_8031C3F4[];
extern const char lbl_8031C414[];
extern const char lbl_8031C430[];
extern const char lbl_8031C44C[];
extern const char lbl_8031C468[];
extern const char lbl_8031C480[];
extern const char lbl_8031C49C[];
extern const char lbl_8031C4B8[];
extern const char lbl_8031C4D8[];
extern const char lbl_8031C4F8[];
extern const char lbl_8031C50C[];
extern const char lbl_8031C520[];
extern const char lbl_8031C53C[];
extern const char lbl_8031C558[];
extern const char lbl_8031C574[];
extern const char lbl_8031C590[];
extern const char lbl_8031C5AC[];
extern const char lbl_8031C5C8[];
extern const char lbl_8031C5E4[];
extern const char lbl_8031C600[];
extern const char lbl_8031C61C[];
extern const char lbl_8031C63C[];
extern const char lbl_8031C658[];
extern const char lbl_8031C678[];
extern const char lbl_8031C698[];
extern const char lbl_8031C6B0[];
extern const char lbl_8031C6C8[];
extern const char lbl_8031C6E4[];
extern const char lbl_8031C700[];
extern const char lbl_8031C718[];
extern const char lbl_8031C738[];
extern const char lbl_8031C754[];
extern const char lbl_8031C774[];
extern const char lbl_8031C794[];
extern const char lbl_8031C7B0[];
extern const char lbl_8031C7CC[];
extern const char lbl_8031C7E4[];
extern const char lbl_8031C800[];
extern const char lbl_8031C81C[];
extern const char lbl_8031C83C[];
extern const char lbl_8031C85C[];
extern const char lbl_8031C870[];
extern const char lbl_8031C884[];
extern const char lbl_8031C8A0[];
extern const char lbl_8031C8BC[];
extern const char lbl_8031C8D8[];
extern const char lbl_8031C8F4[];
extern const char lbl_8031C910[];
extern const char lbl_8031C92C[];
extern const char lbl_8031C948[];
extern const char lbl_8031C964[];
extern const char lbl_8031C97C[];
extern const char lbl_8031C998[];
extern const char lbl_8031C9B4[];
extern const char lbl_8031C9D4[];
extern const char lbl_8031C9F4[];
extern const char lbl_8031CA08[];
extern const char lbl_8031CA1C[];
extern const char lbl_8031CA38[];
extern const char lbl_8031CA54[];
extern const char lbl_8031CA70[];
extern const char lbl_8031CA8C[];
extern const char lbl_8031CAA8[];
extern const char lbl_8031CAC4[];
extern const char lbl_8031CAE0[];
extern const char lbl_8031CAFC[];
extern const char lbl_8031CB18[];
extern const char lbl_8031CB38[];
extern const char lbl_8031CB58[];
extern const char lbl_8031CB7C[];
extern const char lbl_8031CB9C[];
extern const char lbl_8031CBB4[];
extern const char lbl_8031CBCC[];
extern const char lbl_8031CBEC[];
extern const char lbl_8031CC08[];
extern const char lbl_8031CC28[];
extern const char lbl_8031CC48[];
extern const char lbl_8031CC68[];
extern const char lbl_8031CC88[];
extern const char lbl_8031CC98[];
extern const char lbl_8031CCB4[];
extern const char lbl_8031CCC4[];
extern const char lbl_8031CCE0[];
extern const char lbl_8031CCF0[];
extern const char lbl_8031CD0C[];
extern const char lbl_8031CD20[];
extern const char lbl_8031CD44[];
extern const char lbl_8031CD64[];
extern const char lbl_8031CD74[];
extern const char lbl_8031CD94[];
extern const char lbl_8031CDAC[];
extern const char lbl_8031CDC8[];
extern const char lbl_8031CDE4[];
extern const char lbl_8031CE04[];
extern const char lbl_8031CE1C[];
extern const char lbl_8031CE38[];
extern const char lbl_8031CE48[];
extern const char lbl_8031CE60[];
extern const char lbl_8031CE70[];
extern const char lbl_8031CE8C[];
extern const char lbl_8031CEA8[];
extern const char lbl_8031CEBC[];
extern const char lbl_8031CECC[];
extern const char lbl_8031CEDC[];
extern const char lbl_8031CEEC[];
extern const char lbl_8031CF08[];
extern const char lbl_8031CF20[];
extern const char lbl_8031CF38[];
extern const char lbl_8031CF50[];
extern const char lbl_8031CF68[];
extern const char lbl_8031CF84[];
extern const char lbl_8031CF9C[];
extern const char lbl_8031CFB4[];
extern const char lbl_8031CFCC[];
extern const char lbl_8031CFE0[];
extern const char lbl_8031CFF0[];
extern const char lbl_8031D000[];
extern const char lbl_8031D010[];
extern const char lbl_8031D028[];
extern const char lbl_8031D040[];
extern const char lbl_8031D058[];
extern const char lbl_8031D070[];
extern const char lbl_8031D084[];
extern const char lbl_8031D09C[];
extern const char lbl_8031D0B4[];
extern const char lbl_8031D0CC[];
extern const char lbl_8031D0E0[];
extern const char lbl_8031D0F0[];
extern const char lbl_8031D100[];
extern const char lbl_8031D110[];
extern const char lbl_8031D128[];
extern const char lbl_8031D144[];
extern const char lbl_8031D15C[];
extern const char lbl_8031D174[];
extern const char lbl_8031D188[];
extern const char lbl_8031D1A4[];
extern const char lbl_8031D1B8[];
extern const char lbl_8031D1C8[];
extern const char lbl_8031D1D8[];
extern const char lbl_8031D1E8[];
extern const char lbl_8031D200[];
extern const char lbl_8031D218[];
extern const char lbl_8031D230[];
extern const char lbl_8031D248[];
extern const char lbl_8031D25C[];
extern const char lbl_8031D278[];
extern const char lbl_8031D28C[];
extern const char lbl_8031D298[];
extern const char lbl_8031D2A4[];
extern const char lbl_8031D2B0[];
extern const char lbl_8031D2C8[];
extern const char lbl_8031D2E0[];
extern const char lbl_8031D2F8[];
extern const char lbl_8031D310[];
extern const char lbl_8031D324[];
extern const char lbl_8031D340[];
extern const char lbl_8031D358[];
extern const char lbl_8031D36C[];
extern const char lbl_8031D384[];
extern const char lbl_8031D398[];
extern const char lbl_8031D3AC[];
extern const char lbl_8031D3C0[];
extern const char lbl_8031D3D4[];
extern const char lbl_8031D3F0[];
extern const char lbl_8031D408[];
extern const char lbl_8031D418[];
extern const char lbl_8031D428[];
extern const char lbl_8031D440[];
extern const char lbl_8031D454[];
extern const char lbl_8031D468[];
extern const char lbl_8031D47C[];
extern const char lbl_8031D490[];
extern const char lbl_8031D4A4[];
extern const char lbl_8031D4C0[];
extern const char lbl_8031D4D0[];
extern const char lbl_8031D4E0[];
extern const char lbl_8031D4F8[];
extern const char lbl_8031D50C[];
extern const char lbl_8031D520[];
extern const char lbl_8031D534[];
extern const char lbl_8031D548[];
extern const char lbl_8031D55C[];
extern const char lbl_8031D574[];
extern const char lbl_8031D588[];
extern const char lbl_8031D598[];
extern const char lbl_8031D5B0[];
extern const char lbl_8031D5CC[];
extern const char lbl_8031D5E0[];
extern const char lbl_8031D5FC[];
extern const char lbl_8031D610[];
extern const char lbl_8031D620[];
extern const char lbl_8031D638[];
extern const char lbl_8031D650[];
extern const char lbl_8031D664[];
extern const char lbl_8031D680[];
extern const char lbl_8031D690[];
extern const char lbl_8031D6A0[];
extern const char lbl_8031D6B0[];
extern const char lbl_8031D6C0[];
extern const char lbl_8031D6D0[];
extern const char lbl_8031D6E8[];
extern const char lbl_8031D6FC[];
extern const char lbl_8031D710[];
extern const char lbl_8031D724[];
extern const char lbl_8031D738[];
extern const char lbl_8031D74C[];
extern const char lbl_8031D768[];
extern const char lbl_8031D778[];
extern const char lbl_8031D790[];
extern const char lbl_8031D7A4[];
extern const char lbl_8031D7B8[];
extern const char lbl_8031D7CC[];
extern const char lbl_8031D7E0[];
extern const char lbl_8031D7F4[];
extern const char lbl_8031D80C[];
extern const char lbl_8031D824[];
extern const char lbl_8031D83C[];
extern const char lbl_8031D854[];
extern const char lbl_8031D86C[];
extern const char lbl_8031D880[];
extern const char lbl_8031D890[];
extern const char lbl_8031D8A4[];
extern const char lbl_8031D8BC[];
extern const char lbl_8031D8D0[];
extern const char lbl_8031D8EC[];
extern const char lbl_8031D8FC[];
extern const char lbl_8031D910[];
extern const char lbl_8031D928[];
extern const char lbl_8031D93C[];
extern const char lbl_8031D954[];
extern const char lbl_8031D968[];
extern const char lbl_8031D980[];
extern const char lbl_8031D99C[];
extern const char lbl_8031D9B4[];
extern const char lbl_8031D9D0[];
extern const char lbl_8031D9E8[];
extern const char lbl_8031D9FC[];
extern const char lbl_8031DA14[];
extern const char lbl_8031DA30[];
extern const char lbl_8031DA44[];
extern const char lbl_8031DA5C[];
extern const char lbl_8031DA78[];
extern const char lbl_8031DA90[];
extern const char lbl_8031DAA8[];
extern const char lbl_8031DAC4[];
extern const char lbl_8031DAE0[];
extern const char lbl_8031DAF4[];
extern const char lbl_8031DB0C[];
extern const char lbl_8031DB20[];
extern const char lbl_8031DB38[];
extern const char lbl_8031DB50[];
extern const char lbl_8031DB64[];
extern const char lbl_8031DB7C[];
extern const char lbl_8031DB94[];
extern const char lbl_8031DBA8[];
extern const char lbl_8031DBC0[];
extern const char lbl_8031DBD8[];
extern const char lbl_8031DBEC[];
extern const char lbl_8031DC04[];
extern const char lbl_8031DC18[];
extern const char lbl_8031DC30[];
extern const char lbl_8031DC4C[];
/* RaceScene_GetPerspFovyForCup (0x8009B9D0): per-cup perspective fovy table
 * lookup. The original TU owned the race/course data .data block
 * (0x80401118..0x8040DE94); the function touches five of its per-cup tables,
 * so the compiler addresses them off the pooled section base. The data below
 * is emitted from the target in order (pointers kept as relocations). */

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern const float lbl_806D4790;
extern const float lbl_806D4794;

extern char lbl_806D3600[];
extern char lbl_806D3608[];
extern char lbl_806D3610[];
extern char lbl_806D3618[];
extern char lbl_806D3620[];
extern void *Block2[];
extern void *RaceScene_GetPerspFovyForCup_data_804012EC[];
extern void *RaceScene_GetPerspFovyForCup_data_804013B0[];
extern void *RaceScene_GetPerspFovyForCup_data_80401474[];
extern void *RaceScene_GetPerspFovyForCup_data_80401538[];
extern void *RaceScene_GetPerspFovyForCup_data_804015FC[];
extern void *RaceScene_GetPerspFovyForCup_data_804016C0[];
extern void *RaceScene_GetPerspFovyForCup_data_80401784[];
extern void *RaceScene_GetPerspFovyForCup_data_80401848[];
extern void *RaceScene_GetPerspFovyForCup_data_8040190C[];
extern void *RaceScene_GetPerspFovyForCup_data_804019D0[];
extern void *RaceScene_GetPerspFovyForCup_data_80401A94[];
extern void *RaceScene_GetPerspFovyForCup_data_80401B58[];
extern void *RaceScene_GetPerspFovyForCup_data_80401C1C[];
extern void *RaceScene_GetPerspFovyForCup_data_80401F74[];
extern void *RaceScene_GetPerspFovyForCup_data_804020B4[];
extern void *RaceScene_GetPerspFovyForCup_data_804021F4[];
extern void *RaceScene_GetPerspFovyForCup_data_80402334[];
extern void *RaceScene_GetPerspFovyForCup_data_80402434[];
extern void *RaceScene_GetPerspFovyForCup_data_804025A4[];
extern void *RaceScene_GetPerspFovyForCup_data_80402724[];
extern void *RaceScene_GetPerspFovyForCup_data_80402A44[];
extern void *RaceScene_GetPerspFovyForCup_data_80402D64[];
extern void *RaceScene_GetPerspFovyForCup_data_80402E64[];
extern void *RaceScene_GetPerspFovyForCup_data_80402FD4[];
extern void *RaceScene_GetPerspFovyForCup_data_80403154[];
extern void *RaceScene_GetPerspFovyForCup_data_80403324[];
extern void *RaceScene_GetPerspFovyForCup_data_80403654[];
extern void *RaceScene_GetPerspFovyForCup_data_804039B4[];
extern void *RaceScene_GetPerspFovyForCup_data_80403BA4[];
extern void *RaceScene_GetPerspFovyForCup_data_80403D94[];
extern void *RaceScene_GetPerspFovyForCup_data_80403ED4[];
extern void *RaceScene_GetPerspFovyForCup_data_804040A4[];
extern void *RaceScene_GetPerspFovyForCup_data_804041E4[];
extern void *RaceScene_GetPerspFovyForCup_data_80404394[];
extern void *RaceScene_GetPerspFovyForCup_data_804044F4[];
extern void *RaceScene_GetPerspFovyForCup_data_80404654[];
extern void *RaceScene_GetPerspFovyForCup_data_80404994[];
extern void *RaceScene_GetPerspFovyForCup_data_80404CB4[];
extern void *RaceScene_GetPerspFovyForCup_data_80404DB4[];
extern void *RaceScene_GetPerspFovyForCup_data_80404F34[];
extern void *RaceScene_GetPerspFovyForCup_data_804050B4[];
extern void *RaceScene_GetPerspFovyForCup_data_80405284[];
extern void *RaceScene_GetPerspFovyForCup_data_804055B4[];
extern void *RaceScene_GetPerspFovyForCup_data_80405914[];
extern void *RaceScene_GetPerspFovyForCup_data_80405B04[];
extern void *RaceScene_GetPerspFovyForCup_data_80405CF4[];
extern void *RaceScene_GetPerspFovyForCup_data_80405E94[];
extern void *RaceScene_GetPerspFovyForCup_data_80406034[];
extern void *RaceScene_GetPerspFovyForCup_data_804061D4[];
extern void *RaceScene_GetPerspFovyForCup_data_80406374[];
extern void *RaceScene_GetPerspFovyForCup_data_80406514[];
extern void *RaceScene_GetPerspFovyForCup_data_804066B4[];
extern void *RaceScene_GetPerspFovyForCup_data_80406854[];
extern void *RaceScene_GetPerspFovyForCup_data_804069F4[];
extern void *RaceScene_GetPerspFovyForCup_data_80406B94[];
extern void *RaceScene_GetPerspFovyForCup_data_80406D34[];
extern void *RaceScene_GetPerspFovyForCup_data_80406ED4[];
extern void *RaceScene_GetPerspFovyForCup_data_80407074[];
extern void *RaceScene_GetPerspFovyForCup_data_80407214[];
extern void *RaceScene_GetPerspFovyForCup_data_804073B4[];
extern void *RaceScene_GetPerspFovyForCup_data_80407554[];
extern void *RaceScene_GetPerspFovyForCup_data_804076F4[];
extern void *RaceScene_GetPerspFovyForCup_data_80407894[];
extern void *RaceScene_GetPerspFovyForCup_data_80407A34[];
extern void *RaceScene_GetPerspFovyForCup_data_80407BD4[];
extern void *RaceScene_GetPerspFovyForCup_data_80407D74[];
extern void *RaceScene_GetPerspFovyForCup_data_80407F14[];
extern void *RaceScene_GetPerspFovyForCup_data_804080B4[];
extern void *RaceScene_GetPerspFovyForCup_data_80408254[];
extern void *RaceScene_GetPerspFovyForCup_data_804083F4[];
extern void *RaceScene_GetPerspFovyForCup_data_80408594[];
extern void *RaceScene_GetPerspFovyForCup_data_80408734[];
extern void *RaceScene_GetPerspFovyForCup_data_804088D4[];
extern void *RaceScene_GetPerspFovyForCup_data_80408A74[];
extern void *RaceScene_GetPerspFovyForCup_data_80408C14[];
extern void *RaceScene_GetPerspFovyForCup_data_80408DB4[];
extern void *RaceScene_GetPerspFovyForCup_data_80408F54[];
extern void *RaceScene_GetPerspFovyForCup_data_804090F4[];
extern void *RaceScene_GetPerspFovyForCup_data_804091A4[];
extern void *RaceScene_GetPerspFovyForCup_data_80409254[];
extern void *RaceScene_GetPerspFovyForCup_data_80409304[];
extern void *RaceScene_GetPerspFovyForCup_data_804093B4[];
extern void *RaceScene_GetPerspFovyForCup_data_80409464[];
extern void *RaceScene_GetPerspFovyForCup_data_80409514[];
extern void *RaceScene_GetPerspFovyForCup_data_804095C4[];
extern void *RaceScene_GetPerspFovyForCup_data_80409674[];
extern void *RaceScene_GetPerspFovyForCup_data_80409724[];
extern void *RaceScene_GetPerspFovyForCup_data_804097D4[];
extern void *RaceScene_GetPerspFovyForCup_data_80409884[];
extern void *RaceScene_GetPerspFovyForCup_data_80409934[];
extern void *RaceScene_GetPerspFovyForCup_data_804099E4[];
extern void *RaceScene_GetPerspFovyForCup_data_80409A94[];
extern void *RaceScene_GetPerspFovyForCup_data_80409B44[];
extern void *RaceScene_GetPerspFovyForCup_data_80409BF4[];
extern void *RaceScene_GetPerspFovyForCup_data_80409CA4[];
extern void *RaceScene_GetPerspFovyForCup_data_80409D54[];
extern void *RaceScene_GetPerspFovyForCup_data_80409E04[];
extern void *RaceScene_GetPerspFovyForCup_data_80409EB4[];
extern void *RaceScene_GetPerspFovyForCup_data_80409F64[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A014[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A0C4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A174[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A224[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A2D4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A384[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A434[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A4E4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A594[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A644[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A6F4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A70C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A724[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A784[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A7E4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A7FC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A814[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A874[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A8D4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A8EC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A904[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A964[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A9C4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A9DC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040A9F4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AA0C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AA24[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AA84[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AAE4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AB44[];
extern void *RaceScene_GetPerspFovyForCup_data_8040ABA4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040ABBC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040ABD4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AC34[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AC94[];
extern void *RaceScene_GetPerspFovyForCup_data_8040ACAC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040ACC4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AD24[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AD84[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AD9C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040ADB4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AE14[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AE74[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AE90[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AEAC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AEC4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AEDC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AF3C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AF9C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AFB8[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AFD4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040AFF0[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B00C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B024[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B030[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B048[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B054[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B06C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B078[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B0B0[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B0C8[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B0D4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B0EC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B104[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B110[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B11C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B35C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B374[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B3D4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B3EC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B44C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B494[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B4DC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B524[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B56C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B5B4[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B5FC[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B644[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B68C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B71C[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B764[];
extern void *RaceScene_GetPerspFovyForCup_data_8040B7AC[];

void *RaceScene_GetPerspFovyForCup_data_80401118[117] = {
    (void *)lbl_8031866C, (void *)lbl_8031867C, (void *)lbl_80318690, (void *)lbl_803186A4,
    (void *)lbl_803186B4, (void *)lbl_803186C8, (void *)lbl_803186DC, (void *)lbl_803186EC,
    (void *)lbl_80318700, (void *)lbl_80318714, (void *)lbl_80318724, (void *)lbl_80318738,
    (void *)lbl_8031874C, (void *)lbl_8031875C, (void *)lbl_80318770, (void *)lbl_80318784,
    (void *)lbl_80318798, (void *)lbl_803187B0, (void *)lbl_803187C8, (void *)lbl_803187D8,
    (void *)lbl_803187EC, (void *)lbl_80318800, (void *)lbl_80318810, (void *)lbl_80318824,
    (void *)lbl_80318838, (void *)lbl_80318848, (void *)lbl_8031885C, (void *)lbl_80318870,
    (void *)lbl_80318884, (void *)lbl_8031889C, (void *)lbl_803188B4, (void *)lbl_803188C8,
    (void *)lbl_803188E0, (void *)lbl_803188F8, (void *)lbl_8031890C, (void *)lbl_80318924,
    (void *)lbl_8031893C, (void *)lbl_80318950, (void *)lbl_80318968, (void *)lbl_80318980,
    (void *)lbl_80318990, (void *)lbl_803189A4, (void *)lbl_803189B8, (void *)lbl_803189C8,
    (void *)lbl_803189DC, (void *)lbl_803189F0, (void *)lbl_80318A00, (void *)lbl_80318A14,
    (void *)lbl_80318A28, (void *)lbl_80318A38, (void *)lbl_80318A4C, (void *)lbl_80318A60,
    (void *)lbl_80318A70, (void *)lbl_80318A84, (void *)lbl_80318A98, (void *)lbl_80318AAC,
    (void *)lbl_80318AC4, (void *)lbl_80318ADC, (void *)lbl_80318AEC, (void *)lbl_80318B00,
    (void *)lbl_80318B14, (void *)lbl_80318B24, (void *)lbl_80318B38, (void *)lbl_80318B4C,
    (void *)lbl_80318B5C, (void *)lbl_80318B70, (void *)lbl_80318B84, (void *)lbl_80318B98,
    (void *)lbl_80318BB0, (void *)lbl_80318BC8, (void *)lbl_80318BDC, (void *)lbl_80318BF4,
    (void *)lbl_80318C0C, (void *)lbl_80318C20, (void *)lbl_80318C38, (void *)lbl_80318C50,
    (void *)lbl_80318C64, (void *)lbl_80318C7C, (void *)lbl_80318C94, (void *)lbl_80318CA8,
    (void *)lbl_80318CC0, (void *)lbl_80318CD8, (void *)lbl_80318CEC, (void *)lbl_80318D04,
    (void *)lbl_80318D1C, (void *)lbl_80318D30, (void *)lbl_80318D48, (void *)lbl_80318D60,
    (void *)lbl_80318D74, (void *)lbl_80318D8C, (void *)lbl_80318DA4, (void *)lbl_80318DB8,
    (void *)lbl_80318DD0, (void *)lbl_80318DE8, (void *)lbl_80318DFC, (void *)lbl_80318E14,
    (void *)lbl_80318E2C, (void *)lbl_80318E40, (void *)lbl_80318E58, (void *)lbl_80318E70,
    (void *)lbl_80318E84, (void *)lbl_80318E9C, (void *)lbl_80318EB4, (void *)lbl_80318EC8,
    (void *)lbl_80318EE0, (void *)lbl_80318EF8, (void *)lbl_80318F10, (void *)lbl_80318F2C,
    (void *)lbl_80318F48, (void *)lbl_80318F5C, (void *)lbl_80318F74, (void *)lbl_80318F8C,
    (void *)lbl_80318FA0, (void *)lbl_80318FB8, (void *)lbl_80318FD0, (void *)lbl_80318FE4,
    (void *)lbl_80318FFC,
};
void *RaceScene_GetPerspFovyForCup_data_804012EC[49] = {
    (void *)lbl_80319014, (void *)lbl_80319028, (void *)lbl_80319028, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_80319040, (void *)lbl_80319054, (void *)lbl_8031906C,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_80319084, (void *)lbl_80319098,
    (void *)lbl_803190B4, (void *)0x00000000, (void *)0x00000000, (void *)lbl_803190D0,
    (void *)lbl_803190E4, (void *)lbl_80319100, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031911C, (void *)lbl_80319130, (void *)lbl_80319140, (void *)lbl_80319150,
    (void *)lbl_80319168, (void *)lbl_80319178, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031918C, (void *)lbl_803191A4, (void *)lbl_803191B8, (void *)lbl_803191D4,
    (void *)lbl_803191E4, (void *)lbl_803191FC, (void *)lbl_80319210, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_80319228, (void *)lbl_80319238, (void *)lbl_80319250,
    (void *)lbl_80319264, (void *)lbl_80319278, (void *)lbl_80319288, (void *)lbl_80319298,
    (void *)lbl_803192A8, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_804013B0[49] = {
    (void *)lbl_803192C0, (void *)lbl_803192D4, (void *)lbl_803192D4, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_803192EC, (void *)lbl_80319300, (void *)lbl_80319318,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_80319330, (void *)lbl_80319344,
    (void *)lbl_80319360, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031937C,
    (void *)lbl_80319390, (void *)lbl_803193AC, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_803193C8, (void *)lbl_803193DC, (void *)lbl_803193EC, (void *)lbl_803193FC,
    (void *)lbl_80319414, (void *)lbl_80319424, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_80319438, (void *)lbl_80319450, (void *)lbl_80319464, (void *)lbl_80319480,
    (void *)lbl_80319490, (void *)lbl_803194A8, (void *)lbl_803194BC, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_803194D4, (void *)lbl_803194E4, (void *)lbl_803194FC,
    (void *)lbl_80319510, (void *)lbl_80319524, (void *)lbl_80319534, (void *)lbl_80319544,
    (void *)lbl_80319554, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_80401474[49] = {
    (void *)lbl_8031956C, (void *)lbl_80319580, (void *)lbl_80319580, (void *)lbl_80319598,
    (void *)lbl_803195B0, (void *)lbl_803195C8, (void *)lbl_803195DC, (void *)lbl_803195F4,
    (void *)lbl_8031960C, (void *)lbl_80319624, (void *)lbl_8031963C, (void *)lbl_80319650,
    (void *)lbl_8031966C, (void *)lbl_80319688, (void *)lbl_803196A0, (void *)lbl_803196B8,
    (void *)lbl_803196CC, (void *)lbl_803196E8, (void *)lbl_80319704, (void *)lbl_8031971C,
    (void *)lbl_80319734, (void *)lbl_80319748, (void *)lbl_80319758, (void *)lbl_80319768,
    (void *)lbl_80319780, (void *)lbl_80319790, (void *)lbl_803197A4, (void *)lbl_803197B8,
    (void *)lbl_803197CC, (void *)lbl_803197E4, (void *)lbl_803197F8, (void *)lbl_80319814,
    (void *)lbl_80319824, (void *)lbl_8031983C, (void *)lbl_80319850, (void *)lbl_80319868,
    (void *)lbl_80319880, (void *)lbl_80319898, (void *)lbl_803198A8, (void *)lbl_803198C0,
    (void *)lbl_803198D4, (void *)lbl_803198E8, (void *)lbl_803198F8, (void *)lbl_80319908,
    (void *)lbl_80319918, (void *)lbl_80319930, (void *)lbl_80319948, (void *)lbl_8031995C,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_80401538[49] = {
    (void *)lbl_80319974, (void *)lbl_80319988, (void *)lbl_80319988, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_803199A0, (void *)lbl_803199B4, (void *)lbl_803199CC,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_803199E4, (void *)lbl_803199F8,
    (void *)lbl_80319A14, (void *)0x00000000, (void *)0x00000000, (void *)lbl_80319A30,
    (void *)lbl_80319A44, (void *)lbl_80319A60, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_80319A7C, (void *)lbl_80319A90, (void *)lbl_80319AA0, (void *)lbl_80319AB0,
    (void *)lbl_80319AC8, (void *)lbl_80319AD8, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_80319AEC, (void *)lbl_80319B04, (void *)lbl_80319B18, (void *)lbl_80319B34,
    (void *)lbl_80319B44, (void *)lbl_80319B5C, (void *)lbl_80319B70, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_80319B88, (void *)lbl_80319B98, (void *)lbl_80319BB0,
    (void *)lbl_80319BC4, (void *)lbl_80319BD8, (void *)lbl_80319BE8, (void *)lbl_80319BF8,
    (void *)lbl_80319C08, (void *)lbl_80319C20, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_804015FC[49] = {
    (void *)lbl_80319C38, (void *)lbl_80319C4C, (void *)lbl_80319C4C, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_80319C64, (void *)lbl_80319C78, (void *)lbl_80319C90,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_80319CA8, (void *)lbl_80319CBC,
    (void *)lbl_80319CD8, (void *)0x00000000, (void *)0x00000000, (void *)lbl_80319CF4,
    (void *)lbl_80319D08, (void *)lbl_80319D24, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_80319D40, (void *)lbl_80319D54, (void *)lbl_80319D64, (void *)lbl_80319D74,
    (void *)lbl_80319D8C, (void *)lbl_80319D9C, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_80319DB0, (void *)lbl_80319DC8, (void *)lbl_80319DDC, (void *)lbl_80319DF8,
    (void *)lbl_80319E08, (void *)lbl_80319E20, (void *)lbl_80319E34, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_80319E4C, (void *)lbl_80319E5C, (void *)lbl_80319E74,
    (void *)lbl_80319E88, (void *)lbl_80319E9C, (void *)lbl_80319EAC, (void *)lbl_80319EBC,
    (void *)lbl_80319ECC, (void *)lbl_80319EE4, (void *)lbl_80319EF8, (void *)lbl_80319F0C,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_804016C0[49] = {
    (void *)lbl_80319F24, (void *)lbl_80319F38, (void *)lbl_80319F38, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_80319F50, (void *)lbl_80319F68, (void *)lbl_80319F84,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_80319FA0, (void *)lbl_80319FB4,
    (void *)lbl_80319FD0, (void *)0x00000000, (void *)0x00000000, (void *)lbl_80319FEC,
    (void *)lbl_8031A000, (void *)lbl_8031A01C, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031A038, (void *)lbl_8031A04C, (void *)lbl_8031A060, (void *)lbl_8031A074,
    (void *)lbl_8031A08C, (void *)lbl_8031A0A0, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031A0B8, (void *)lbl_8031A0D4, (void *)lbl_8031A0EC, (void *)lbl_8031A108,
    (void *)lbl_8031A11C, (void *)lbl_8031A134, (void *)lbl_8031A14C, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031A168, (void *)lbl_8031A178, (void *)lbl_8031A190,
    (void *)lbl_8031A1A4, (void *)lbl_8031A1B8, (void *)lbl_8031A1CC, (void *)lbl_8031A1DC,
    (void *)lbl_8031A1F0, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_80401784[49] = {
    (void *)lbl_8031A208, (void *)lbl_8031A21C, (void *)lbl_8031A21C, (void *)lbl_8031A234,
    (void *)0x00000000, (void *)lbl_8031A250, (void *)lbl_8031A264, (void *)lbl_8031A27C,
    (void *)lbl_8031A298, (void *)0x00000000, (void *)lbl_8031A2B4, (void *)lbl_8031A2C8,
    (void *)lbl_8031A2E4, (void *)lbl_8031A300, (void *)0x00000000, (void *)lbl_8031A31C,
    (void *)lbl_8031A330, (void *)lbl_8031A34C, (void *)lbl_8031A368, (void *)0x00000000,
    (void *)lbl_8031A384, (void *)lbl_8031A398, (void *)lbl_8031A3AC, (void *)lbl_8031A3C0,
    (void *)lbl_8031A3D8, (void *)lbl_8031A3E8, (void *)lbl_8031A400, (void *)0x00000000,
    (void *)lbl_8031A418, (void *)lbl_8031A434, (void *)lbl_8031A44C, (void *)lbl_8031A468,
    (void *)lbl_8031A47C, (void *)lbl_8031A494, (void *)lbl_8031A4A8, (void *)lbl_8031A4C4,
    (void *)0x00000000, (void *)lbl_8031A4E0, (void *)lbl_8031A4F0, (void *)lbl_8031A508,
    (void *)lbl_8031A51C, (void *)lbl_8031A530, (void *)lbl_8031A540, (void *)lbl_8031A550,
    (void *)lbl_8031A564, (void *)lbl_8031A57C, (void *)lbl_8031A594, (void *)lbl_8031A5B0,
    (void *)lbl_8031A5C4,
};
void *RaceScene_GetPerspFovyForCup_data_80401848[49] = {
    (void *)lbl_8031A5D8, (void *)lbl_8031A5EC, (void *)lbl_8031A5EC, (void *)lbl_8031A604,
    (void *)0x00000000, (void *)lbl_8031A61C, (void *)lbl_8031A630, (void *)lbl_8031A648,
    (void *)lbl_8031A660, (void *)0x00000000, (void *)lbl_8031A678, (void *)lbl_8031A68C,
    (void *)lbl_8031A6A8, (void *)lbl_8031A6C4, (void *)0x00000000, (void *)lbl_8031A6DC,
    (void *)lbl_8031A6F0, (void *)lbl_8031A70C, (void *)lbl_8031A728, (void *)0x00000000,
    (void *)lbl_8031A740, (void *)lbl_8031A754, (void *)lbl_8031A764, (void *)lbl_8031A774,
    (void *)lbl_8031A78C, (void *)lbl_8031A79C, (void *)lbl_8031A7B0, (void *)0x00000000,
    (void *)lbl_8031A7C4, (void *)lbl_8031A7DC, (void *)lbl_8031A7F0, (void *)lbl_8031A80C,
    (void *)lbl_8031A81C, (void *)lbl_8031A834, (void *)lbl_8031A848, (void *)lbl_8031A860,
    (void *)0x00000000, (void *)lbl_8031A878, (void *)lbl_8031A888, (void *)lbl_8031A8A0,
    (void *)lbl_8031A8B4, (void *)lbl_8031A8C8, (void *)lbl_8031A8D8, (void *)lbl_8031A8E8,
    (void *)lbl_8031A8F8, (void *)lbl_8031A910, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040190C[49] = {
    (void *)lbl_8031A928, (void *)lbl_8031A93C, (void *)lbl_8031A93C, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031A954, (void *)lbl_8031A968, (void *)lbl_8031A980,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031A99C, (void *)lbl_8031A9B0,
    (void *)lbl_8031A9CC, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031A9E8,
    (void *)lbl_8031A9FC, (void *)lbl_8031AA18, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031AA34, (void *)lbl_8031AA48, (void *)lbl_8031AA5C, (void *)lbl_8031AA70,
    (void *)lbl_8031AA88, (void *)lbl_8031AA98, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031AAB0, (void *)lbl_8031AACC, (void *)lbl_8031AAE4, (void *)lbl_8031AB00,
    (void *)lbl_8031AB14, (void *)lbl_8031AB2C, (void *)lbl_8031AB40, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031AB5C, (void *)lbl_8031AB6C, (void *)lbl_8031AB84,
    (void *)lbl_8031AB98, (void *)lbl_8031ABAC, (void *)lbl_8031ABBC, (void *)lbl_8031ABCC,
    (void *)lbl_8031ABE0, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_804019D0[49] = {
    (void *)lbl_8031ABF8, (void *)lbl_8031AC0C, (void *)lbl_8031AC0C, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031AC28, (void *)lbl_8031AC40, (void *)lbl_8031AC5C,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031AC78, (void *)lbl_8031AC8C,
    (void *)lbl_8031ACA8, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031ACC8,
    (void *)lbl_8031ACDC, (void *)lbl_8031ACF8, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031AD18, (void *)lbl_8031AD2C, (void *)lbl_8031AD40, (void *)lbl_8031AD54,
    (void *)lbl_8031AD70, (void *)lbl_8031AD84, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031AD9C, (void *)lbl_8031ADB8, (void *)lbl_8031ADD0, (void *)lbl_8031ADEC,
    (void *)lbl_8031AE00, (void *)lbl_8031AE18, (void *)lbl_8031AE30, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031AE4C, (void *)lbl_8031AE60, (void *)lbl_8031AE78,
    (void *)lbl_8031AE90, (void *)lbl_8031AEA4, (void *)lbl_8031AEB8, (void *)lbl_8031AECC,
    (void *)lbl_8031AEE0, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_80401A94[49] = {
    (void *)lbl_8031AEFC, (void *)lbl_8031AF10, (void *)lbl_8031AF10, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031AF28, (void *)lbl_8031AF40, (void *)lbl_8031AF5C,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031AF78, (void *)lbl_8031AF8C,
    (void *)lbl_8031AFA8, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031AFC4,
    (void *)lbl_8031AFD8, (void *)lbl_8031AFF4, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031B010, (void *)lbl_8031B024, (void *)lbl_8031B038, (void *)lbl_8031B04C,
    (void *)lbl_8031B064, (void *)lbl_8031B078, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031B090, (void *)lbl_8031B0AC, (void *)lbl_8031B0C4, (void *)lbl_8031B0E0,
    (void *)lbl_8031B0F4, (void *)lbl_8031B10C, (void *)lbl_8031B124, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031B140, (void *)lbl_8031B150, (void *)lbl_8031B168,
    (void *)lbl_8031B17C, (void *)lbl_8031B190, (void *)lbl_8031B1A4, (void *)lbl_8031B1B4,
    (void *)lbl_8031B1C8, (void *)lbl_8031B1E0, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_80401B58[49] = {
    (void *)lbl_8031B1F8, (void *)lbl_8031B20C, (void *)lbl_8031B20C, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031B224, (void *)lbl_8031B23C, (void *)lbl_8031B258,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031B274, (void *)lbl_8031B288,
    (void *)lbl_8031B2A4, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031B2C0,
    (void *)lbl_8031B2D4, (void *)lbl_8031B2F0, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031B30C, (void *)lbl_8031B320, (void *)lbl_8031B334, (void *)lbl_8031B348,
    (void *)lbl_8031B360, (void *)lbl_8031B374, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031B38C, (void *)lbl_8031B3A8, (void *)lbl_8031B3C0, (void *)lbl_8031B3DC,
    (void *)lbl_8031B3F0, (void *)lbl_8031B408, (void *)lbl_8031B420, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031B43C, (void *)lbl_8031B44C, (void *)lbl_8031B464,
    (void *)lbl_8031B478, (void *)lbl_8031B48C, (void *)lbl_8031B4A0, (void *)lbl_8031B4B0,
    (void *)lbl_8031B4C4, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_80401C1C[49] = {
    (void *)lbl_8031B4DC, (void *)lbl_8031B4F0, (void *)lbl_8031B4F0, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031B508, (void *)lbl_8031B520, (void *)lbl_8031B53C,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031B558, (void *)lbl_8031B56C,
    (void *)lbl_8031B588, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031B5A4,
    (void *)lbl_8031B5B8, (void *)lbl_8031B5D4, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031B5F0, (void *)lbl_8031B604, (void *)lbl_8031B618, (void *)lbl_8031B62C,
    (void *)lbl_8031B644, (void *)lbl_8031B658, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031B670, (void *)lbl_8031B68C, (void *)lbl_8031B6A4, (void *)lbl_8031B6C0,
    (void *)lbl_8031B6D4, (void *)lbl_8031B6EC, (void *)lbl_8031B704, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031B720, (void *)lbl_8031B730, (void *)lbl_8031B748,
    (void *)lbl_8031B75C, (void *)lbl_8031B770, (void *)lbl_8031B784, (void *)lbl_8031B794,
    (void *)lbl_8031B7A8, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000,
};
/* The layout readers know as CharacterData (include/game/types/CharacterData.h). */
typedef struct CharacterDataRow {
    void *name;
    void *driver_model;
    void *kart_model;
    void *p0C[4];
    float anim1C;
    unsigned char flag20;
    unsigned char pad21[3];
    float anim24;
    unsigned int x28;
} CharacterDataRow;
CharacterDataRow g_characterDataTable[15] = {
    { (void *)lbl_8031B7C0, (void *)lbl_8031B7CC, (void *)lbl_8031B7E0, (void *)lbl_8031B7F4, (void *)lbl_8031B808, (void *)lbl_8031B818, RaceScene_GetPerspFovyForCup_data_804012EC, 30.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { (void *)lbl_8031B82C, (void *)lbl_8031B838, (void *)lbl_8031B84C, (void *)lbl_8031B860, (void *)lbl_8031B874, (void *)lbl_8031B884, RaceScene_GetPerspFovyForCup_data_804013B0, 30.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { (void *)lbl_8031B898, (void *)lbl_8031B8A4, (void *)lbl_8031B8B8, (void *)lbl_8031B8CC, (void *)lbl_8031B8E0, (void *)lbl_8031B8F0, RaceScene_GetPerspFovyForCup_data_80401474, 40.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { (void *)lbl_8031B904, (void *)lbl_8031B910, (void *)lbl_8031B924, (void *)lbl_8031B938, (void *)lbl_8031B94C, (void *)lbl_8031B95C, RaceScene_GetPerspFovyForCup_data_80401538, 60.0f, 1, { 0, 0, 0 }, 50.0f, 0 },
    { (void *)lbl_8031B970, (void *)lbl_8031B97C, (void *)lbl_8031B990, (void *)lbl_8031B9A4, (void *)lbl_8031B9B8, (void *)lbl_8031B9C8, RaceScene_GetPerspFovyForCup_data_804015FC, 30.0f, 0, { 0, 0, 0 }, 60.0f, 0 },
    { (void *)lbl_8031B9DC, (void *)lbl_8031B9E8, (void *)lbl_8031B9FC, (void *)lbl_8031BA10, (void *)lbl_8031BA24, (void *)lbl_8031BA34, RaceScene_GetPerspFovyForCup_data_804016C0, 60.0f, 0, { 0, 0, 0 }, 30.0f, 0 },
    { (void *)lbl_8031BA48, (void *)lbl_8031BA54, (void *)lbl_8031BA68, (void *)lbl_8031BA7C, (void *)lbl_8031BA90, (void *)lbl_8031BAA0, RaceScene_GetPerspFovyForCup_data_80401784, 40.0f, 0, { 0, 0, 0 }, 40.0f, 0 },
    { (void *)lbl_8031BAB4, (void *)lbl_8031BAC0, (void *)lbl_8031BAD4, (void *)lbl_8031BAE8, (void *)lbl_8031BAFC, (void *)lbl_8031BB0C, RaceScene_GetPerspFovyForCup_data_80401848, 60.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { (void *)lbl_8031BB20, (void *)lbl_8031BB2C, (void *)lbl_8031BB40, (void *)lbl_8031BB54, (void *)lbl_8031BB68, (void *)lbl_8031BB78, RaceScene_GetPerspFovyForCup_data_8040190C, 60.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { (void *)lbl_8031BB8C, (void *)lbl_8031BB98, (void *)lbl_8031BBAC, (void *)lbl_8031BBC0, (void *)lbl_8031BBD4, (void *)lbl_8031BBE8, RaceScene_GetPerspFovyForCup_data_804019D0, 40.0f, 0, { 0, 0, 0 }, 40.0f, 0 },
    { (void *)lbl_8031BBFC, (void *)lbl_8031BC08, (void *)lbl_8031BC1C, (void *)lbl_8031BC30, (void *)lbl_8031BC44, (void *)lbl_8031BC54, RaceScene_GetPerspFovyForCup_data_80401A94, 60.0f, 0, { 0, 0, 0 }, 40.0f, 0 },
    { (void *)lbl_8031BC68, (void *)lbl_8031BC74, (void *)lbl_8031BC88, (void *)lbl_8031BC9C, (void *)lbl_8031BCB0, (void *)lbl_8031BCC0, RaceScene_GetPerspFovyForCup_data_80401B58, 60.0f, 0, { 0, 0, 0 }, 60.0f, 0 },
    { (void *)lbl_8031BCD4, (void *)lbl_8031BCE0, (void *)lbl_8031BCF4, (void *)lbl_8031BD08, (void *)lbl_8031BD1C, (void *)lbl_8031BD2C, RaceScene_GetPerspFovyForCup_data_80401C1C, 60.0f, 0, { 0, 0, 0 }, 60.0f, 0 },
    { (void *)lbl_8031BD40, 0, 0, 0, 0, 0, 0, 30.0f, 0, { 0, 0, 0 }, 30.0f, 0 },
    { (void *)lbl_8031BD40, 0, 0, 0, 0, 0, 0, 30.0f, 0, { 0, 0, 0 }, 30.0f, 0 }
};
void *RaceScene_GetPerspFovyForCup_data_80401F74[80] = {
    (void *)0xC253982B, (void *)0x00000000, (void *)0xC2E54C64, (void *)0x00000001,
    (void *)0xC1CCAA60, (void *)0x00000000, (void *)0xC2E409E2, (void *)0x00000001,
    (void *)0xBF06C94B, (void *)0x00000000, (void *)0xC2E48B85, (void *)0x00000001,
    (void *)0x41D063B8, (void *)0x00000000, (void *)0xC2E4CBAC, (void *)0x00000001,
    (void *)0x425E6507, (void *)0x00000000, (void *)0xC2E849AD, (void *)0x00000001,
    (void *)0xC2210CEA, (void *)0x00000000, (void *)0xC31EE00D, (void *)0x00000001,
    (void *)0xC14F27A6, (void *)0x00000000, (void *)0xC31E3ECC, (void *)0x00000001,
    (void *)0x4141C083, (void *)0x00000000, (void *)0xC31E7F9E, (void *)0x00000001,
    (void *)0x421ABD1F, (void *)0x00000000, (void *)0xC31E9FB1, (void *)0x00000001,
    (void *)0x42887825, (void *)0x00000000, (void *)0xC3205EB2, (void *)0x00000001,
    (void *)0x44C31D1F, (void *)0x00000000, (void *)0x3EF9EE03, (void *)0x00000001,
    (void *)0x44C6BB33, (void *)0x00000000, (void *)0x4105AC10, (void *)0x00000001,
    (void *)0x44CAA72B, (void *)0x00000000, (void *)0x418308D9, (void *)0x00000001,
    (void *)0x44CE63F0, (void *)0x00000000, (void *)0x41C12DE0, (void *)0x00000001,
    (void *)0x44D1C548, (void *)0x00000000, (void *)0x4200D346, (void *)0x00000001,
    (void *)0x44C35810, (void *)0x00000000, (void *)0x42401793, (void *)0x00000001,
    (void *)0x44C78C9C, (void *)0x00000000, (void *)0x426BBDC5, (void *)0x00000001,
    (void *)0x44CBB493, (void *)0x00000000, (void *)0x428984A1, (void *)0x00000001,
    (void *)0x44CF3CD5, (void *)0x00000000, (void *)0x429FD32B, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804020B4[80] = {
    (void *)0xC253982B, (void *)0x00000000, (void *)0xC2E54C64, (void *)0x00000001,
    (void *)0xC1CCAA60, (void *)0x00000000, (void *)0xC2E409E2, (void *)0x00000001,
    (void *)0xBF06C94B, (void *)0x00000000, (void *)0xC2E48B85, (void *)0x00000001,
    (void *)0x41D063B8, (void *)0x00000000, (void *)0xC2E4CBAC, (void *)0x00000001,
    (void *)0x425E6507, (void *)0x00000000, (void *)0xC2E849AD, (void *)0x00000001,
    (void *)0xC2210CEA, (void *)0x00000000, (void *)0xC31EE00D, (void *)0x00000001,
    (void *)0xC14F27A6, (void *)0x00000000, (void *)0xC31E3ECC, (void *)0x00000001,
    (void *)0x4141C083, (void *)0x00000000, (void *)0xC31E7F9E, (void *)0x00000001,
    (void *)0x421ABD1F, (void *)0x00000000, (void *)0xC31E9FB1, (void *)0x00000001,
    (void *)0x42887825, (void *)0x00000000, (void *)0xC3205EB2, (void *)0x00000001,
    (void *)0x44C3660C, (void *)0x00000000, (void *)0xC40A8E86, (void *)0x00000001,
    (void *)0x44C5D625, (void *)0x00000000, (void *)0xC4050E6F, (void *)0x00000001,
    (void *)0x44C8547B, (void *)0x00000000, (void *)0xC3FDF0EF, (void *)0x00000001,
    (void *)0x44CAF9CB, (void *)0x00000000, (void *)0xC3F15A2D, (void *)0x00000001,
    (void *)0x44C33B4C, (void *)0x00000000, (void *)0xC3F713C7, (void *)0x00000001,
    (void *)0x44C062A0, (void *)0x00000000, (void *)0xC400D246, (void *)0x00000001,
    (void *)0x44C5D7BE, (void *)0x00000000, (void *)0xC3EB8CF4, (void *)0x00000001,
    (void *)0x44CD1F23, (void *)0x00000000, (void *)0xC3E56189, (void *)0x00000001,
    (void *)0x44C8BB44, (void *)0x00000000, (void *)0xC3DF17AE, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804021F4[80] = {
    (void *)0xC2AC4BF5, (void *)0x00000000, (void *)0xC4A3CF2B, (void *)0x00000001,
    (void *)0xC25AB2D7, (void *)0x00000000, (void *)0xC4A3BB02, (void *)0x00000001,
    (void *)0xC1A2185F, (void *)0x00000000, (void *)0xC4A3C31B, (void *)0x00000001,
    (void *)0x4185ABEE, (void *)0x00000000, (void *)0xC4A3A5DB, (void *)0x00000001,
    (void *)0x424582A2, (void *)0x00000000, (void *)0xC4A3BC7B, (void *)0x00000001,
    (void *)0xC2868CC8, (void *)0x00000000, (void *)0xC4AB6AA8, (void *)0x00000001,
    (void *)0xC20B0BFE, (void *)0x00000000, (void *)0xC4AB567F, (void *)0x00000001,
    (void *)0xC01B65DC, (void *)0x00000000, (void *)0xC4AB7FD7, (void *)0x00000001,
    (void *)0x41F3137A, (void *)0x00000000, (void *)0xC4AB83DF, (void *)0x00000001,
    (void *)0x428457F9, (void *)0x00000000, (void *)0xC4AB7937, (void *)0x00000001,
    (void *)0x445F6FA4, (void *)0x00000000, (void *)0x4454FF0E, (void *)0x00000001,
    (void *)0x44562417, (void *)0x00000000, (void *)0x4454E51F, (void *)0x00000001,
    (void *)0x444CFBB1, (void *)0x00000000, (void *)0x44553A6D, (void *)0x00000001,
    (void *)0x44438363, (void *)0x00000000, (void *)0x4454D79E, (void *)0x00000001,
    (void *)0x44643FF5, (void *)0x00000000, (void *)0x44466201, (void *)0x00000001,
    (void *)0x445B2D05, (void *)0x00000000, (void *)0x4446AC80, (void *)0x00000001,
    (void *)0x44521CAF, (void *)0x00000000, (void *)0x4446BB28, (void *)0x00000001,
    (void *)0x4448B064, (void *)0x00000000, (void *)0x44468E89, (void *)0x00000001,
    (void *)0x443F7261, (void *)0x00000000, (void *)0x444651D1, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80402334[64] = {
    (void *)0xC4C8B3C7, (void *)0x00000000, (void *)0xC49CBB4C, (void *)0x00000001,
    (void *)0xC4C5DF12, (void *)0x00000000, (void *)0xC49FFB75, (void *)0x00000001,
    (void *)0xC4C31410, (void *)0x00000000, (void *)0xC4A3E3F8, (void *)0x00000001,
    (void *)0xC4C00A04, (void *)0x00000000, (void *)0xC4A84558, (void *)0x00000001,
    (void *)0xC4C9B148, (void *)0x00000000, (void *)0xC4A77948, (void *)0x00000001,
    (void *)0xC4C6A979, (void *)0x00000000, (void *)0xC4AB0571, (void *)0x00000001,
    (void *)0xC4C39723, (void *)0x00000000, (void *)0xC4AE2F2B, (void *)0x00000001,
    (void *)0xC4C02906, (void *)0x00000000, (void *)0xC4B186D9, (void *)0x00000001,
    (void *)0xC3FD57A8, (void *)0x00000000, (void *)0xC393C687, (void *)0x00000001,
    (void *)0xC3F67017, (void *)0x00000000, (void *)0xC3A4761E, (void *)0x00000001,
    (void *)0xC3EEF53F, (void *)0x00000000, (void *)0xC3B24536, (void *)0x00000001,
    (void *)0xC3E80DAC, (void *)0x00000000, (void *)0xC3C13AE8, (void *)0x00000001,
    (void *)0xC3E5C079, (void *)0x00000000, (void *)0xC3929FF0, (void *)0x00000001,
    (void *)0xC3DED8E9, (void *)0x00000000, (void *)0xC3A228F2, (void *)0x00000001,
    (void *)0xC3D9AB36, (void *)0x00000000, (void *)0xC3B36BD0, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80402434[92] = {
    (void *)0xC495BE1D, (void *)0x00000000, (void *)0xC3D8DB3D, (void *)0x00000001,
    (void *)0xC491092F, (void *)0x00000000, (void *)0xC3D98DBC, (void *)0x00000001,
    (void *)0xC48C279E, (void *)0x00000000, (void *)0xC3D8DB3D, (void *)0x00000001,
    (void *)0xC4879F54, (void *)0x00000000, (void *)0xC3D98DBC, (void *)0x00000001,
    (void *)0xC493A68F, (void *)0x00000000, (void *)0xC3EFDDE7, (void *)0x00000001,
    (void *)0xC48E986A, (void *)0x00000000, (void *)0xC3F09066, (void *)0x00000001,
    (void *)0xC489B6E1, (void *)0x00000000, (void *)0xC3F09066, (void *)0x00000001,
    (void *)0x44FA8FF8, (void *)0x00000000, (void *)0x44888AC1, (void *)0x00000001,
    (void *)0x44F0DA35, (void *)0x00000000, (void *)0x4496B106, (void *)0x00000001,
    (void *)0x44FC09BA, (void *)0x00000000, (void *)0x44969E2D, (void *)0x00000001,
    (void *)0x44F891E3, (void *)0x00000000, (void *)0x44902E56, (void *)0x00000001,
    (void *)0x44F35F7D, (void *)0x00000000, (void *)0x44906C83, (void *)0x00000001,
    (void *)0x44F5F862, (void *)0x00000000, (void *)0x4496CC31, (void *)0x00000001,
    (void *)0x44F5E106, (void *)0x00000000, (void *)0x4488A39E, (void *)0x00000001,
    (void *)0x44F12C19, (void *)0x00000000, (void *)0x4488D042, (void *)0x00000001,
    (void *)0x4434DBC8, (void *)0x00000000, (void *)0xC3ED1B54, (void *)0x00000001,
    (void *)0x44364E0B, (void *)0x00000000, (void *)0xC3AA8439, (void *)0x00000001,
    (void *)0x4435755B, (void *)0x00000000, (void *)0xC3D64E74, (void *)0x00000001,
    (void *)0x4435DEAA, (void *)0x00000000, (void *)0xC3BFDB12, (void *)0x00000001,
    (void *)0x44233F3F, (void *)0x00000000, (void *)0xC3C976E9, (void *)0x00000001,
    (void *)0x44229046, (void *)0x00000000, (void *)0xC3E0C16C, (void *)0x00000001,
    (void *)0x44247034, (void *)0x00000000, (void *)0xC3B31D8E, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804025A4[96] = {
    (void *)0x451828C9, (void *)0x00000000, (void *)0x44B1930A, (void *)0x00000001,
    (void *)0x4519ABB2, (void *)0x00000000, (void *)0x44A7F831, (void *)0x00000001,
    (void *)0x4517ED37, (void *)0x00000000, (void *)0x44D6EA25, (void *)0x00000001,
    (void *)0x4517E396, (void *)0x00000000, (void *)0x44C3D235, (void *)0x00000001,
    (void *)0x45197825, (void *)0x00000000, (void *)0x44DED9FC, (void *)0x00000001,
    (void *)0x451809F4, (void *)0x00000000, (void *)0x44E8239E, (void *)0x00000001,
    (void *)0x451942A4, (void *)0x00000000, (void *)0x44CD44CD, (void *)0x00000001,
    (void *)0x45192E56, (void *)0x00000000, (void *)0x44BA4B5C, (void *)0x00000001,
    (void *)0xC495BE1D, (void *)0x00000000, (void *)0xC3D8DB3D, (void *)0x00000001,
    (void *)0xC491092F, (void *)0x00000000, (void *)0xC3D98DBC, (void *)0x00000001,
    (void *)0xC48C279E, (void *)0x00000000, (void *)0xC3D8DB3D, (void *)0x00000001,
    (void *)0xC4879F54, (void *)0x00000000, (void *)0xC3D98DBC, (void *)0x00000001,
    (void *)0xC493A68F, (void *)0x00000000, (void *)0xC3EFDDE7, (void *)0x00000001,
    (void *)0xC48E986A, (void *)0x00000000, (void *)0xC3F09066, (void *)0x00000001,
    (void *)0xC489B6E1, (void *)0x00000000, (void *)0xC3F09066, (void *)0x00000001,
    (void *)0x45180C46, (void *)0x00000000, (void *)0xC51AC235, (void *)0x00000001,
    (void *)0x451A66BC, (void *)0x00000000, (void *)0xC51AD887, (void *)0x00000001,
    (void *)0x451CD781, (void *)0x00000000, (void *)0xC51AC235, (void *)0x00000001,
    (void *)0x4517A873, (void *)0x00000000, (void *)0xC51481F0, (void *)0x00000001,
    (void *)0x451A95DF, (void *)0x00000000, (void *)0xC51476E9, (void *)0x00000001,
    (void *)0x451D1CEE, (void *)0x00000000, (void *)0xC51470C5, (void *)0x00000001,
    (void *)0x451B8AE9, (void *)0x00000000, (void *)0xC517CD64, (void *)0x00000001,
    (void *)0x45193073, (void *)0x00000000, (void *)0xC517B712, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80402724[200] = {
    (void *)0x45729F0A, (void *)0x00000000, (void *)0xC405DB3A, (void *)0x00000001,
    (void *)0x4576362D, (void *)0x00000000, (void *)0xC40550E0, (void *)0x00000001,
    (void *)0x457A4748, (void *)0x00000000, (void *)0xC4061433, (void *)0x00000001,
    (void *)0x457E2554, (void *)0x00000000, (void *)0xC405C027, (void *)0x00000001,
    (void *)0x4574F87F, (void *)0x00000000, (void *)0xC3E7D47B, (void *)0x00000001,
    (void *)0x45787F4C, (void *)0x00000000, (void *)0xC3E9C5E3, (void *)0x00000001,
    (void *)0xC574E9CF, (void *)0x00000000, (void *)0x458997A2, (void *)0x00000001,
    (void *)0xC5725B06, (void *)0x00000000, (void *)0x45898F39, (void *)0x00000001,
    (void *)0xC56FB6AC, (void *)0x00000000, (void *)0x4589977F, (void *)0x00000001,
    (void *)0xC569AC77, (void *)0x00000000, (void *)0x458AEEC3, (void *)0x00000001,
    (void *)0xC56E449C, (void *)0x00000000, (void *)0x458AF983, (void *)0x00000001,
    (void *)0xC5778CB0, (void *)0x00000000, (void *)0x458999F4, (void *)0x00000001,
    (void *)0xC56BF3AE, (void *)0x00000000, (void *)0x458AF237, (void *)0x00000001,
    (void *)0xC578CA25, (void *)0x00000000, (void *)0x458AE164, (void *)0x00000001,
    (void *)0xC5761A4E, (void *)0x00000000, (void *)0x458AE164, (void *)0x00000001,
    (void *)0xC5738252, (void *)0x00000000, (void *)0x458AE7F4, (void *)0x00000001,
    (void *)0xC570D0C9, (void *)0x00000000, (void *)0x458AF40C, (void *)0x00000001,
    (void *)0x45985314, (void *)0x00000000, (void *)0xC516621D, (void *)0x00000001,
    (void *)0xC5932A00, (void *)0x00000000, (void *)0xC4FA03DF, (void *)0x00000001,
    (void *)0xC5932C60, (void *)0x00000000, (void *)0xC500DC00, (void *)0x00000001,
    (void *)0xC59330D5, (void *)0x00000000, (void *)0xC5045C29, (void *)0x00000001,
    (void *)0x459D0E83, (void *)0x00000000, (void *)0xC5166979, (void *)0x00000001,
    (void *)0x4599E573, (void *)0x00000000, (void *)0xC5167D3B, (void *)0x00000001,
    (void *)0x459B774A, (void *)0x00000000, (void *)0xC5166979, (void *)0x00000001,
    (void *)0x4598CC50, (void *)0x00000000, (void *)0xC511B5D7, (void *)0x00000001,
    (void *)0x459A6677, (void *)0x00000000, (void *)0xC51192FE, (void *)0x00000001,
    (void *)0xC590F93B, (void *)0x00000000, (void *)0xC4EF94FE, (void *)0x00000001,
    (void *)0xC59336E1, (void *)0x00000000, (void *)0xC4F34831, (void *)0x00000001,
    (void *)0xC5933042, (void *)0x00000000, (void *)0xC4ECE33B, (void *)0x00000001,
    (void *)0xC5A23EE1, (void *)0x00000000, (void *)0xC40114CB, (void *)0x00000001,
    (void *)0xC5A249F6, (void *)0x00000000, (void *)0xC3EBC4D0, (void *)0x00000001,
    (void *)0xC5A245DF, (void *)0x00000000, (void *)0xC3D0F14E, (void *)0x00000001,
    (void *)0xC5A24C1F, (void *)0x00000000, (void *)0xC3B82AFB, (void *)0x00000001,
    (void *)0xC5A247E5, (void *)0x00000000, (void *)0xC3A0059F, (void *)0x00000001,
    (void *)0xC5A23D44, (void *)0x00000000, (void *)0xC388E748, (void *)0x00000001,
    (void *)0xC5A45EF2, (void *)0x00000000, (void *)0xC3945FDC, (void *)0x00000001,
    (void *)0x457BF56D, (void *)0x00000000, (void *)0xC3E9C5E3, (void *)0x00000001,
    (void *)0x45800654, (void *)0x00000000, (void *)0xC3E9C5E3, (void *)0x00000001,
    (void *)0x459C1546, (void *)0x00000000, (void *)0xC51192FE, (void *)0x00000001,
    (void *)0x459DA2EC, (void *)0x00000000, (void *)0xC51171DB, (void *)0x00000001,
    (void *)0xC5910AA2, (void *)0x00000000, (void *)0xC4F73179, (void *)0x00000001,
    (void *)0xC5910AA2, (void *)0x00000000, (void *)0xC4FDFD2F, (void *)0x00000001,
    (void *)0xC5910AA2, (void *)0x00000000, (void *)0xC502CCD5, (void *)0x00000001,
    (void *)0xC5A46A29, (void *)0x00000000, (void *)0xC3AE4EBF, (void *)0x00000001,
    (void *)0xC5A4755E, (void *)0x00000000, (void *)0xC3C56FE9, (void *)0x00000001,
    (void *)0xC5A46A29, (void *)0x00000000, (void *)0xC3DF5ECF, (void *)0x00000001,
    (void *)0xC5A46A29, (void *)0x00000000, (void *)0xC3F89A41, (void *)0x00000001,
    (void *)0xC56D30D5, (void *)0x00000000, (void *)0x4589977F, (void *)0x00000001,
    (void *)0xC56AAB02, (void *)0x00000000, (void *)0x45898E44, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80402A44[200] = {
    (void *)0x459E39F0, (void *)0x00000000, (void *)0xC5165D27, (void *)0x00000001,
    (void *)0x4598F7DB, (void *)0x00000000, (void *)0xC512439E, (void *)0x00000001,
    (void *)0x459A9510, (void *)0x00000000, (void *)0xC51223E3, (void *)0x00000001,
    (void *)0xC57A32A4, (void *)0x00000000, (void *)0xC3E14F35, (void *)0x00000001,
    (void *)0xC57A325E, (void *)0x00000000, (void *)0xC3CD2E84, (void *)0x00000001,
    (void *)0xC57A2AC5, (void *)0x00000000, (void *)0xC3B4C44A, (void *)0x00000001,
    (void *)0xC57A36B0, (void *)0x00000000, (void *)0xC39A574C, (void *)0x00000001,
    (void *)0xC57A25CB, (void *)0x00000000, (void *)0xC3837E53, (void *)0x00000001,
    (void *)0xC57E22D5, (void *)0x00000000, (void *)0xC3D963DA, (void *)0x00000001,
    (void *)0xC57E15FC, (void *)0x00000000, (void *)0xC3C0F05C, (void *)0x00000001,
    (void *)0xC5AE7C8B, (void *)0x00000000, (void *)0x452E84A0, (void *)0x00000001,
    (void *)0xC5AA087F, (void *)0x00000000, (void *)0x45258CF2, (void *)0x00000001,
    (void *)0xC5ABA36D, (void *)0x00000000, (void *)0x45268B60, (void *)0x00000001,
    (void *)0xC5AA0625, (void *)0x00000000, (void *)0x4529DA56, (void *)0x00000001,
    (void *)0xC5ACE858, (void *)0x00000000, (void *)0x45277BC7, (void *)0x00000001,
    (void *)0xC5AB784E, (void *)0x00000000, (void *)0x452B2337, (void *)0x00000001,
    (void *)0xC5ACF6D5, (void *)0x00000000, (void *)0x452C95DF, (void *)0x00000001,
    (void *)0xC5A8B0A2, (void *)0x00000000, (void *)0x452866D5, (void *)0x00000001,
    (void *)0xC5AEBD5C, (void *)0x00000000, (void *)0x4528937D, (void *)0x00000001,
    (void *)0xC5B07075, (void *)0x00000000, (void *)0x45298C1D, (void *)0x00000001,
    (void *)0x459C3AF0, (void *)0x00000000, (void *)0xC511F0C1, (void *)0x00000001,
    (void *)0x459DADAA, (void *)0x00000000, (void *)0xC511F0C1, (void *)0x00000001,
    (void *)0xC57DF9CF, (void *)0x00000000, (void *)0xC3A927C2, (void *)0x00000001,
    (void *)0xC57DF9CF, (void *)0x00000000, (void *)0xC38DD924, (void *)0x00000001,
    (void *)0xC57DF9CF, (void *)0x00000000, (void *)0xC36DE412, (void *)0x00000001,
    (void *)0x4572FAB8, (void *)0x00000000, (void *)0xC40F7751, (void *)0x00000001,
    (void *)0x45757FD7, (void *)0x00000000, (void *)0xC40F852A, (void *)0x00000001,
    (void *)0x4578E6E5, (void *)0x00000000, (void *)0xC40FFC66, (void *)0x00000001,
    (void *)0x457F50E5, (void *)0x00000000, (void *)0xC40F6932, (void *)0x00000001,
    (void *)0x457C1CA4, (void *)0x00000000, (void *)0xC40F327D, (void *)0x00000001,
    (void *)0x4574611B, (void *)0x00000000, (void *)0xC3F7DCA5, (void *)0x00000001,
    (void *)0x4577981D, (void *)0x00000000, (void *)0xC3F7BC92, (void *)0x00000001,
    (void *)0x457A97D7, (void *)0x00000000, (void *)0xC3F517EC, (void *)0x00000001,
    (void *)0xC583DD9A, (void *)0x00000000, (void *)0x44A3D000, (void *)0x00000001,
    (void *)0xC5840BFC, (void *)0x00000000, (void *)0x44A9B408, (void *)0x00000001,
    (void *)0xC58467CD, (void *)0x00000000, (void *)0x44AF60D5, (void *)0x00000001,
    (void *)0xC584B9E9, (void *)0x00000000, (void *)0x44B59927, (void *)0x00000001,
    (void *)0xC585319C, (void *)0x00000000, (void *)0x44BBE52F, (void *)0x00000001,
    (void *)0xC5858B81, (void *)0x00000000, (void *)0x44C0BC08, (void *)0x00000001,
    (void *)0xC585C1BC, (void *)0x00000000, (void *)0x44A4A66F, (void *)0x00000001,
    (void *)0x457DB7BE, (void *)0x00000000, (void *)0xC3F70429, (void *)0x00000001,
    (void *)0xC5862802, (void *)0x00000000, (void *)0x44AB3DDB, (void *)0x00000001,
    (void *)0xC58674B6, (void *)0x00000000, (void *)0x44B0D5A2, (void *)0x00000001,
    (void *)0xC586CE35, (void *)0x00000000, (void *)0x44B6D3A6, (void *)0x00000001,
    (void *)0xC58727B4, (void *)0x00000000, (void *)0x44BD37F8, (void *)0x00000001,
    (void *)0x45985314, (void *)0x00000000, (void *)0xC516621D, (void *)0x00000001,
    (void *)0x459CEF3D, (void *)0x00000000, (void *)0xC51654A0, (void *)0x00000001,
    (void *)0x4599B9E1, (void *)0x00000000, (void *)0xC51660D1, (void *)0x00000001,
    (void *)0x459B6F3B, (void *)0x00000000, (void *)0xC51654A0, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80402D64[64] = {
    (void *)0xC27F1B23, (void *)0x00000000, (void *)0xC5360D12, (void *)0x00000001,
    (void *)0xC1D0FAE7, (void *)0x00000000, (void *)0xC5362360, (void *)0x00000001,
    (void *)0x414ED29E, (void *)0x00000000, (void *)0xC5360D12, (void *)0x00000001,
    (void *)0x4244BDEE, (void *)0x00000000, (void *)0xC5362360, (void *)0x00000001,
    (void *)0xC23C2969, (void *)0x00000000, (void *)0xC538ED64, (void *)0x00000001,
    (void *)0xC0D326C0, (void *)0x00000000, (void *)0xC53903B6, (void *)0x00000001,
    (void *)0x4201CC42, (void *)0x00000000, (void *)0xC53903B6, (void *)0x00000001,
    (void *)0x4498BC5A, (void *)0x00000000, (void *)0xC4444F64, (void *)0x00000001,
    (void *)0x449E5439, (void *)0x00000000, (void *)0xC4405A51, (void *)0x00000001,
    (void *)0x44A3B775, (void *)0x00000000, (void *)0xC43BF387, (void *)0x00000001,
    (void *)0x449D4677, (void *)0x00000000, (void *)0xC42E995A, (void *)0x00000001,
    (void *)0x44A2C000, (void *)0x00000000, (void *)0xC42858E7, (void *)0x00000001,
    (void *)0x44A78D48, (void *)0x00000000, (void *)0xC421EB38, (void *)0x00000001,
    (void *)0x44A918E5, (void *)0x00000000, (void *)0xC43778C5, (void *)0x00000001,
    (void *)0x44981AFA, (void *)0x00000000, (void *)0xC434D7E4, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80402E64[92] = {
    (void *)0x44D705B2, (void *)0x00000000, (void *)0xC40D050B, (void *)0x00000001,
    (void *)0x44DD9354, (void *)0x00000000, (void *)0xC40538CA, (void *)0x00000001,
    (void *)0x44E34883, (void *)0x00000000, (void *)0xC3FB3D56, (void *)0x00000001,
    (void *)0x44DA9A04, (void *)0x00000000, (void *)0xC3DB6A16, (void *)0x00000001,
    (void *)0x44E0138D, (void *)0x00000000, (void *)0xC3CDA17C, (void *)0x00000001,
    (void *)0x44CE8F64, (void *)0x00000000, (void *)0xC4011030, (void *)0x00000001,
    (void *)0x44E8FBDF, (void *)0x00000000, (void *)0xC3ED28EC, (void *)0x00000001,
    (void *)0x44D45D50, (void *)0x00000000, (void *)0xC3EDE168, (void *)0x00000001,
    (void *)0x45451683, (void *)0x00000000, (void *)0xC559FFA6, (void *)0x00000001,
    (void *)0x4545110A, (void *)0x00000000, (void *)0xC55D2AB0, (void *)0x00000001,
    (void *)0x45454E04, (void *)0x00000000, (void *)0xC560B99A, (void *)0x00000001,
    (void *)0x454ADBA2, (void *)0x00000000, (void *)0xC55E56C9, (void *)0x00000001,
    (void *)0x454B5225, (void *)0x00000000, (void *)0xC561BBCF, (void *)0x00000001,
    (void *)0x45458A19, (void *)0x00000000, (void *)0xC5643242, (void *)0x00000001,
    (void *)0x454A1D1B, (void *)0x00000000, (void *)0xC55AE004, (void *)0x00000001,
    (void *)0xC27F1B23, (void *)0x00000000, (void *)0xC5360D12, (void *)0x00000001,
    (void *)0xC1D0FAE7, (void *)0x00000000, (void *)0xC5362360, (void *)0x00000001,
    (void *)0x414ED29E, (void *)0x00000000, (void *)0xC5360D12, (void *)0x00000001,
    (void *)0x4244BDEE, (void *)0x00000000, (void *)0xC5362360, (void *)0x00000001,
    (void *)0xC23C2969, (void *)0x00000000, (void *)0xC538ED64, (void *)0x00000001,
    (void *)0xC0D326C0, (void *)0x00000000, (void *)0xC53903B6, (void *)0x00000001,
    (void *)0x4201CC42, (void *)0x00000000, (void *)0xC53903B6, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80402FD4[96] = {
    (void *)0xC3C920D5, (void *)0x00000000, (void *)0xC561E906, (void *)0x00000001,
    (void *)0xC46D2912, (void *)0x00000000, (void *)0xC1A0A979, (void *)0x00000001,
    (void *)0xC5290560, (void *)0x00000000, (void *)0xC469630C, (void *)0x00000001,
    (void *)0xC50CCF54, (void *)0x00000000, (void *)0xC5D181F2, (void *)0x00000001,
    (void *)0xC51066FA, (void *)0x00000000, (void *)0xC5D777CF, (void *)0x00000001,
    (void *)0xC3B63EFA, (void *)0x00000000, (void *)0xC560CBC3, (void *)0x00000001,
    (void *)0xC3A42622, (void *)0x00000000, (void *)0xC5603EB0, (void *)0x00000001,
    (void *)0xC46BD8B4, (void *)0x00000000, (void *)0x42390D5D, (void *)0x00000001,
    (void *)0xC525B148, (void *)0x00000000, (void *)0xC452A5DE, (void *)0x00000001,
    (void *)0xC5111175, (void *)0x00000000, (void *)0xC5D49FAE, (void *)0x00000001,
    (void *)0xC393B2E5, (void *)0x00000000, (void *)0xC55F75E7, (void *)0x00000001,
    (void *)0xC46C1C66, (void *)0x00000000, (void *)0x429DE7BC, (void *)0x00000001,
    (void *)0xC52456C5, (void *)0x00000000, (void *)0xC448ECF6, (void *)0x00000001,
    (void *)0xC50CEA39, (void *)0x00000000, (void *)0xC5D4E142, (void *)0x00000001,
    (void *)0xC380EA4E, (void *)0x00000000, (void *)0xC55E5A8F, (void *)0x00000001,
    (void *)0xC46C6EEE, (void *)0x00000000, (void *)0x42E0C40B, (void *)0x00000001,
    (void *)0xC522E48F, (void *)0x00000000, (void *)0xC43DABF3, (void *)0x00000001,
    (void *)0xC50A95E7, (void *)0x00000000, (void *)0xC5D36F2B, (void *)0x00000001,
    (void *)0xC50EDAB4, (void *)0x00000000, (void *)0xC5D2FD6D, (void *)0x00000001,
    (void *)0xC46C5DCE, (void *)0x00000000, (void *)0x417A1C39, (void *)0x00000001,
    (void *)0xC52784DD, (void *)0x00000000, (void *)0xC45E4F85, (void *)0x00000001,
    (void *)0xC512CEFE, (void *)0x00000000, (void *)0xC5D60156, (void *)0x00000001,
    (void *)0xC50ED8E5, (void *)0x00000000, (void *)0xC5D606BA, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80403154[116] = {
    (void *)0xC52DD0D1, (void *)0x00000000, (void *)0xC523DFBA, (void *)0x00000001,
    (void *)0x461AE732, (void *)0x00000000, (void *)0xC5D7DB21, (void *)0x00000001,
    (void *)0x45FB95D3, (void *)0x00000000, (void *)0xC4882A7F, (void *)0x00000001,
    (void *)0x46020DB0, (void *)0x00000000, (void *)0xC592F8EC, (void *)0x00000001,
    (void *)0x45FB939C, (void *)0x00000000, (void *)0xC48F0F3B, (void *)0x00000001,
    (void *)0xC52F444A, (void *)0x00000000, (void *)0xC521890A, (void *)0x00000001,
    (void *)0x460148B8, (void *)0x00000000, (void *)0xC5931EB6, (void *)0x00000001,
    (void *)0x45FBA33D, (void *)0x00000000, (void *)0xC4821821, (void *)0x00000001,
    (void *)0x45FB9AB6, (void *)0x00000000, (void *)0xC495467F, (void *)0x00000001,
    (void *)0x461A2FE1, (void *)0x00000000, (void *)0xC5D7E11F, (void *)0x00000001,
    (void *)0xC52C8B54, (void *)0x00000000, (void *)0xC526581D, (void *)0x00000001,
    (void *)0xC52AF873, (void *)0x00000000, (void *)0xC5291D1B, (void *)0x00000001,
    (void *)0xC5296083, (void *)0x00000000, (void *)0xC52B6EE5, (void *)0x00000001,
    (void *)0x46197243, (void *)0x00000000, (void *)0xC5D7F15A, (void *)0x00000001,
    (void *)0x4618BEDC, (void *)0x00000000, (void *)0xC5D7F34C, (void *)0x00000001,
    (void *)0x46182658, (void *)0x00000000, (void *)0xC5D7DB25, (void *)0x00000001,
    (void *)0xC557CF91, (void *)0x00000000, (void *)0xC28F366A, (void *)0x00000001,
    (void *)0xC557AB12, (void *)0x00000000, (void *)0xC169762B, (void *)0x00000001,
    (void *)0xC557AB12, (void *)0x00000000, (void *)0x42574E6B, (void *)0x00000001,
    (void *)0xC557AB12, (void *)0x00000000, (void *)0x42EFED84, (void *)0x00000001,
    (void *)0xC553F65A, (void *)0x00000000, (void *)0xC230F4EC, (void *)0x00000001,
    (void *)0xC553F65A, (void *)0x00000000, (void *)0x419CF0C3, (void *)0x00000001,
    (void *)0xC553F65A, (void *)0x00000000, (void *)0x42AB8280, (void *)0x00000001,
    (void *)0x45FBA33D, (void *)0x00000000, (void *)0xC477055B, (void *)0x00000001,
    (void *)0x4602D54B, (void *)0x00000000, (void *)0xC592B664, (void *)0x00000001,
    (void *)0x4603A7FD, (void *)0x00000000, (void *)0xC5928A0A, (void *)0x00000001,
    (void *)0x460490DB, (void *)0x00000000, (void *)0xC5923156, (void *)0x00000001,
    (void *)0x461B8FC4, (void *)0x00000000, (void *)0xC5D7DB21, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80403324[204] = {
    (void *)0xC5669C98, (void *)0x00000000, (void *)0xC66E4AB8, (void *)0x00000001,
    (void *)0xC56D4779, (void *)0x00000000, (void *)0xC66E9F7B, (void *)0x00000001,
    (void *)0xC43E481A, (void *)0x00000000, (void *)0xC5B93421, (void *)0x00000001,
    (void *)0xC4555ECC, (void *)0x00000000, (void *)0xC5B7EE6A, (void *)0x00000001,
    (void *)0xC56393EC, (void *)0x00000000, (void *)0xC66E2129, (void *)0x00000001,
    (void *)0xC569E3DF, (void *)0x00000000, (void *)0xC66E7652, (void *)0x00000001,
    (void *)0xC4334E8C, (void *)0x00000000, (void *)0xC5B9D0DF, (void *)0x00000001,
    (void *)0xC449E87E, (void *)0x00000000, (void *)0xC5B889A8, (void *)0x00000001,
    (void *)0xC52E46EE, (void *)0x00000000, (void *)0xC638A971, (void *)0x00000001,
    (void *)0xC5353D1F, (void *)0x00000000, (void *)0xC6373166, (void *)0x00000001,
    (void *)0xC4BB5DCB, (void *)0x00000000, (void *)0xC611B5C2, (void *)0x00000001,
    (void *)0xC4C88A04, (void *)0x00000000, (void *)0xC6115DA4, (void *)0x00000001,
    (void *)0xC530676D, (void *)0x00000000, (void *)0xC6383871, (void *)0x00000001,
    (void *)0xC532AAFA, (void *)0x00000000, (void *)0xC637BE52, (void *)0x00000001,
    (void *)0xC4C19FB6, (void *)0x00000000, (void *)0xC6119153, (void *)0x00000001,
    (void *)0xC4CFE958, (void *)0x00000000, (void *)0xC611279F, (void *)0x00000001,
    (void *)0xC455F583, (void *)0x00000000, (void *)0xC5B65EF8, (void *)0x00000001,
    (void *)0xC44B07F5, (void *)0x00000000, (void *)0xC5B700FE, (void *)0x00000001,
    (void *)0xC43F1ACC, (void *)0x00000000, (void *)0xC5B7BFA2, (void *)0x00000001,
    (void *)0xC43377D9, (void *)0x00000000, (void *)0xC5B85017, (void *)0x00000001,
    (void *)0xC4BF549C, (void *)0x00000000, (void *)0xC612320A, (void *)0x00000001,
    (void *)0xC4C5E45A, (void *)0x00000000, (void *)0xC6120C5B, (void *)0x00000001,
    (void *)0xC4CC993F, (void *)0x00000000, (void *)0xC611DF00, (void *)0x00000001,
    (void *)0xC4D37B64, (void *)0x00000000, (void *)0xC611BD28, (void *)0x00000001,
    (void *)0xC508F112, (void *)0x00000000, (void *)0xC693CED7, (void *)0x00000001,
    (void *)0xC5064B58, (void *)0x00000000, (void *)0xC6932E33, (void *)0x00000001,
    (void *)0xC50BC214, (void *)0x00000000, (void *)0xC694648F, (void *)0x00000001,
    (void *)0xC50798F2, (void *)0x00000000, (void *)0xC69384B8, (void *)0x00000001,
    (void *)0xC565A73B, (void *)0x00000000, (void *)0xC66D8DCD, (void *)0x00000001,
    (void *)0xC56C686F, (void *)0x00000000, (void *)0xC66DF033, (void *)0x00000001,
    (void *)0xC50C6021, (void *)0x00000000, (void *)0xC693D138, (void *)0x00000001,
    (void *)0xC50AC2A0, (void *)0x00000000, (void *)0xC6938294, (void *)0x00000001,
    (void *)0xC507BA8B, (void *)0x00000000, (void *)0xC692EBCD, (void *)0x00000001,
    (void *)0xC4839948, (void *)0x00000000, (void *)0xC410C329, (void *)0x00000001,
    (void *)0xC47BCD50, (void *)0x00000000, (void *)0xC4099FB5, (void *)0x00000001,
    (void *)0xC465FE11, (void *)0x00000000, (void *)0xC3F6A176, (void *)0x00000001,
    (void *)0xC568C26A, (void *)0x00000000, (void *)0xC66DB971, (void *)0x00000001,
    (void *)0xC56F9A4A, (void *)0x00000000, (void *)0xC66E0DC3, (void *)0x00000001,
    (void *)0xC50DE8E9, (void *)0x00000000, (void *)0xC6941785, (void *)0x00000001,
    (void *)0xC5095123, (void *)0x00000000, (void *)0xC6933CF6, (void *)0x00000001,
    (void *)0xC50A53B2, (void *)0x00000000, (void *)0xC6941BE1, (void *)0x00000001,
    (void *)0xC470AD13, (void *)0x00000000, (void *)0xC4031883, (void *)0x00000001,
    (void *)0xC45929A2, (void *)0x00000000, (void *)0xC3FF2357, (void *)0x00000001,
    (void *)0xC4640BE4, (void *)0x00000000, (void *)0xC407B336, (void *)0x00000001,
    (void *)0xC46FF5AC, (void *)0x00000000, (void *)0xC40F5FCD, (void *)0x00000001,
    (void *)0xC47B1C08, (void *)0x00000000, (void *)0xC4167034, (void *)0x00000001,
    (void *)0xC535D614, (void *)0x00000000, (void *)0xC637F49A, (void *)0x00000001,
    (void *)0xC5335046, (void *)0x00000000, (void *)0xC6387FD7, (void *)0x00000001,
    (void *)0xC530E771, (void *)0x00000000, (void *)0xC638FF7B, (void *)0x00000001,
    (void *)0xC52EB391, (void *)0x00000000, (void *)0xC6396EB8, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80403654[216] = {
    (void *)0x435E4EED, (void *)0x00000000, (void *)0xC611BCE8, (void *)0x00000001,
    (void *)0xC2991805, (void *)0x00000000, (void *)0xC5BB0EAA, (void *)0x00000001,
    (void *)0xC32B705C, (void *)0x00000000, (void *)0xC5BCB40E, (void *)0x00000001,
    (void *)0x438BFFF6, (void *)0x00000000, (void *)0xC611BD48, (void *)0x00000001,
    (void *)0xC21B3591, (void *)0x00000000, (void *)0xC5BA63E1, (void *)0x00000001,
    (void *)0xC2F4EDAC, (void *)0x00000000, (void *)0xC5BBE331, (void *)0x00000001,
    (void *)0xC408C0A9, (void *)0x00000000, (void *)0xC644943D, (void *)0x00000001,
    (void *)0xC414F618, (void *)0x00000000, (void *)0xC644473D, (void *)0x00000001,
    (void *)0xC42A3DD1, (void *)0x00000000, (void *)0xC6446DF6, (void *)0x00000001,
    (void *)0x43967783, (void *)0x00000000, (void *)0xC6112E61, (void *)0x00000001,
    (void *)0x4341B042, (void *)0x00000000, (void *)0xC611341F, (void *)0x00000001,
    (void *)0xC4363356, (void *)0x00000000, (void *)0xC64435D7, (void *)0x00000001,
    (void *)0xC420D348, (void *)0x00000000, (void *)0xC644075C, (void *)0x00000001,
    (void *)0xC42C5F36, (void *)0x00000000, (void *)0xC643C529, (void *)0x00000001,
    (void *)0x43792F14, (void *)0x00000000, (void *)0xC6112E73, (void *)0x00000001,
    (void *)0x430FCE63, (void *)0x00000000, (void *)0xC6113172, (void *)0x00000001,
    (void *)0xC35918A7, (void *)0x00000000, (void *)0xC5BBE531, (void *)0x00000001,
    (void *)0xC32B45C3, (void *)0x00000000, (void *)0xC5BB1BEE, (void *)0x00000001,
    (void *)0xC2F6CD36, (void *)0x00000000, (void *)0xC5BA58A2, (void *)0x00000001,
    (void *)0xC2A31864, (void *)0x00000000, (void *)0xC5B999E3, (void *)0x00000001,
    (void *)0x4321D9E2, (void *)0x00000000, (void *)0xC611BC38, (void *)0x00000001,
    (void *)0xC5331A56, (void *)0x00000000, (void *)0xC60ED1BE, (void *)0x00000001,
    (void *)0xC41E2115, (void *)0x00000000, (void *)0xC644B0EC, (void *)0x00000001,
    (void *)0xC4114C5D, (void *)0x00000000, (void *)0xC644FCD7, (void *)0x00000001,
    (void *)0xC5513568, (void *)0x00000000, (void *)0xC66925CD, (void *)0x00000001,
    (void *)0xC53319EC, (void *)0x00000000, (void *)0xC60D43CC, (void *)0x00000001,
    (void *)0xC5314C08, (void *)0x00000000, (void *)0xC60E141D, (void *)0x00000001,
    (void *)0xC54F0137, (void *)0x00000000, (void *)0xC6689114, (void *)0x00000001,
    (void *)0xC5535191, (void *)0x00000000, (void *)0xC669CC5C, (void *)0x00000001,
    (void *)0xC5350764, (void *)0x00000000, (void *)0xC60E20A3, (void *)0x00000001,
    (void *)0xC5369BBE, (void *)0x00000000, (void *)0xC60D8361, (void *)0x00000001,
    (void *)0xC54D1550, (void *)0x00000000, (void *)0xC667E485, (void *)0x00000001,
    (void *)0xC54BC550, (void *)0x00000000, (void *)0xC668B79A, (void *)0x00000001,
    (void *)0xC54F5025, (void *)0x00000000, (void *)0xC669F2E1, (void *)0x00000001,
    (void *)0xC5CDCB71, (void *)0x00000000, (void *)0xC63A25F6, (void *)0x00000001,
    (void *)0xC5CBF93F, (void *)0x00000000, (void *)0xC63A3C85, (void *)0x00000001,
    (void *)0xC5C8A808, (void *)0x00000000, (void *)0xC63A5F8F, (void *)0x00000001,
    (void *)0x42102420, (void *)0x00000000, (void *)0xC38E9ED9, (void *)0x00000001,
    (void *)0x4302655A, (void *)0x00000000, (void *)0xC3AA47C8, (void *)0x00000001,
    (void *)0x432F0759, (void *)0x00000000, (void *)0xC3BA1B12, (void *)0x00000001,
    (void *)0xC54A1FA6, (void *)0x00000000, (void *)0xC6681248, (void *)0x00000001,
    (void *)0xC54D68C9, (void *)0x00000000, (void *)0xC669505C, (void *)0x00000001,
    (void *)0xC5C97081, (void *)0x00000000, (void *)0xC63AE648, (void *)0x00000001,
    (void *)0xC5CA54DB, (void *)0x00000000, (void *)0xC63A46D7, (void *)0x00000001,
    (void *)0xC5388435, (void *)0x00000000, (void *)0xC60CE5E0, (void *)0x00000001,
    (void *)0x42A00767, (void *)0x00000000, (void *)0xC39CC80A, (void *)0x00000001,
    (void *)0xC52F1E8B, (void *)0x00000000, (void *)0xC60ED997, (void *)0x00000001,
    (void *)0x41B61F6B, (void *)0x00000000, (void *)0xC3A7BD81, (void *)0x00000001,
    (void *)0x42963207, (void *)0x00000000, (void *)0xC3B6AC85, (void *)0x00000001,
    (void *)0x42F42042, (void *)0x00000000, (void *)0xC3C3E351, (void *)0x00000001,
    (void *)0xC5CB1E58, (void *)0x00000000, (void *)0xC63ADD3D, (void *)0x00000001,
    (void *)0xC5CCF808, (void *)0x00000000, (void *)0xC63AD6AE, (void *)0x00000001,
    (void *)0xC534BDD3, (void *)0x00000000, (void *)0xC60CB891, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804039B4[124] = {
    (void *)0x44014B76, (void *)0x00000000, (void *)0xC5C52B1D, (void *)0x00000001,
    (void *)0x4408185F, (void *)0x00000000, (void *)0xC5C530C1, (void *)0x00000001,
    (void *)0x440FC672, (void *)0x00000000, (void *)0xC5C5302D, (void *)0x00000001,
    (void *)0x4416CE6B, (void *)0x00000000, (void *)0xC5C53BD3, (void *)0x00000001,
    (void *)0x441FAE77, (void *)0x00000000, (void *)0xC5C538EE, (void *)0x00000001,
    (void *)0x4427D2DB, (void *)0x00000000, (void *)0xC5C54402, (void *)0x00000001,
    (void *)0x458CDFC1, (void *)0x00000000, (void *)0xC5C83B2B, (void *)0x00000001,
    (void *)0x458DC99E, (void *)0x00000000, (void *)0xC5C8502D, (void *)0x00000001,
    (void *)0x458EDD27, (void *)0x00000000, (void *)0xC5C840EC, (void *)0x00000001,
    (void *)0x458FEE9A, (void *)0x00000000, (void *)0xC5C8549A, (void *)0x00000001,
    (void *)0x45911804, (void *)0x00000000, (void *)0xC5C85037, (void *)0x00000001,
    (void *)0x4592021B, (void *)0x00000000, (void *)0xC5C8470E, (void *)0x00000001,
    (void *)0x4404A55B, (void *)0x00000000, (void *)0xC5C804C9, (void *)0x00000001,
    (void *)0x440CED64, (void *)0x00000000, (void *)0xC5C80ADB, (void *)0x00000001,
    (void *)0x4414203B, (void *)0x00000000, (void *)0xC5C80E29, (void *)0x00000001,
    (void *)0x441BB39C, (void *)0x00000000, (void *)0xC5C802AE, (void *)0x00000001,
    (void *)0x4424A5D0, (void *)0x00000000, (void *)0xC5C7F66D, (void *)0x00000001,
    (void *)0x442DDA53, (void *)0x00000000, (void *)0xC5C7FF4A, (void *)0x00000001,
    (void *)0x44E99442, (void *)0x00000000, (void *)0xC46BBCAF, (void *)0x00000001,
    (void *)0x44EB437D, (void *)0x00000000, (void *)0xC46278C1, (void *)0x00000001,
    (void *)0x44ED00C5, (void *)0x00000000, (void *)0xC45888A9, (void *)0x00000001,
    (void *)0x44EE6148, (void *)0x00000000, (void *)0xC4505249, (void *)0x00000001,
    (void *)0x44EF77CF, (void *)0x00000000, (void *)0xC4487392, (void *)0x00000001,
    (void *)0x44F13452, (void *)0x00000000, (void *)0xC4413780, (void *)0x00000001,
    (void *)0x44E18408, (void *)0x00000000, (void *)0xC468128F, (void *)0x00000001,
    (void *)0x44E2EA66, (void *)0x00000000, (void *)0xC460D99A, (void *)0x00000001,
    (void *)0x44E4AD48, (void *)0x00000000, (void *)0xC4589B85, (void *)0x00000001,
    (void *)0x44E5B171, (void *)0x00000000, (void *)0xC450BF56, (void *)0x00000001,
    (void *)0x44E7727F, (void *)0x00000000, (void *)0xC447CAC9, (void *)0x00000001,
    (void *)0x44E914EE, (void *)0x00000000, (void *)0xC43F227D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80403BA4[124] = {
    (void *)0x44014B76, (void *)0x00000000, (void *)0xC5C52B1D, (void *)0x00000001,
    (void *)0x4408185F, (void *)0x00000000, (void *)0xC5C530C1, (void *)0x00000001,
    (void *)0x440FC672, (void *)0x00000000, (void *)0xC5C5302D, (void *)0x00000001,
    (void *)0x4416CE6B, (void *)0x00000000, (void *)0xC5C53BD3, (void *)0x00000001,
    (void *)0x441FAE77, (void *)0x00000000, (void *)0xC5C538EE, (void *)0x00000001,
    (void *)0x4427D2DB, (void *)0x00000000, (void *)0xC5C54402, (void *)0x00000001,
    (void *)0x4518367F, (void *)0x00000000, (void *)0xC5B0A521, (void *)0x00000001,
    (void *)0x451A0A3D, (void *)0x00000000, (void *)0xC5B0BA23, (void *)0x00000001,
    (void *)0x451C3150, (void *)0x00000000, (void *)0xC5B0AAE1, (void *)0x00000001,
    (void *)0x451E5435, (void *)0x00000000, (void *)0xC5B0BE8D, (void *)0x00000001,
    (void *)0x4520A70A, (void *)0x00000000, (void *)0xC5B0BA2B, (void *)0x00000001,
    (void *)0x45227B37, (void *)0x00000000, (void *)0xC5B0B104, (void *)0x00000001,
    (void *)0x4404A55B, (void *)0x00000000, (void *)0xC5C804C9, (void *)0x00000001,
    (void *)0x440CED64, (void *)0x00000000, (void *)0xC5C80ADB, (void *)0x00000001,
    (void *)0x4414203B, (void *)0x00000000, (void *)0xC5C80E29, (void *)0x00000001,
    (void *)0x441BB39C, (void *)0x00000000, (void *)0xC5C802AE, (void *)0x00000001,
    (void *)0x4424A5D0, (void *)0x00000000, (void *)0xC5C7F66D, (void *)0x00000001,
    (void *)0x442DDA53, (void *)0x00000000, (void *)0xC5C7FF4A, (void *)0x00000001,
    (void *)0x453EF256, (void *)0x00000000, (void *)0xC4436309, (void *)0x00000001,
    (void *)0x453FC9F0, (void *)0x00000000, (void *)0xC43A1F1C, (void *)0x00000001,
    (void *)0x4540A893, (void *)0x00000000, (void *)0xC4302F04, (void *)0x00000001,
    (void *)0x454158D5, (void *)0x00000000, (void *)0xC427F8A2, (void *)0x00000001,
    (void *)0x4541E419, (void *)0x00000000, (void *)0xC42019ED, (void *)0x00000001,
    (void *)0x4542C25A, (void *)0x00000000, (void *)0xC418DDDB, (void *)0x00000001,
    (void *)0x453AEA35, (void *)0x00000000, (void *)0xC43FB8EA, (void *)0x00000001,
    (void *)0x453B9D64, (void *)0x00000000, (void *)0xC4387FF5, (void *)0x00000001,
    (void *)0x453C7ED5, (void *)0x00000000, (void *)0xC43041DE, (void *)0x00000001,
    (void *)0x453D00E9, (void *)0x00000000, (void *)0xC42865AF, (void *)0x00000001,
    (void *)0x453DE175, (void *)0x00000000, (void *)0xC41F7124, (void *)0x00000001,
    (void *)0x453EB2A8, (void *)0x00000000, (void *)0xC416C8D7, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80403D94[80] = {
    (void *)0xC281157E, (void *)0x00000000, (void *)0x44C629D3, (void *)0x00000001,
    (void *)0xC214E7FD, (void *)0x00000000, (void *)0x44C63DFC, (void *)0x00000001,
    (void *)0xC142B7F4, (void *)0x00000000, (void *)0x44C635E3, (void *)0x00000001,
    (void *)0x41667C1C, (void *)0x00000000, (void *)0x44C631DB, (void *)0x00000001,
    (void *)0x422FD220, (void *)0x00000000, (void *)0x44C5F9FC, (void *)0x00000001,
    (void *)0xC24F9FBC, (void *)0x00000000, (void *)0x44C0A298, (void *)0x00000001,
    (void *)0xC1C4B978, (void *)0x00000000, (void *)0x44C0B6C1, (void *)0x00000001,
    (void *)0x3EEEA50D, (void *)0x00000000, (void *)0x44C0AEA8, (void *)0x00000001,
    (void *)0x41D85490, (void *)0x00000000, (void *)0x44C0AAA0, (void *)0x00000001,
    (void *)0x42625D69, (void *)0x00000000, (void *)0x44C072C1, (void *)0x00000001,
    (void *)0x44C4E093, (void *)0x00000000, (void *)0xC4B81021, (void *)0x00000001,
    (void *)0x44C8452F, (void *)0x00000000, (void *)0xC4B85083, (void *)0x00000001,
    (void *)0x44CBDAF2, (void *)0x00000000, (void *)0xC4B88BD7, (void *)0x00000001,
    (void *)0x44CF97AE, (void *)0x00000000, (void *)0xC4B8CF64, (void *)0x00000001,
    (void *)0x44D34F44, (void *)0x00000000, (void *)0xC4B9265E, (void *)0x00000001,
    (void *)0x44C63AE1, (void *)0x00000000, (void *)0xC4B377D7, (void *)0x00000001,
    (void *)0x44CA52B8, (void *)0x00000000, (void *)0xC4B3ACFE, (void *)0x00000001,
    (void *)0x44CDEB02, (void *)0x00000000, (void *)0xC4B3E839, (void *)0x00000001,
    (void *)0x44D21FAE, (void *)0x00000000, (void *)0xC4B3F8E5, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80403ED4[116] = {
    (void *)0xC281157E, (void *)0x00000000, (void *)0x44C629D3, (void *)0x00000001,
    (void *)0xC214E7FD, (void *)0x00000000, (void *)0x44C63DFC, (void *)0x00000001,
    (void *)0xC142B7F4, (void *)0x00000000, (void *)0x44C635E3, (void *)0x00000001,
    (void *)0x41667C1C, (void *)0x00000000, (void *)0x44C631DB, (void *)0x00000001,
    (void *)0x422FD220, (void *)0x00000000, (void *)0x44C5F9FC, (void *)0x00000001,
    (void *)0xC24F9FBC, (void *)0x00000000, (void *)0x44C0A298, (void *)0x00000001,
    (void *)0xC1C4B978, (void *)0x00000000, (void *)0x44C0B6C1, (void *)0x00000001,
    (void *)0x3EEEA50D, (void *)0x00000000, (void *)0x44C0AEA8, (void *)0x00000001,
    (void *)0x41D85490, (void *)0x00000000, (void *)0x44C0AAA0, (void *)0x00000001,
    (void *)0x42625D69, (void *)0x00000000, (void *)0x44C072C1, (void *)0x00000001,
    (void *)0x45266FCB, (void *)0x00000000, (void *)0xC4F8D829, (void *)0x00000001,
    (void *)0x45285A31, (void *)0x00000000, (void *)0xC4F8B75C, (void *)0x00000001,
    (void *)0x452A502D, (void *)0x00000000, (void *)0xC4F87625, (void *)0x00000001,
    (void *)0x452C579E, (void *)0x00000000, (void *)0xC4F83D27, (void *)0x00000001,
    (void *)0x452DFA9C, (void *)0x00000000, (void *)0xC4F84CEE, (void *)0x00000001,
    (void *)0x4526FABC, (void *)0x00000000, (void *)0xC4F2B052, (void *)0x00000001,
    (void *)0x4529305E, (void *)0x00000000, (void *)0xC4F2D23D, (void *)0x00000001,
    (void *)0x452B5208, (void *)0x00000000, (void *)0xC4F2A991, (void *)0x00000001,
    (void *)0x452D6846, (void *)0x00000000, (void *)0xC4F271BA, (void *)0x00000001,
    (void *)0x4253B9D6, (void *)0x00000000, (void *)0xC54289FC, (void *)0x00000001,
    (void *)0x419C55EA, (void *)0x00000000, (void *)0xC5429077, (void *)0x00000001,
    (void *)0xC168FE1E, (void *)0x00000000, (void *)0xC5428F5C, (void *)0x00000001,
    (void *)0xC247A88A, (void *)0x00000000, (void *)0xC54293D7, (void *)0x00000001,
    (void *)0x42784F57, (void *)0x00000000, (void *)0xC545B7F0, (void *)0x00000001,
    (void *)0x420F8FF7, (void *)0x00000000, (void *)0xC545A550, (void *)0x00000001,
    (void *)0x405B4784, (void *)0x00000000, (void *)0xC545A1A6, (void *)0x00000001,
    (void *)0xC1DF9513, (void *)0x00000000, (void *)0xC545ACCD, (void *)0x00000001,
    (void *)0xC26A650A, (void *)0x00000000, (void *)0xC545A7C3, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804040A4[80] = {
    (void *)0xC2AC4BF5, (void *)0x00000000, (void *)0xC4A3CF2B, (void *)0x00000001,
    (void *)0xC25AB2D7, (void *)0x00000000, (void *)0xC4A3BB02, (void *)0x00000001,
    (void *)0xC1A2185F, (void *)0x00000000, (void *)0xC4A3C31B, (void *)0x00000001,
    (void *)0x4185ABEE, (void *)0x00000000, (void *)0xC4A3A5DB, (void *)0x00000001,
    (void *)0x424582A2, (void *)0x00000000, (void *)0xC4A3BC7B, (void *)0x00000001,
    (void *)0xC2868CC8, (void *)0x00000000, (void *)0xC4AB6AA8, (void *)0x00000001,
    (void *)0xC20B0BFE, (void *)0x00000000, (void *)0xC4AB567F, (void *)0x00000001,
    (void *)0xC01B65DC, (void *)0x00000000, (void *)0xC4AB7FD7, (void *)0x00000001,
    (void *)0x41F3137A, (void *)0x00000000, (void *)0xC4AB83DF, (void *)0x00000001,
    (void *)0x428457F9, (void *)0x00000000, (void *)0xC4AB7937, (void *)0x00000001,
    (void *)0x445F6FA4, (void *)0x00000000, (void *)0x4454FF0E, (void *)0x00000001,
    (void *)0x44562417, (void *)0x00000000, (void *)0x4454E51F, (void *)0x00000001,
    (void *)0x444CFBB1, (void *)0x00000000, (void *)0x44553A6D, (void *)0x00000001,
    (void *)0x44438363, (void *)0x00000000, (void *)0x4454D79E, (void *)0x00000001,
    (void *)0x44643FF5, (void *)0x00000000, (void *)0x44466201, (void *)0x00000001,
    (void *)0x445B2D05, (void *)0x00000000, (void *)0x4446AC80, (void *)0x00000001,
    (void *)0x44521CAF, (void *)0x00000000, (void *)0x4446BB28, (void *)0x00000001,
    (void *)0x4448B064, (void *)0x00000000, (void *)0x44468E89, (void *)0x00000001,
    (void *)0x443F7261, (void *)0x00000000, (void *)0x444651D1, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804041E4[108] = {
    (void *)0xC29C21FA, (void *)0x00000000, (void *)0x44940D2F, (void *)0x00000001,
    (void *)0xC21C664F, (void *)0x00000000, (void *)0x44940CBC, (void *)0x00000001,
    (void *)0xBFBE862F, (void *)0x00000000, (void *)0x4493EA25, (void *)0x00000001,
    (void *)0x41EF7F9C, (void *)0x00000000, (void *)0x44942323, (void *)0x00000001,
    (void *)0x42850A43, (void *)0x00000000, (void *)0x4493D0D5, (void *)0x00000001,
    (void *)0xC2701ACF, (void *)0x00000000, (void *)0x449A98D5, (void *)0x00000001,
    (void *)0xC1BD138A, (void *)0x00000000, (void *)0x449A55AA, (void *)0x00000001,
    (void *)0x416A0B39, (void *)0x00000000, (void *)0x449A1A87, (void *)0x00000001,
    (void *)0x4254DCF5, (void *)0x00000000, (void *)0x449A3117, (void *)0x00000001,
    (void *)0xC493C1D3, (void *)0x00000000, (void *)0xC41B0E1E, (void *)0x00000001,
    (void *)0xC495C07B, (void *)0x00000000, (void *)0xC41209BF, (void *)0x00000001,
    (void *)0xC4921819, (void *)0x00000000, (void *)0xC424091D, (void *)0x00000001,
    (void *)0xC4966E66, (void *)0x00000000, (void *)0xC42BE0FC, (void *)0x00000001,
    (void *)0xC4981EC1, (void *)0x00000000, (void *)0xC4244F2E, (void *)0x00000001,
    (void *)0xC499DFF8, (void *)0x00000000, (void *)0xC41AD880, (void *)0x00000001,
    (void *)0xC49BCC93, (void *)0x00000000, (void *)0xC4129768, (void *)0x00000001,
    (void *)0xC555DA7F, (void *)0x00000000, (void *)0xC52D5E35, (void *)0x00000001,
    (void *)0xC55A1EFA, (void *)0x00000000, (void *)0xC52D8A04, (void *)0x00000001,
    (void *)0xC55AF7F0, (void *)0x00000000, (void *)0xC52B465E, (void *)0x00000001,
    (void *)0xC55BEFB2, (void *)0x00000000, (void *)0xC528DCD1, (void *)0x00000001,
    (void *)0xC55D10DD, (void *)0x00000000, (void *)0xC52691FC, (void *)0x00000001,
    (void *)0xC556AD75, (void *)0x00000000, (void *)0xC52B4DF4, (void *)0x00000001,
    (void *)0xC557AA93, (void *)0x00000000, (void *)0xC528EDBA, (void *)0x00000001,
    (void *)0xC5589F8D, (void *)0x00000000, (void *)0xC526472F, (void *)0x00000001,
    (void *)0xC559B898, (void *)0x00000000, (void *)0xC523EE39, (void *)0x00000001,
    (void *)0xC55E050E, (void *)0x00000000, (void *)0xC5243214, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80404394[88] = {
    (void *)0x432B0FCC, (void *)0x00000000, (void *)0x44FC4EE1, (void *)0x00000001,
    (void *)0x432B83FE, (void *)0x00000000, (void *)0x4507E09C, (void *)0x00000001,
    (void *)0x432B542C, (void *)0x00000000, (void *)0x45016771, (void *)0x00000001,
    (void *)0x432AD76D, (void *)0x00000000, (void *)0x4504BE56, (void *)0x00000001,
    (void *)0x43715D0E, (void *)0x00000000, (void *)0x4503247F, (void *)0x00000001,
    (void *)0x4372E50B, (void *)0x00000000, (void *)0x44FFEDE3, (void *)0x00000001,
    (void *)0x4372EE01, (void *)0x00000000, (void *)0x450644F6, (void *)0x00000001,
    (void *)0x4355BD56, (void *)0x00000000, (void *)0x43ABAD12, (void *)0x00000001,
    (void *)0x43563189, (void *)0x00000000, (void *)0x43F97660, (void *)0x00000001,
    (void *)0x435601B7, (void *)0x00000000, (void *)0x43C5ACF7, (void *)0x00000001,
    (void *)0x435584FE, (void *)0x00000000, (void *)0x43E0641F, (void *)0x00000001,
    (void *)0x438E0556, (void *)0x00000000, (void *)0x43D39577, (void *)0x00000001,
    (void *)0x438EC955, (void *)0x00000000, (void *)0x43BA2900, (void *)0x00000001,
    (void *)0x438ECDD0, (void *)0x00000000, (void *)0x43EC991D, (void *)0x00000001,
    (void *)0x44901506, (void *)0x00000000, (void *)0xC4DA7BE7, (void *)0x00000001,
    (void *)0x4490238D, (void *)0x00000000, (void *)0xC4C7099A, (void *)0x00000001,
    (void *)0x44901D91, (void *)0x00000000, (void *)0xC4D3FBF0, (void *)0x00000001,
    (void *)0x44900DFC, (void *)0x00000000, (void *)0xC4CD4E25, (void *)0x00000001,
    (void *)0x4498DEB0, (void *)0x00000000, (void *)0xC4D081D3, (void *)0x00000001,
    (void *)0x44990FAE, (void *)0x00000000, (void *)0xC4D6DCEE, (void *)0x00000001,
    (void *)0x449910CD, (void *)0x00000000, (void *)0xC4CA40E5, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804044F4[88] = {
    (void *)0xC4866E04, (void *)0x00000000, (void *)0x44EAC3A6, (void *)0x00000001,
    (void *)0xC48F19EC, (void *)0x00000000, (void *)0x44FDEB7D, (void *)0x00000001,
    (void *)0xC48C8191, (void *)0x00000000, (void *)0x44ED7B5C, (void *)0x00000001,
    (void *)0xC492F7BE, (void *)0x00000000, (void *)0x44F0F5DB, (void *)0x00000001,
    (void *)0xC48375FC, (void *)0x00000000, (void *)0x44F393CF, (void *)0x00000001,
    (void *)0xC47D3A8F, (void *)0x00000000, (void *)0x44EEF796, (void *)0x00000001,
    (void *)0xC4891579, (void *)0x00000000, (void *)0x44F8AAD1, (void *)0x00000001,
    (void *)0x451844CD, (void *)0x00000000, (void *)0xC39D44BC, (void *)0x00000001,
    (void *)0x45180917, (void *)0x00000000, (void *)0xC2E251AA, (void *)0x00000001,
    (void *)0x451A2348, (void *)0x00000000, (void *)0xC322D831, (void *)0x00000001,
    (void *)0x45180400, (void *)0x00000000, (void *)0xC35305A8, (void *)0x00000001,
    (void *)0x451A4E19, (void *)0x00000000, (void *)0xC3842E11, (void *)0x00000001,
    (void *)0x451A3B7D, (void *)0x00000000, (void *)0xC3B5DA82, (void *)0x00000001,
    (void *)0x451A3C08, (void *)0x00000000, (void *)0xC289AAAA, (void *)0x00000001,
    (void *)0x4435B8CA, (void *)0x00000000, (void *)0xC5459473, (void *)0x00000001,
    (void *)0x446A9D25, (void *)0x00000000, (void *)0xC5458856, (void *)0x00000001,
    (void *)0x4446E0F9, (void *)0x00000000, (void *)0xC54598D9, (void *)0x00000001,
    (void *)0x44595AED, (void *)0x00000000, (void *)0xC5458662, (void *)0x00000001,
    (void *)0x4451DA65, (void *)0x00000000, (void *)0xC540570A, (void *)0x00000001,
    (void *)0x443DA08B, (void *)0x00000000, (void *)0xC5404035, (void *)0x00000001,
    (void *)0x446355B5, (void *)0x00000000, (void *)0xC5403AAC, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80404654[208] = {
    (void *)0xC59472C1, (void *)0x00000000, (void *)0xC40568E7, (void *)0x00000001,
    (void *)0xC594729E, (void *)0x00000000, (void *)0xC3F52073, (void *)0x00000001,
    (void *)0xC594581B, (void *)0x00000000, (void *)0xC3DBB3CD, (void *)0x00000001,
    (void *)0xC59474C7, (void *)0x00000000, (void *)0xC3B91D7A, (void *)0x00000001,
    (void *)0xC5945A23, (void *)0x00000000, (void *)0xC39F913E, (void *)0x00000001,
    (void *)0xC5944F7D, (void *)0x00000000, (void *)0xC3892659, (void *)0x00000001,
    (void *)0xC596D61B, (void *)0x00000000, (void *)0xC395525B, (void *)0x00000001,
    (void *)0xC574E9CF, (void *)0x00000000, (void *)0x458997A2, (void *)0x00000001,
    (void *)0xC5725B06, (void *)0x00000000, (void *)0x45898F39, (void *)0x00000001,
    (void *)0xC56FB6AC, (void *)0x00000000, (void *)0x4589977F, (void *)0x00000001,
    (void *)0xC569AC77, (void *)0x00000000, (void *)0x458AEEC3, (void *)0x00000001,
    (void *)0xC56E449C, (void *)0x00000000, (void *)0x458AF983, (void *)0x00000001,
    (void *)0xC5778CB0, (void *)0x00000000, (void *)0x458999F4, (void *)0x00000001,
    (void *)0xC56BF3AE, (void *)0x00000000, (void *)0x458AF237, (void *)0x00000001,
    (void *)0xC578CA25, (void *)0x00000000, (void *)0x458AE164, (void *)0x00000001,
    (void *)0xC5761A4E, (void *)0x00000000, (void *)0x458AE164, (void *)0x00000001,
    (void *)0xC5738252, (void *)0x00000000, (void *)0x458AE7F4, (void *)0x00000001,
    (void *)0xC570D0C9, (void *)0x00000000, (void *)0x458AF40C, (void *)0x00000001,
    (void *)0xC596E152, (void *)0x00000000, (void *)0xC3AF413E, (void *)0x00000001,
    (void *)0xC596E152, (void *)0x00000000, (void *)0xC3C87CB6, (void *)0x00000001,
    (void *)0xC596E152, (void *)0x00000000, (void *)0xC3E5ECBC, (void *)0x00000001,
    (void *)0xC596E152, (void *)0x00000000, (void *)0xC3FFDB9F, (void *)0x00000001,
    (void *)0xC56D30D5, (void *)0x00000000, (void *)0x4589977F, (void *)0x00000001,
    (void *)0xC56AAB02, (void *)0x00000000, (void *)0x45898E44, (void *)0x00000001,
    (void *)0xC555BB9E, (void *)0x00000000, (void *)0x45AA76EE, (void *)0x00000001,
    (void *)0xC555A846, (void *)0x00000000, (void *)0x45A91E0E, (void *)0x00000001,
    (void *)0xC55598D9, (void *)0x00000000, (void *)0x45A7C789, (void *)0x00000001,
    (void *)0xC555AB79, (void *)0x00000000, (void *)0x45A65F56, (void *)0x00000001,
    (void *)0xC555AE19, (void *)0x00000000, (void *)0x45A4DBFE, (void *)0x00000001,
    (void *)0xC555C323, (void *)0x00000000, (void *)0x45A3A47F, (void *)0x00000001,
    (void *)0x459E208F, (void *)0x00000000, (void *)0x44DA45BA, (void *)0x00000001,
    (void *)0x459B455C, (void *)0x00000000, (void *)0x44E21927, (void *)0x00000001,
    (void *)0x45993D6F, (void *)0x00000000, (void *)0x44E23083, (void *)0x00000001,
    (void *)0x459FC91F, (void *)0x00000000, (void *)0x44DA3764, (void *)0x00000001,
    (void *)0x459C4710, (void *)0x00000000, (void *)0x44DA27AE, (void *)0x00000001,
    (void *)0x459A60D1, (void *)0x00000000, (void *)0x44DA2462, (void *)0x00000001,
    (void *)0x45987133, (void *)0x00000000, (void *)0x44DA30DD, (void *)0x00000001,
    (void *)0x455AB8A0, (void *)0x00000000, (void *)0xC5244179, (void *)0x00000001,
    (void *)0x45597856, (void *)0x00000000, (void *)0xC51F6750, (void *)0x00000001,
    (void *)0x45556883, (void *)0x00000000, (void *)0xC51FB621, (void *)0x00000001,
    (void *)0x45515B54, (void *)0x00000000, (void *)0xC5200F96, (void *)0x00000001,
    (void *)0x4557420C, (void *)0x00000000, (void *)0xC525061D, (void *)0x00000001,
    (void *)0x45535781, (void *)0x00000000, (void *)0xC5261791, (void *)0x00000001,
    (void *)0x454FF087, (void *)0x00000000, (void *)0xC526C64A, (void *)0x00000001,
    (void *)0xC55245E7, (void *)0x00000000, (void *)0x45A43198, (void *)0x00000001,
    (void *)0xC5526AD1, (void *)0x00000000, (void *)0x45A5C78B, (void *)0x00000001,
    (void *)0xC5527D44, (void *)0x00000000, (void *)0x45A74B0A, (void *)0x00000001,
    (void *)0xC5527D44, (void *)0x00000000, (void *)0x45A8D7C7, (void *)0x00000001,
    (void *)0xC5528FBA, (void *)0x00000000, (void *)0x45AA1AAE, (void *)0x00000001,
    (void *)0x459D3548, (void *)0x00000000, (void *)0x44E21927, (void *)0x00000001,
    (void *)0x459F3437, (void *)0x00000000, (void *)0x44E25548, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80404994[200] = {
    (void *)0x4598C673, (void *)0x00000000, (void *)0x44E7685A, (void *)0x00000001,
    (void *)0x459A65E3, (void *)0x00000000, (void *)0x44E74DF4, (void *)0x00000001,
    (void *)0x459C1A02, (void *)0x00000000, (void *)0x44E78D68, (void *)0x00000001,
    (void *)0x459DBB81, (void *)0x00000000, (void *)0x44E77F0A, (void *)0x00000001,
    (void *)0x459F7162, (void *)0x00000000, (void *)0x44E74ED1, (void *)0x00000001,
    (void *)0x459993CB, (void *)0x00000000, (void *)0x44F099A2, (void *)0x00000001,
    (void *)0x4555A50A, (void *)0x00000000, (void *)0xC513CDA2, (void *)0x00000001,
    (void *)0x45586610, (void *)0x00000000, (void *)0xC513ED96, (void *)0x00000001,
    (void *)0x455B3656, (void *)0x00000000, (void *)0xC513E0EE, (void *)0x00000001,
    (void *)0xC59505D1, (void *)0x00000000, (void *)0x457DE95C, (void *)0x00000001,
    (void *)0xC5947AAC, (void *)0x00000000, (void *)0x4578288F, (void *)0x00000001,
    (void *)0xC593AE66, (void *)0x00000000, (void *)0x457AB581, (void *)0x00000001,
    (void *)0xC592EE35, (void *)0x00000000, (void *)0x457D1D3F, (void *)0x00000001,
    (void *)0xC59232B8, (void *)0x00000000, (void *)0x457F6ED5, (void *)0x00000001,
    (void *)0xC59179F6, (void *)0x00000000, (void *)0x4580ECDF, (void *)0x00000001,
    (void *)0xC5929E3D, (void *)0x00000000, (void *)0x4582CC68, (void *)0x00000001,
    (void *)0x45529A10, (void *)0x00000000, (void *)0xC513E733, (void *)0x00000001,
    (void *)0xC5935E9A, (void *)0x00000000, (void *)0x4581C208, (void *)0x00000001,
    (void *)0xC5944B64, (void *)0x00000000, (void *)0x45805EE3, (void *)0x00000001,
    (void *)0xC595D4FE, (void *)0x00000000, (void *)0x457B2306, (void *)0x00000001,
    (void *)0xC596D08B, (void *)0x00000000, (void *)0x457897DF, (void *)0x00000001,
    (void *)0x459B5912, (void *)0x00000000, (void *)0x44F04E14, (void *)0x00000001,
    (void *)0x459D0B79, (void *)0x00000000, (void *)0x44F04E14, (void *)0x00000001,
    (void *)0x459EBDE1, (void *)0x00000000, (void *)0x44F04E14, (void *)0x00000001,
    (void *)0xC5970E27, (void *)0x00000000, (void *)0x43EBC66A, (void *)0x00000001,
    (void *)0xC59542BE, (void *)0x00000000, (void *)0x43DF8364, (void *)0x00000001,
    (void *)0xC59534EC, (void *)0x00000000, (void *)0x43C2F1E2, (void *)0x00000001,
    (void *)0x4559B635, (void *)0x00000000, (void *)0xC516E019, (void *)0x00000001,
    (void *)0x4556F2AC, (void *)0x00000000, (void *)0xC516D1EC, (void *)0x00000001,
    (void *)0x454FD2FA, (void *)0x00000000, (void *)0xC513F933, (void *)0x00000001,
    (void *)0xC5952B06, (void *)0x00000000, (void *)0x43AB8B8C, (void *)0x00000001,
    (void *)0xC59538A8, (void *)0x00000000, (void *)0x43943635, (void *)0x00000001,
    (void *)0xC5953554, (void *)0x00000000, (void *)0x437A0CFB, (void *)0x00000001,
    (void *)0xC595BAEE, (void *)0x00000000, (void *)0x44C4787B, (void *)0x00000001,
    (void *)0xC5963C81, (void *)0x00000000, (void *)0x44CAF3CF, (void *)0x00000001,
    (void *)0xC596CAE3, (void *)0x00000000, (void *)0x44D10BF0, (void *)0x00000001,
    (void *)0xC5974CAE, (void *)0x00000000, (void *)0x44D6F591, (void *)0x00000001,
    (void *)0xC597E3C9, (void *)0x00000000, (void *)0x44DDB287, (void *)0x00000001,
    (void *)0xC5992DBC, (void *)0x00000000, (void *)0x44D84A2D, (void *)0x00000001,
    (void *)0xC599CD5E, (void *)0x00000000, (void *)0x44DF075C, (void *)0x00000001,
    (void *)0x45540D3B, (void *)0x00000000, (void *)0xC516B85A, (void *)0x00000001,
    (void *)0xC597A16F, (void *)0x00000000, (void *)0x44C51D48, (void *)0x00000001,
    (void *)0x455127CB, (void *)0x00000000, (void *)0xC516B85A, (void *)0x00000001,
    (void *)0xC5970010, (void *)0x00000000, (void *)0x43883C7B, (void *)0x00000001,
    (void *)0xC5970E29, (void *)0x00000000, (void *)0x43A00515, (void *)0x00000001,
    (void *)0xC5970E29, (void *)0x00000000, (void *)0x43B8AF32, (void *)0x00000001,
    (void *)0xC5970010, (void *)0x00000000, (void *)0x43D31C50, (void *)0x00000001,
    (void *)0xC598ADE9, (void *)0x00000000, (void *)0x44D1B2B8, (void *)0x00000001,
    (void *)0xC5982E10, (void *)0x00000000, (void *)0x44CB1B4C, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80404CB4[64] = {
    (void *)0x43787653, (void *)0x00000000, (void *)0xC5582CFA, (void *)0x00000001,
    (void *)0x43856890, (void *)0x00000000, (void *)0xC55A8DF8, (void *)0x00000001,
    (void *)0x438FC40B, (void *)0x00000000, (void *)0xC55CF0A4, (void *)0x00000001,
    (void *)0x439B9F80, (void *)0x00000000, (void *)0xC55F6117, (void *)0x00000001,
    (void *)0x434C67CF, (void *)0x00000000, (void *)0xC55AB0A0, (void *)0x00000001,
    (void *)0x4360954D, (void *)0x00000000, (void *)0xC55D308F, (void *)0x00000001,
    (void *)0x43783113, (void *)0x00000000, (void *)0xC560250A, (void *)0x00000001,
    (void *)0xC32EEEBF, (void *)0x00000000, (void *)0x4492E47B, (void *)0x00000001,
    (void *)0xC2F801BE, (void *)0x00000000, (void *)0x44942BF8, (void *)0x00000001,
    (void *)0xC290B556, (void *)0x00000000, (void *)0x44955A5E, (void *)0x00000001,
    (void *)0xC31FC53F, (void *)0x00000000, (void *)0x449D4F2B, (void *)0x00000001,
    (void *)0xC2E4F340, (void *)0x00000000, (void *)0x449DF2C9, (void *)0x00000001,
    (void *)0xC26A2111, (void *)0x00000000, (void *)0x449F0CCD, (void *)0x00000001,
    (void *)0xC1B2101E, (void *)0x00000000, (void *)0x44970073, (void *)0x00000001,
    (void *)0xC352BDD3, (void *)0x00000000, (void *)0x449C8A7F, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80404DB4[96] = {
    (void *)0x43787653, (void *)0x00000000, (void *)0xC5582CFA, (void *)0x00000001,
    (void *)0x43856890, (void *)0x00000000, (void *)0xC55A8DF8, (void *)0x00000001,
    (void *)0x438FC40B, (void *)0x00000000, (void *)0xC55CF0A4, (void *)0x00000001,
    (void *)0x439B9F80, (void *)0x00000000, (void *)0xC55F6117, (void *)0x00000001,
    (void *)0x434C67CF, (void *)0x00000000, (void *)0xC55AB0A0, (void *)0x00000001,
    (void *)0x4360954D, (void *)0x00000000, (void *)0xC55D308F, (void *)0x00000001,
    (void *)0x43783113, (void *)0x00000000, (void *)0xC560250A, (void *)0x00000001,
    (void *)0x44D705B2, (void *)0x00000000, (void *)0xC40D050B, (void *)0x00000001,
    (void *)0x44DD9354, (void *)0x00000000, (void *)0xC40538CA, (void *)0x00000001,
    (void *)0x44E34883, (void *)0x00000000, (void *)0xC3FB3D56, (void *)0x00000001,
    (void *)0x44DA9A04, (void *)0x00000000, (void *)0xC3DB6A16, (void *)0x00000001,
    (void *)0x44E0138D, (void *)0x00000000, (void *)0xC3CDA17C, (void *)0x00000001,
    (void *)0x44CE8F64, (void *)0x00000000, (void *)0xC4011030, (void *)0x00000001,
    (void *)0x44E8FBDF, (void *)0x00000000, (void *)0xC3ED28EC, (void *)0x00000001,
    (void *)0x44D45D50, (void *)0x00000000, (void *)0xC3EDE168, (void *)0x00000001,
    (void *)0xC32EEEBF, (void *)0x00000000, (void *)0x4492E47B, (void *)0x00000001,
    (void *)0xC2F801BE, (void *)0x00000000, (void *)0x44942BF8, (void *)0x00000001,
    (void *)0xC290B556, (void *)0x00000000, (void *)0x44955A5E, (void *)0x00000001,
    (void *)0xC31FC53F, (void *)0x00000000, (void *)0x449D4F2B, (void *)0x00000001,
    (void *)0xC2E4F340, (void *)0x00000000, (void *)0x449DF2C9, (void *)0x00000001,
    (void *)0xC26A2111, (void *)0x00000000, (void *)0x449F0CCD, (void *)0x00000001,
    (void *)0xC1B2101E, (void *)0x00000000, (void *)0x44970073, (void *)0x00000001,
    (void *)0xC352BDD3, (void *)0x00000000, (void *)0x449C8A7F, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80404F34[96] = {
    (void *)0xC3C920D5, (void *)0x00000000, (void *)0xC561E906, (void *)0x00000001,
    (void *)0xC46D2912, (void *)0x00000000, (void *)0xC1A0A979, (void *)0x00000001,
    (void *)0xC5290560, (void *)0x00000000, (void *)0xC469630C, (void *)0x00000001,
    (void *)0xC50CCF54, (void *)0x00000000, (void *)0xC5D181F2, (void *)0x00000001,
    (void *)0xC51066FA, (void *)0x00000000, (void *)0xC5D777CF, (void *)0x00000001,
    (void *)0xC3B63EFA, (void *)0x00000000, (void *)0xC560CBC3, (void *)0x00000001,
    (void *)0xC3A42622, (void *)0x00000000, (void *)0xC5603EB0, (void *)0x00000001,
    (void *)0xC46BD8B4, (void *)0x00000000, (void *)0x42390D5D, (void *)0x00000001,
    (void *)0xC525B148, (void *)0x00000000, (void *)0xC452A5DE, (void *)0x00000001,
    (void *)0xC5111175, (void *)0x00000000, (void *)0xC5D49FAE, (void *)0x00000001,
    (void *)0xC393B2E5, (void *)0x00000000, (void *)0xC55F75E7, (void *)0x00000001,
    (void *)0xC46C1C66, (void *)0x00000000, (void *)0x429DE7BC, (void *)0x00000001,
    (void *)0xC52456C5, (void *)0x00000000, (void *)0xC448ECF6, (void *)0x00000001,
    (void *)0xC50CEA39, (void *)0x00000000, (void *)0xC5D4E142, (void *)0x00000001,
    (void *)0xC380EA4E, (void *)0x00000000, (void *)0xC55E5A8F, (void *)0x00000001,
    (void *)0xC46C6EEE, (void *)0x00000000, (void *)0x42E0C40B, (void *)0x00000001,
    (void *)0xC522E48F, (void *)0x00000000, (void *)0xC43DABF3, (void *)0x00000001,
    (void *)0xC50A95E7, (void *)0x00000000, (void *)0xC5D36F2B, (void *)0x00000001,
    (void *)0xC50EDAB4, (void *)0x00000000, (void *)0xC5D2FD6D, (void *)0x00000001,
    (void *)0xC46C5DCE, (void *)0x00000000, (void *)0x417A1C39, (void *)0x00000001,
    (void *)0xC52784DD, (void *)0x00000000, (void *)0xC45E4F85, (void *)0x00000001,
    (void *)0xC512CEFE, (void *)0x00000000, (void *)0xC5D60156, (void *)0x00000001,
    (void *)0xC50ED8E5, (void *)0x00000000, (void *)0xC5D606BA, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804050B4[116] = {
    (void *)0xC52DD0D1, (void *)0x00000000, (void *)0xC523DFBA, (void *)0x00000001,
    (void *)0x461AE732, (void *)0x00000000, (void *)0xC5D7DB21, (void *)0x00000001,
    (void *)0x45FB95D3, (void *)0x00000000, (void *)0xC4882A7F, (void *)0x00000001,
    (void *)0x46020DB0, (void *)0x00000000, (void *)0xC592F8EC, (void *)0x00000001,
    (void *)0x45FB939C, (void *)0x00000000, (void *)0xC48F0F3B, (void *)0x00000001,
    (void *)0xC52F444A, (void *)0x00000000, (void *)0xC521890A, (void *)0x00000001,
    (void *)0x460148B8, (void *)0x00000000, (void *)0xC5931EB6, (void *)0x00000001,
    (void *)0x45FBA33D, (void *)0x00000000, (void *)0xC4821821, (void *)0x00000001,
    (void *)0x45FB9AB6, (void *)0x00000000, (void *)0xC495467F, (void *)0x00000001,
    (void *)0x461A2FE1, (void *)0x00000000, (void *)0xC5D7E11F, (void *)0x00000001,
    (void *)0xC52C8B54, (void *)0x00000000, (void *)0xC526581D, (void *)0x00000001,
    (void *)0xC52AF873, (void *)0x00000000, (void *)0xC5291D1B, (void *)0x00000001,
    (void *)0xC5296083, (void *)0x00000000, (void *)0xC52B6EE5, (void *)0x00000001,
    (void *)0x46197243, (void *)0x00000000, (void *)0xC5D7F15A, (void *)0x00000001,
    (void *)0x4618BEDC, (void *)0x00000000, (void *)0xC5D7F34C, (void *)0x00000001,
    (void *)0x46182658, (void *)0x00000000, (void *)0xC5D7DB25, (void *)0x00000001,
    (void *)0xC557CF91, (void *)0x00000000, (void *)0xC28F366A, (void *)0x00000001,
    (void *)0xC557AB12, (void *)0x00000000, (void *)0xC169762B, (void *)0x00000001,
    (void *)0xC557AB12, (void *)0x00000000, (void *)0x42574E6B, (void *)0x00000001,
    (void *)0xC557AB12, (void *)0x00000000, (void *)0x42EFED84, (void *)0x00000001,
    (void *)0xC553F65A, (void *)0x00000000, (void *)0xC230F4EC, (void *)0x00000001,
    (void *)0xC553F65A, (void *)0x00000000, (void *)0x419CF0C3, (void *)0x00000001,
    (void *)0xC553F65A, (void *)0x00000000, (void *)0x42AB8280, (void *)0x00000001,
    (void *)0x45FBA33D, (void *)0x00000000, (void *)0xC477055B, (void *)0x00000001,
    (void *)0x4602D54B, (void *)0x00000000, (void *)0xC592B664, (void *)0x00000001,
    (void *)0x4603A7FD, (void *)0x00000000, (void *)0xC5928A0A, (void *)0x00000001,
    (void *)0x460490DB, (void *)0x00000000, (void *)0xC5923156, (void *)0x00000001,
    (void *)0x461B8FC4, (void *)0x00000000, (void *)0xC5D7DB21, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80405284[204] = {
    (void *)0xC5669C98, (void *)0x00000000, (void *)0xC66E4AB8, (void *)0x00000001,
    (void *)0xC56D4779, (void *)0x00000000, (void *)0xC66E9F7B, (void *)0x00000001,
    (void *)0xC43E481A, (void *)0x00000000, (void *)0xC5B93421, (void *)0x00000001,
    (void *)0xC4555ECC, (void *)0x00000000, (void *)0xC5B7EE6A, (void *)0x00000001,
    (void *)0xC56393EC, (void *)0x00000000, (void *)0xC66E2129, (void *)0x00000001,
    (void *)0xC569E3DF, (void *)0x00000000, (void *)0xC66E7652, (void *)0x00000001,
    (void *)0xC4334E8C, (void *)0x00000000, (void *)0xC5B9D0DF, (void *)0x00000001,
    (void *)0xC449E87E, (void *)0x00000000, (void *)0xC5B889A8, (void *)0x00000001,
    (void *)0xC52E46EE, (void *)0x00000000, (void *)0xC638A971, (void *)0x00000001,
    (void *)0xC5353D1F, (void *)0x00000000, (void *)0xC6373166, (void *)0x00000001,
    (void *)0xC4BB5DCB, (void *)0x00000000, (void *)0xC611B5C2, (void *)0x00000001,
    (void *)0xC4C88A04, (void *)0x00000000, (void *)0xC6115DA4, (void *)0x00000001,
    (void *)0xC530676D, (void *)0x00000000, (void *)0xC6383871, (void *)0x00000001,
    (void *)0xC532AAFA, (void *)0x00000000, (void *)0xC637BE52, (void *)0x00000001,
    (void *)0xC4C19FB6, (void *)0x00000000, (void *)0xC6119153, (void *)0x00000001,
    (void *)0xC4CFE958, (void *)0x00000000, (void *)0xC611279F, (void *)0x00000001,
    (void *)0xC455F583, (void *)0x00000000, (void *)0xC5B65EF8, (void *)0x00000001,
    (void *)0xC44B07F5, (void *)0x00000000, (void *)0xC5B700FE, (void *)0x00000001,
    (void *)0xC43F1ACC, (void *)0x00000000, (void *)0xC5B7BFA2, (void *)0x00000001,
    (void *)0xC43377D9, (void *)0x00000000, (void *)0xC5B85017, (void *)0x00000001,
    (void *)0xC4BF549C, (void *)0x00000000, (void *)0xC612320A, (void *)0x00000001,
    (void *)0xC4C5E45A, (void *)0x00000000, (void *)0xC6120C5B, (void *)0x00000001,
    (void *)0xC4CC993F, (void *)0x00000000, (void *)0xC611DF00, (void *)0x00000001,
    (void *)0xC4D37B64, (void *)0x00000000, (void *)0xC611BD28, (void *)0x00000001,
    (void *)0xC508F112, (void *)0x00000000, (void *)0xC693CED7, (void *)0x00000001,
    (void *)0xC5064B58, (void *)0x00000000, (void *)0xC6932E33, (void *)0x00000001,
    (void *)0xC50BC214, (void *)0x00000000, (void *)0xC694648F, (void *)0x00000001,
    (void *)0xC50798F2, (void *)0x00000000, (void *)0xC69384B8, (void *)0x00000001,
    (void *)0xC565A73B, (void *)0x00000000, (void *)0xC66D8DCD, (void *)0x00000001,
    (void *)0xC56C686F, (void *)0x00000000, (void *)0xC66DF033, (void *)0x00000001,
    (void *)0xC50C6021, (void *)0x00000000, (void *)0xC693D138, (void *)0x00000001,
    (void *)0xC50AC2A0, (void *)0x00000000, (void *)0xC6938294, (void *)0x00000001,
    (void *)0xC507BA8B, (void *)0x00000000, (void *)0xC692EBCD, (void *)0x00000001,
    (void *)0xC4839948, (void *)0x00000000, (void *)0xC410C329, (void *)0x00000001,
    (void *)0xC47BCD50, (void *)0x00000000, (void *)0xC4099FB5, (void *)0x00000001,
    (void *)0xC465FE11, (void *)0x00000000, (void *)0xC3F6A176, (void *)0x00000001,
    (void *)0xC568C26A, (void *)0x00000000, (void *)0xC66DB971, (void *)0x00000001,
    (void *)0xC56F9A4A, (void *)0x00000000, (void *)0xC66E0DC3, (void *)0x00000001,
    (void *)0xC50DE8E9, (void *)0x00000000, (void *)0xC6941785, (void *)0x00000001,
    (void *)0xC5095123, (void *)0x00000000, (void *)0xC6933CF6, (void *)0x00000001,
    (void *)0xC50A53B2, (void *)0x00000000, (void *)0xC6941BE1, (void *)0x00000001,
    (void *)0xC470AD13, (void *)0x00000000, (void *)0xC4031883, (void *)0x00000001,
    (void *)0xC45929A2, (void *)0x00000000, (void *)0xC3FF2357, (void *)0x00000001,
    (void *)0xC4640BE4, (void *)0x00000000, (void *)0xC407B336, (void *)0x00000001,
    (void *)0xC46FF5AC, (void *)0x00000000, (void *)0xC40F5FCD, (void *)0x00000001,
    (void *)0xC47B1C08, (void *)0x00000000, (void *)0xC4167034, (void *)0x00000001,
    (void *)0xC535D614, (void *)0x00000000, (void *)0xC637F49A, (void *)0x00000001,
    (void *)0xC5335046, (void *)0x00000000, (void *)0xC6387FD7, (void *)0x00000001,
    (void *)0xC530E771, (void *)0x00000000, (void *)0xC638FF7B, (void *)0x00000001,
    (void *)0xC52EB391, (void *)0x00000000, (void *)0xC6396EB8, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804055B4[216] = {
    (void *)0x435E4EED, (void *)0x00000000, (void *)0xC611BCE8, (void *)0x00000001,
    (void *)0xC2991805, (void *)0x00000000, (void *)0xC5BB0EAA, (void *)0x00000001,
    (void *)0xC32B705C, (void *)0x00000000, (void *)0xC5BCB40E, (void *)0x00000001,
    (void *)0x438BFFF6, (void *)0x00000000, (void *)0xC611BD48, (void *)0x00000001,
    (void *)0xC21B3591, (void *)0x00000000, (void *)0xC5BA63E1, (void *)0x00000001,
    (void *)0xC2F4EDAC, (void *)0x00000000, (void *)0xC5BBE331, (void *)0x00000001,
    (void *)0xC408C0A9, (void *)0x00000000, (void *)0xC644943D, (void *)0x00000001,
    (void *)0xC414F618, (void *)0x00000000, (void *)0xC644473D, (void *)0x00000001,
    (void *)0xC42A3DD1, (void *)0x00000000, (void *)0xC6446DF6, (void *)0x00000001,
    (void *)0x43967783, (void *)0x00000000, (void *)0xC6112E61, (void *)0x00000001,
    (void *)0x4341B042, (void *)0x00000000, (void *)0xC611341F, (void *)0x00000001,
    (void *)0xC4363356, (void *)0x00000000, (void *)0xC64435D7, (void *)0x00000001,
    (void *)0xC420D348, (void *)0x00000000, (void *)0xC644075C, (void *)0x00000001,
    (void *)0xC42C5F36, (void *)0x00000000, (void *)0xC643C529, (void *)0x00000001,
    (void *)0x43792F14, (void *)0x00000000, (void *)0xC6112E73, (void *)0x00000001,
    (void *)0x430FCE63, (void *)0x00000000, (void *)0xC6113172, (void *)0x00000001,
    (void *)0xC35918A7, (void *)0x00000000, (void *)0xC5BBE531, (void *)0x00000001,
    (void *)0xC32B45C3, (void *)0x00000000, (void *)0xC5BB1BEE, (void *)0x00000001,
    (void *)0xC2F6CD36, (void *)0x00000000, (void *)0xC5BA58A2, (void *)0x00000001,
    (void *)0xC2A31864, (void *)0x00000000, (void *)0xC5B999E3, (void *)0x00000001,
    (void *)0x4321D9E2, (void *)0x00000000, (void *)0xC611BC38, (void *)0x00000001,
    (void *)0xC5331A56, (void *)0x00000000, (void *)0xC60ED1BE, (void *)0x00000001,
    (void *)0xC41E2115, (void *)0x00000000, (void *)0xC644B0EC, (void *)0x00000001,
    (void *)0xC4114C5D, (void *)0x00000000, (void *)0xC644FCD7, (void *)0x00000001,
    (void *)0xC5513568, (void *)0x00000000, (void *)0xC66925CD, (void *)0x00000001,
    (void *)0xC53319EC, (void *)0x00000000, (void *)0xC60D43CC, (void *)0x00000001,
    (void *)0xC5314C08, (void *)0x00000000, (void *)0xC60E141D, (void *)0x00000001,
    (void *)0xC54F0137, (void *)0x00000000, (void *)0xC6689114, (void *)0x00000001,
    (void *)0xC5535191, (void *)0x00000000, (void *)0xC669CC5C, (void *)0x00000001,
    (void *)0xC5350764, (void *)0x00000000, (void *)0xC60E20A3, (void *)0x00000001,
    (void *)0xC5369BBE, (void *)0x00000000, (void *)0xC60D8361, (void *)0x00000001,
    (void *)0xC54D1550, (void *)0x00000000, (void *)0xC667E485, (void *)0x00000001,
    (void *)0xC54BC550, (void *)0x00000000, (void *)0xC668B79A, (void *)0x00000001,
    (void *)0xC54F5025, (void *)0x00000000, (void *)0xC669F2E1, (void *)0x00000001,
    (void *)0xC5CDCB71, (void *)0x00000000, (void *)0xC63A25F6, (void *)0x00000001,
    (void *)0xC5CBF93F, (void *)0x00000000, (void *)0xC63A3C85, (void *)0x00000001,
    (void *)0xC5C8A808, (void *)0x00000000, (void *)0xC63A5F8F, (void *)0x00000001,
    (void *)0x42102420, (void *)0x00000000, (void *)0xC38E9ED9, (void *)0x00000001,
    (void *)0x4302655A, (void *)0x00000000, (void *)0xC3AA47C8, (void *)0x00000001,
    (void *)0x432F0759, (void *)0x00000000, (void *)0xC3BA1B12, (void *)0x00000001,
    (void *)0xC54A1FA6, (void *)0x00000000, (void *)0xC6681248, (void *)0x00000001,
    (void *)0xC54D68C9, (void *)0x00000000, (void *)0xC669505C, (void *)0x00000001,
    (void *)0xC5C97081, (void *)0x00000000, (void *)0xC63AE648, (void *)0x00000001,
    (void *)0xC5CA54DB, (void *)0x00000000, (void *)0xC63A46D7, (void *)0x00000001,
    (void *)0xC5388435, (void *)0x00000000, (void *)0xC60CE5E0, (void *)0x00000001,
    (void *)0x42A00767, (void *)0x00000000, (void *)0xC39CC80A, (void *)0x00000001,
    (void *)0xC52F1E8B, (void *)0x00000000, (void *)0xC60ED997, (void *)0x00000001,
    (void *)0x41B61F6B, (void *)0x00000000, (void *)0xC3A7BD81, (void *)0x00000001,
    (void *)0x42963207, (void *)0x00000000, (void *)0xC3B6AC85, (void *)0x00000001,
    (void *)0x42F42042, (void *)0x00000000, (void *)0xC3C3E351, (void *)0x00000001,
    (void *)0xC5CB1E58, (void *)0x00000000, (void *)0xC63ADD3D, (void *)0x00000001,
    (void *)0xC5CCF808, (void *)0x00000000, (void *)0xC63AD6AE, (void *)0x00000001,
    (void *)0xC534BDD3, (void *)0x00000000, (void *)0xC60CB891, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80405914[124] = {
    (void *)0x44014B76, (void *)0x00000000, (void *)0xC5C52B1D, (void *)0x00000001,
    (void *)0x4408185F, (void *)0x00000000, (void *)0xC5C530C1, (void *)0x00000001,
    (void *)0x440FC672, (void *)0x00000000, (void *)0xC5C5302D, (void *)0x00000001,
    (void *)0x4416CE6B, (void *)0x00000000, (void *)0xC5C53BD3, (void *)0x00000001,
    (void *)0x441FAE77, (void *)0x00000000, (void *)0xC5C538EE, (void *)0x00000001,
    (void *)0x4427D2DB, (void *)0x00000000, (void *)0xC5C54402, (void *)0x00000001,
    (void *)0x458CDFC1, (void *)0x00000000, (void *)0xC5C83B2B, (void *)0x00000001,
    (void *)0x458DC99E, (void *)0x00000000, (void *)0xC5C8502D, (void *)0x00000001,
    (void *)0x458EDD27, (void *)0x00000000, (void *)0xC5C840EC, (void *)0x00000001,
    (void *)0x458FEE9A, (void *)0x00000000, (void *)0xC5C8549A, (void *)0x00000001,
    (void *)0x45911804, (void *)0x00000000, (void *)0xC5C85037, (void *)0x00000001,
    (void *)0x4592021B, (void *)0x00000000, (void *)0xC5C8470E, (void *)0x00000001,
    (void *)0x4404A55B, (void *)0x00000000, (void *)0xC5C804C9, (void *)0x00000001,
    (void *)0x440CED64, (void *)0x00000000, (void *)0xC5C80ADB, (void *)0x00000001,
    (void *)0x4414203B, (void *)0x00000000, (void *)0xC5C80E29, (void *)0x00000001,
    (void *)0x441BB39C, (void *)0x00000000, (void *)0xC5C802AE, (void *)0x00000001,
    (void *)0x4424A5D0, (void *)0x00000000, (void *)0xC5C7F66D, (void *)0x00000001,
    (void *)0x442DDA53, (void *)0x00000000, (void *)0xC5C7FF4A, (void *)0x00000001,
    (void *)0x44E99442, (void *)0x00000000, (void *)0xC46BBCAF, (void *)0x00000001,
    (void *)0x44EB437D, (void *)0x00000000, (void *)0xC46278C1, (void *)0x00000001,
    (void *)0x44ED00C5, (void *)0x00000000, (void *)0xC45888A9, (void *)0x00000001,
    (void *)0x44EE6148, (void *)0x00000000, (void *)0xC4505249, (void *)0x00000001,
    (void *)0x44EF77CF, (void *)0x00000000, (void *)0xC4487392, (void *)0x00000001,
    (void *)0x44F13452, (void *)0x00000000, (void *)0xC4413780, (void *)0x00000001,
    (void *)0x44E18408, (void *)0x00000000, (void *)0xC468128F, (void *)0x00000001,
    (void *)0x44E2EA66, (void *)0x00000000, (void *)0xC460D99A, (void *)0x00000001,
    (void *)0x44E4AD48, (void *)0x00000000, (void *)0xC4589B85, (void *)0x00000001,
    (void *)0x44E5B171, (void *)0x00000000, (void *)0xC450BF56, (void *)0x00000001,
    (void *)0x44E7727F, (void *)0x00000000, (void *)0xC447CAC9, (void *)0x00000001,
    (void *)0x44E914EE, (void *)0x00000000, (void *)0xC43F227D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80405B04[124] = {
    (void *)0x44014B76, (void *)0x00000000, (void *)0xC5C52B1D, (void *)0x00000001,
    (void *)0x4408185F, (void *)0x00000000, (void *)0xC5C530C1, (void *)0x00000001,
    (void *)0x440FC672, (void *)0x00000000, (void *)0xC5C5302D, (void *)0x00000001,
    (void *)0x4416CE6B, (void *)0x00000000, (void *)0xC5C53BD3, (void *)0x00000001,
    (void *)0x441FAE77, (void *)0x00000000, (void *)0xC5C538EE, (void *)0x00000001,
    (void *)0x4427D2DB, (void *)0x00000000, (void *)0xC5C54402, (void *)0x00000001,
    (void *)0x4518367F, (void *)0x00000000, (void *)0xC5B0A521, (void *)0x00000001,
    (void *)0x451A0A3D, (void *)0x00000000, (void *)0xC5B0BA23, (void *)0x00000001,
    (void *)0x451C3150, (void *)0x00000000, (void *)0xC5B0AAE1, (void *)0x00000001,
    (void *)0x451E5435, (void *)0x00000000, (void *)0xC5B0BE8D, (void *)0x00000001,
    (void *)0x4520A70A, (void *)0x00000000, (void *)0xC5B0BA2B, (void *)0x00000001,
    (void *)0x45227B37, (void *)0x00000000, (void *)0xC5B0B104, (void *)0x00000001,
    (void *)0x4404A55B, (void *)0x00000000, (void *)0xC5C804C9, (void *)0x00000001,
    (void *)0x440CED64, (void *)0x00000000, (void *)0xC5C80ADB, (void *)0x00000001,
    (void *)0x4414203B, (void *)0x00000000, (void *)0xC5C80E29, (void *)0x00000001,
    (void *)0x441BB39C, (void *)0x00000000, (void *)0xC5C802AE, (void *)0x00000001,
    (void *)0x4424A5D0, (void *)0x00000000, (void *)0xC5C7F66D, (void *)0x00000001,
    (void *)0x442DDA53, (void *)0x00000000, (void *)0xC5C7FF4A, (void *)0x00000001,
    (void *)0x453EF256, (void *)0x00000000, (void *)0xC4436309, (void *)0x00000001,
    (void *)0x453FC9F0, (void *)0x00000000, (void *)0xC43A1F1C, (void *)0x00000001,
    (void *)0x4540A893, (void *)0x00000000, (void *)0xC4302F04, (void *)0x00000001,
    (void *)0x454158D5, (void *)0x00000000, (void *)0xC427F8A2, (void *)0x00000001,
    (void *)0x4541E419, (void *)0x00000000, (void *)0xC42019ED, (void *)0x00000001,
    (void *)0x4542C25A, (void *)0x00000000, (void *)0xC418DDDB, (void *)0x00000001,
    (void *)0x453AEA35, (void *)0x00000000, (void *)0xC43FB8EA, (void *)0x00000001,
    (void *)0x453B9D64, (void *)0x00000000, (void *)0xC4387FF5, (void *)0x00000001,
    (void *)0x453C7ED5, (void *)0x00000000, (void *)0xC43041DE, (void *)0x00000001,
    (void *)0x453D00E9, (void *)0x00000000, (void *)0xC42865AF, (void *)0x00000001,
    (void *)0x453DE175, (void *)0x00000000, (void *)0xC41F7124, (void *)0x00000001,
    (void *)0x453EB2A8, (void *)0x00000000, (void *)0xC416C8D7, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80405CF4[104] = {
    (void *)0x44028C90, (void *)0x00000000, (void *)0xC5048683, (void *)0x00000001,
    (void *)0x43E75A54, (void *)0x00000000, (void *)0xC502D842, (void *)0x00000001,
    (void *)0x43CFE22D, (void *)0x00000000, (void *)0xC50159C3, (void *)0x00000001,
    (void *)0x43B6D3DA, (void *)0x00000000, (void *)0xC4FDA581, (void *)0x00000001,
    (void *)0x439DFC6A, (void *)0x00000000, (void *)0xC4F93560, (void *)0x00000001,
    (void *)0x4239CD1E, (void *)0x00000000, (void *)0x44C08AB8, (void *)0x00000001,
    (void *)0x42327712, (void *)0x00000000, (void *)0x44C79614, (void *)0x00000001,
    (void *)0x4232042B, (void *)0x00000000, (void *)0x44CEE89C, (void *)0x00000001,
    (void *)0x42308C10, (void *)0x00000000, (void *)0x44D57591, (void *)0x00000001,
    (void *)0x4387B405, (void *)0x00000000, (void *)0xC4F487AE, (void *)0x00000001,
    (void *)0x41678A87, (void *)0x00000000, (void *)0x44C074EE, (void *)0x00000001,
    (void *)0x4160462A, (void *)0x00000000, (void *)0x44C7A029, (void *)0x00000001,
    (void *)0x4174DAC4, (void *)0x00000000, (void *)0x44CF18FE, (void *)0x00000001,
    (void *)0x4167DD4F, (void *)0x00000000, (void *)0x44D5A277, (void *)0x00000001,
    (void *)0x436E6100, (void *)0x00000000, (void *)0xC4EEF9DB, (void *)0x00000001,
    (void *)0x44CA12FA, (void *)0x00000000, (void *)0xC4A5423D, (void *)0x00000001,
    (void *)0x44C97189, (void *)0x00000000, (void *)0xC49D974C, (void *)0x00000001,
    (void *)0x44C99062, (void *)0x00000000, (void *)0xC49541EC, (void *)0x00000001,
    (void *)0x44C960CD, (void *)0x00000000, (void *)0xC48C062D, (void *)0x00000001,
    (void *)0x44C9612F, (void *)0x00000000, (void *)0xC484DAA0, (void *)0x00000001,
    (void *)0x44C5F0D5, (void *)0x00000000, (void *)0xC4A61010, (void *)0x00000001,
    (void *)0x44C59B6D, (void *)0x00000000, (void *)0xC49E013F, (void *)0x00000001,
    (void *)0x44C5EF96, (void *)0x00000000, (void *)0xC4952E4E, (void *)0x00000001,
    (void *)0x44C5FE5E, (void *)0x00000000, (void *)0xC48C8CFE, (void *)0x00000001,
    (void *)0x44C5C408, (void *)0x00000000, (void *)0xC484F537, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80405E94[104] = {
    (void *)0x449A7344, (void *)0x00000000, (void *)0xC2502C10, (void *)0x00000001,
    (void *)0x4497362D, (void *)0x00000000, (void *)0x4105F264, (void *)0x00000001,
    (void *)0x44945971, (void *)0x00000000, (void *)0x428EFBA3, (void *)0x00000001,
    (void *)0x449379C3, (void *)0x00000000, (void *)0x430256DC, (void *)0x00000001,
    (void *)0x44958893, (void *)0x00000000, (void *)0xC277685B, (void *)0x00000001,
    (void *)0x42E43C9F, (void *)0x00000000, (void *)0xC56FBD8D, (void *)0x00000001,
    (void *)0x434E7EE0, (void *)0x00000000, (void *)0x4502FBF0, (void *)0x00000001,
    (void *)0x43CD3176, (void *)0x00000000, (void *)0x4509FDD3, (void *)0x00000001,
    (void *)0x448E6DC3, (void *)0x00000000, (void *)0x42F8E618, (void *)0x00000001,
    (void *)0x4492BCF6, (void *)0x00000000, (void *)0xC0FEFAF0, (void *)0x00000001,
    (void *)0x4316AC30, (void *)0x00000000, (void *)0xC572D035, (void *)0x00000001,
    (void *)0x42A91825, (void *)0x00000000, (void *)0xC56B58AC, (void *)0x00000001,
    (void *)0x4396636E, (void *)0x00000000, (void *)0x45072CD9, (void *)0x00000001,
    (void *)0x4401DB28, (void *)0x00000000, (void *)0x450B6ECD, (void *)0x00000001,
    (void *)0x448FB7E7, (void *)0x00000000, (void *)0x425B4361, (void *)0x00000001,
    (void *)0x450233A6, (void *)0x00000000, (void *)0xC57BF19E, (void *)0x00000001,
    (void *)0x450D1F81, (void *)0x00000000, (void *)0xC578CFAA, (void *)0x00000001,
    (void *)0x4348E20C, (void *)0x00000000, (void *)0xC575E371, (void *)0x00000001,
    (void *)0x45282477, (void *)0x00000000, (void *)0xC4F2366F, (void *)0x00000001,
    (void *)0x4527FF64, (void *)0x00000000, (void *)0xC4EA509C, (void *)0x00000001,
    (void *)0x44F914D5, (void *)0x00000000, (void *)0xC57CED89, (void *)0x00000001,
    (void *)0x45083B7D, (void *)0x00000000, (void *)0xC57A8C98, (void *)0x00000001,
    (void *)0x451151FC, (void *)0x00000000, (void *)0xC57741D7, (void *)0x00000001,
    (void *)0x45264E00, (void *)0x00000000, (void *)0xC4F29800, (void *)0x00000001,
    (void *)0x45261E31, (void *)0x00000000, (void *)0xC4EA6B33, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80406034[104] = {
    (void *)0x444EF59D, (void *)0x00000000, (void *)0x42523E8C, (void *)0x00000001,
    (void *)0x433811BE, (void *)0x00000000, (void *)0x44D2A4DD, (void *)0x00000001,
    (void *)0x43D38368, (void *)0x00000000, (void *)0x44DB0B75, (void *)0x00000001,
    (void *)0x444DCEF3, (void *)0x00000000, (void *)0xC36D46D6, (void *)0x00000001,
    (void *)0x444F76AE, (void *)0x00000000, (void *)0xC208C32A, (void *)0x00000001,
    (void *)0x4127BC21, (void *)0x00000000, (void *)0x446EE434, (void *)0x00000001,
    (void *)0x4134949A, (void *)0x00000000, (void *)0x447B6CEE, (void *)0x00000001,
    (void *)0x41249820, (void *)0x00000000, (void *)0x4484176D, (void *)0x00000001,
    (void *)0x411C05A5, (void *)0x00000000, (void *)0x4489A785, (void *)0x00000001,
    (void *)0x445E5807, (void *)0x00000000, (void *)0xC2B5B62E, (void *)0x00000001,
    (void *)0xC16A5D64, (void *)0x00000000, (void *)0x446F1415, (void *)0x00000001,
    (void *)0xC18353AE, (void *)0x00000000, (void *)0x447BBD81, (void *)0x00000001,
    (void *)0xC18A0270, (void *)0x00000000, (void *)0x44840D17, (void *)0x00000001,
    (void *)0xC18DB3B1, (void *)0x00000000, (void *)0x4489949C, (void *)0x00000001,
    (void *)0x445F2D5B, (void *)0x00000000, (void *)0xC1D373B1, (void *)0x00000001,
    (void *)0x42E0CC64, (void *)0x00000000, (void *)0x44CC607B, (void *)0x00000001,
    (void *)0x43A9D25E, (void *)0x00000000, (void *)0x44DA408B, (void *)0x00000001,
    (void *)0x4411C981, (void *)0x00000000, (void *)0x44D68DF4, (void *)0x00000001,
    (void *)0x444E4ACE, (void *)0x00000000, (void *)0xC2B416F7, (void *)0x00000001,
    (void *)0x445ED4AA, (void *)0x00000000, (void *)0xC322F77A, (void *)0x00000001,
    (void *)0x445FF1EC, (void *)0x00000000, (void *)0x4241532B, (void *)0x00000001,
    (void *)0x43845461, (void *)0x00000000, (void *)0x44D85DB2, (void *)0x00000001,
    (void *)0x43FE8DFA, (void *)0x00000000, (void *)0x44D9C266, (void *)0x00000001,
    (void *)0x444E0874, (void *)0x00000000, (void *)0xC31E180A, (void *)0x00000001,
    (void *)0x445FA2F5, (void *)0x00000000, (void *)0xC3718E6A, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804061D4[104] = {
    (void *)0xC50613B6, (void *)0x00000000, (void *)0xC4758BF6, (void *)0x00000001,
    (void *)0x44303AEB, (void *)0x00000000, (void *)0x43F0A38C, (void *)0x00000001,
    (void *)0x44233568, (void *)0x00000000, (void *)0x43E0FF7D, (void *)0x00000001,
    (void *)0xC50C121D, (void *)0x00000000, (void *)0xC5046902, (void *)0x00000001,
    (void *)0xC5050971, (void *)0x00000000, (void *)0xC480FA25, (void *)0x00000001,
    (void *)0xC58E719E, (void *)0x00000000, (void *)0xC51E21AE, (void *)0x00000001,
    (void *)0xC591C535, (void *)0x00000000, (void *)0xC5129B06, (void *)0x00000001,
    (void *)0xC5918917, (void *)0x00000000, (void *)0xC508FD50, (void *)0x00000001,
    (void *)0xC5909554, (void *)0x00000000, (void *)0xC5043154, (void *)0x00000001,
    (void *)0xC50B4CE9, (void *)0x00000000, (void *)0xC507B93F, (void *)0x00000001,
    (void *)0xC5902702, (void *)0x00000000, (void *)0xC51AA9E7, (void *)0x00000001,
    (void *)0xC5913CBE, (void *)0x00000000, (void *)0xC51717DB, (void *)0x00000001,
    (void *)0xC591DA7D, (void *)0x00000000, (void *)0xC50D6D91, (void *)0x00000001,
    (void *)0xC58F2F89, (void *)0x00000000, (void *)0xC50060B4, (void *)0x00000001,
    (void *)0xC500C1CB, (void *)0x00000000, (void *)0xC47B3BD7, (void *)0x00000001,
    (void *)0xC5035D71, (void *)0x00000000, (void *)0xC4785AD7, (void *)0x00000001,
    (void *)0x442B49F7, (void *)0x00000000, (void *)0x43D985F4, (void *)0x00000001,
    (void *)0x441D0FFE, (void *)0x00000000, (void *)0x43CCB1FF, (void *)0x00000001,
    (void *)0xC5064F9E, (void *)0x00000000, (void *)0xC5059873, (void *)0x00000001,
    (void *)0xC50F3C19, (void *)0x00000000, (void *)0xC508DDF8, (void *)0x00000001,
    (void *)0xC501D4A4, (void *)0x00000000, (void *)0xC46F02D7, (void *)0x00000001,
    (void *)0x442813C8, (void *)0x00000000, (void *)0x43F6EBCD, (void *)0x00000001,
    (void *)0x442382DB, (void *)0x00000000, (void *)0x43C4815F, (void *)0x00000001,
    (void *)0xC5079014, (void *)0x00000000, (void *)0xC5026DD7, (void *)0x00000001,
    (void *)0xC51051CB, (void *)0x00000000, (void *)0xC505AAB8, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80406374[104] = {
    (void *)0x447DB48B, (void *)0x00000000, (void *)0x45055487, (void *)0x00000001,
    (void *)0x447BC906, (void *)0x00000000, (void *)0x450131B2, (void *)0x00000001,
    (void *)0x44832214, (void *)0x00000000, (void *)0x43D7B080, (void *)0x00000001,
    (void *)0x44CA307B, (void *)0x00000000, (void *)0xC4AE1E4E, (void *)0x00000001,
    (void *)0xC3A8EEB8, (void *)0x00000000, (void *)0xC5014A21, (void *)0x00000001,
    (void *)0x44899AA8, (void *)0x00000000, (void *)0x45053025, (void *)0x00000001,
    (void *)0x4488E256, (void *)0x00000000, (void *)0x45013DA2, (void *)0x00000001,
    (void *)0x448E1D81, (void *)0x00000000, (void *)0x43D5C100, (void *)0x00000001,
    (void *)0x44CE9981, (void *)0x00000000, (void *)0xC4B2C506, (void *)0x00000001,
    (void *)0xC3940AA0, (void *)0x00000000, (void *)0xC4FAA062, (void *)0x00000001,
    (void *)0x4493B78D, (void *)0x00000000, (void *)0x45054BA6, (void *)0x00000001,
    (void *)0x44932548, (void *)0x00000000, (void *)0x4501D8FE, (void *)0x00000001,
    (void *)0x4497A266, (void *)0x00000000, (void *)0x43D57F5F, (void *)0x00000001,
    (void *)0x44CEC5CB, (void *)0x00000000, (void *)0xC4A8C117, (void *)0x00000001,
    (void *)0xC37F9958, (void *)0x00000000, (void *)0xC4F22C31, (void *)0x00000001,
    (void *)0xC48083C7, (void *)0x00000000, (void *)0x44F0E4E5, (void *)0x00000001,
    (void *)0xC48B1A7F, (void *)0x00000000, (void *)0x44D7F4E5, (void *)0x00000001,
    (void *)0x44A069DB, (void *)0x00000000, (void *)0x43D618EF, (void *)0x00000001,
    (void *)0x44D49842, (void *)0x00000000, (void *)0xC4ABA46A, (void *)0x00000001,
    (void *)0xC34A81CB, (void *)0x00000000, (void *)0xC4EE1F2B, (void *)0x00000001,
    (void *)0xC46C1F4C, (void *)0x00000000, (void *)0x44FA63A6, (void *)0x00000001,
    (void *)0xC4878179, (void *)0x00000000, (void *)0x44E5BE4E, (void *)0x00000001,
    (void *)0x44A850FE, (void *)0x00000000, (void *)0x43D58E11, (void *)0x00000001,
    (void *)0x44C7650E, (void *)0x00000000, (void *)0xC4090F57, (void *)0x00000001,
    (void *)0x44CE2800, (void *)0x00000000, (void *)0xC419DCE0, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80406514[104] = {
    (void *)0x45279D23, (void *)0x00000000, (void *)0x4525A487, (void *)0x00000001,
    (void *)0x4528F242, (void *)0x00000000, (void *)0x451A21B2, (void *)0x00000001,
    (void *)0x4526610A, (void *)0x00000000, (void *)0xC4B613DF, (void *)0x00000001,
    (void *)0x443060F6, (void *)0x00000000, (void *)0xC4ECDE4E, (void *)0x00000001,
    (void *)0x45280229, (void *)0x00000000, (void *)0x4432577B, (void *)0x00000001,
    (void *)0x451CFD54, (void *)0x00000000, (void *)0x45363025, (void *)0x00000001,
    (void *)0x4524E12B, (void *)0x00000000, (void *)0x452DEDA2, (void *)0x00000001,
    (void *)0x45281EC1, (void *)0x00000000, (void *)0xC49E0FBE, (void *)0x00000001,
    (void *)0x443E7302, (void *)0x00000000, (void *)0xC4F34506, (void *)0x00000001,
    (void *)0xC3940AA0, (void *)0x00000000, (void *)0xC4FAA062, (void *)0x00000001,
    (void *)0x45038BC7, (void *)0x00000000, (void *)0x4537BBA6, (void *)0x00000001,
    (void *)0x450FD2A4, (void *)0x00000000, (void *)0x453898FE, (void *)0x00000001,
    (void *)0x45287133, (void *)0x00000000, (void *)0xC487A029, (void *)0x00000001,
    (void *)0x4522A2E5, (void *)0x00000000, (void *)0xC576708B, (void *)0x00000001,
    (void *)0x4527C66A, (void *)0x00000000, (void *)0x444D679E, (void *)0x00000001,
    (void *)0xC48083C7, (void *)0x00000000, (void *)0x44F0E4E5, (void *)0x00000001,
    (void *)0x43A89604, (void *)0x00000000, (void *)0x450A3A73, (void *)0x00000001,
    (void *)0x452704EE, (void *)0x00000000, (void *)0xC461F388, (void *)0x00000001,
    (void *)0x45268C21, (void *)0x00000000, (void *)0xC5724235, (void *)0x00000001,
    (void *)0xC34A81CB, (void *)0x00000000, (void *)0xC4EE1F2B, (void *)0x00000001,
    (void *)0x43D14168, (void *)0x00000000, (void *)0x450EC1D3, (void *)0x00000001,
    (void *)0xC4878179, (void *)0x00000000, (void *)0x44E5BE4E, (void *)0x00000001,
    (void *)0x4525887F, (void *)0x00000000, (void *)0xC43A38F7, (void *)0x00000001,
    (void *)0x45216287, (void *)0x00000000, (void *)0xC53D23D7, (void *)0x00000001,
    (void *)0x45235400, (void *)0x00000000, (void *)0xC5429737, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804066B4[104] = {
    (void *)0xC574993F, (void *)0x00000000, (void *)0x4525CF8D, (void *)0x00000001,
    (void *)0xC5751025, (void *)0x00000000, (void *)0x45202639, (void *)0x00000001,
    (void *)0xC5BD73C5, (void *)0x00000000, (void *)0xC4A64C73, (void *)0x00000001,
    (void *)0xC5BCDFBE, (void *)0x00000000, (void *)0xC49F6558, (void *)0x00000001,
    (void *)0xC54A690A, (void *)0x00000000, (void *)0xC4F9ADD3, (void *)0x00000001,
    (void *)0xC572105E, (void *)0x00000000, (void *)0x4525F0DD, (void *)0x00000001,
    (void *)0xC5722127, (void *)0x00000000, (void *)0x451FE3BA, (void *)0x00000001,
    (void *)0xC5B9DAC1, (void *)0x00000000, (void *)0xC4A8987B, (void *)0x00000001,
    (void *)0xC5B9C33B, (void *)0x00000000, (void *)0xC4A2F127, (void *)0x00000001,
    (void *)0xC545C117, (void *)0x00000000, (void *)0xC4EBE604, (void *)0x00000001,
    (void *)0xC56A867F, (void *)0x00000000, (void *)0x45BAC6F0, (void *)0x00000001,
    (void *)0xC56CAC7F, (void *)0x00000000, (void *)0x45B70864, (void *)0x00000001,
    (void *)0xC5B699F8, (void *)0x00000000, (void *)0xC4AA160C, (void *)0x00000001,
    (void *)0xC5B6C081, (void *)0x00000000, (void *)0xC4A40862, (void *)0x00000001,
    (void *)0xC543986A, (void *)0x00000000, (void *)0xC4D73EC1, (void *)0x00000001,
    (void *)0xC5774E0C, (void *)0x00000000, (void *)0x45015CBC, (void *)0x00000001,
    (void *)0xC5771F6D, (void *)0x00000000, (void *)0x44F4EAE1, (void *)0x00000001,
    (void *)0xC574D95C, (void *)0x00000000, (void *)0x44B56189, (void *)0x00000001,
    (void *)0xC574F062, (void *)0x00000000, (void *)0x44AAB2D1, (void *)0x00000001,
    (void *)0xC544762D, (void *)0x00000000, (void *)0xC4C455D3, (void *)0x00000001,
    (void *)0xC5748B33, (void *)0x00000000, (void *)0x45016225, (void *)0x00000001,
    (void *)0xC574946A, (void *)0x00000000, (void *)0x44F54BD7, (void *)0x00000001,
    (void *)0xC571C466, (void *)0x00000000, (void *)0x44B5864E, (void *)0x00000001,
    (void *)0xC571D8B0, (void *)0x00000000, (void *)0x44AAA24E, (void *)0x00000001,
    (void *)0xC5495BA2, (void *)0x00000000, (void *)0xC4B15DAA, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80406854[104] = {
    (void *)0xC5B827D3, (void *)0x00000000, (void *)0xC166FEE5, (void *)0x00000001,
    (void *)0xC545E354, (void *)0x00000000, (void *)0x440549C1, (void *)0x00000001,
    (void *)0xC5AE3864, (void *)0x00000000, (void *)0x448A8614, (void *)0x00000001,
    (void *)0xC5AF617D, (void *)0x00000000, (void *)0x449B6010, (void *)0x00000001,
    (void *)0xC5A6E044, (void *)0x00000000, (void *)0x4531F55C, (void *)0x00000001,
    (void *)0xC5B76A48, (void *)0x00000000, (void *)0xC2F574F1, (void *)0x00000001,
    (void *)0xC5B5A01D, (void *)0x00000000, (void *)0x434775F7, (void *)0x00000001,
    (void *)0xC544E64A, (void *)0x00000000, (void *)0x443883E1, (void *)0x00000001,
    (void *)0xC5B0D18F, (void *)0x00000000, (void *)0x449F210E, (void *)0x00000001,
    (void *)0xC5A9E0C1, (void *)0x00000000, (void *)0x4529FEC9, (void *)0x00000001,
    (void *)0xC5B5B9D5, (void *)0x00000000, (void *)0xC3558903, (void *)0x00000001,
    (void *)0xC5B73B04, (void *)0x00000000, (void *)0x42EDF382, (void *)0x00000001,
    (void *)0xC543E1CF, (void *)0x00000000, (void *)0x441CD5B9, (void *)0x00000001,
    (void *)0xC5AF7DFC, (void *)0x00000000, (void *)0x4492CA35, (void *)0x00000001,
    (void *)0xC5AB1860, (void *)0x00000000, (void *)0x45207493, (void *)0x00000001,
    (void *)0xC5473AC1, (void *)0x00000000, (void *)0xC446F7AC, (void *)0x00000001,
    (void *)0xC5480A77, (void *)0x00000000, (void *)0xC42F63F6, (void *)0x00000001,
    (void *)0xC5496EC1, (void *)0x00000000, (void *)0xC41147DE, (void *)0x00000001,
    (void *)0xC5B11FB0, (void *)0x00000000, (void *)0x44914473, (void *)0x00000001,
    (void *)0xC5A9668D, (void *)0x00000000, (void *)0x4516D698, (void *)0x00000001,
    (void *)0xC54A5302, (void *)0x00000000, (void *)0xC4484F9C, (void *)0x00000001,
    (void *)0xC54A56B0, (void *)0x00000000, (void *)0xC42FC415, (void *)0x00000001,
    (void *)0xC54BAC4A, (void *)0x00000000, (void *)0xC41686B5, (void *)0x00000001,
    (void *)0xC5AF025A, (void *)0x00000000, (void *)0x44860646, (void *)0x00000001,
    (void *)0xC5A6BF0C, (void *)0x00000000, (void *)0x450EAFDF, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804069F4[104] = {
    (void *)0xC3252B5E, (void *)0x00000000, (void *)0xC5960814, (void *)0x00000001,
    (void *)0xC2D828CE, (void *)0x00000000, (void *)0xC5936E27, (void *)0x00000001,
    (void *)0xC2A5A27A, (void *)0x00000000, (void *)0xC590D310, (void *)0x00000001,
    (void *)0x43C270BE, (void *)0x00000000, (void *)0xC555F2F2, (void *)0x00000001,
    (void *)0x43AE6646, (void *)0x00000000, (void *)0xC5577D50, (void *)0x00000001,
    (void *)0xC30ED219, (void *)0x00000000, (void *)0xC596B400, (void *)0x00000001,
    (void *)0xC2A2A578, (void *)0x00000000, (void *)0xC593F417, (void *)0x00000001,
    (void *)0xC25AD510, (void *)0x00000000, (void *)0xC59118C1, (void *)0x00000001,
    (void *)0x43CC176D, (void *)0x00000000, (void *)0xC55895E7, (void *)0x00000001,
    (void *)0x43B88F2E, (void *)0x00000000, (void *)0xC559DE73, (void *)0x00000001,
    (void *)0x43D8485C, (void *)0x00000000, (void *)0xC5543775, (void *)0x00000001,
    (void *)0x43E3BC05, (void *)0x00000000, (void *)0xC556C7BE, (void *)0x00000001,
    (void *)0x43888319, (void *)0x00000000, (void *)0x44C5BF5C, (void *)0x00000001,
    (void *)0x440C25BE, (void *)0x00000000, (void *)0x44A8CAF2, (void *)0x00000001,
    (void *)0x43FB801D, (void *)0x00000000, (void *)0x44B1A656, (void *)0x00000001,
    (void *)0x43DB77C8, (void *)0x00000000, (void *)0x44B9AC52, (void *)0x00000001,
    (void *)0x43B7D13B, (void *)0x00000000, (void *)0x44C07F33, (void *)0x00000001,
    (void *)0x445D8861, (void *)0x00000000, (void *)0xC267E04C, (void *)0x00000001,
    (void *)0x4467482B, (void *)0x00000000, (void *)0xC3509DB2, (void *)0x00000001,
    (void *)0x44B76CDD, (void *)0x00000000, (void *)0xC494EA25, (void *)0x00000001,
    (void *)0x44B9C323, (void *)0x00000000, (void *)0xC49C908B, (void *)0x00000001,
    (void *)0x4461BB63, (void *)0x00000000, (void *)0xC3071C15, (void *)0x00000001,
    (void *)0x446D4EF0, (void *)0x00000000, (void *)0xC38303FE, (void *)0x00000001,
    (void *)0x44B2A07B, (void *)0x00000000, (void *)0xC4960F85, (void *)0x00000001,
    (void *)0x44B4CB23, (void *)0x00000000, (void *)0xC49DDC39, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80406B94[104] = {
    (void *)0xC3252B5E, (void *)0x00000000, (void *)0xC5960814, (void *)0x00000001,
    (void *)0xC2D828CE, (void *)0x00000000, (void *)0xC5936E27, (void *)0x00000001,
    (void *)0xC2A5A27A, (void *)0x00000000, (void *)0xC590D310, (void *)0x00000001,
    (void *)0x443A47F6, (void *)0x00000000, (void *)0xC54CB4EE, (void *)0x00000001,
    (void *)0x44218EA0, (void *)0x00000000, (void *)0xC54FB7B2, (void *)0x00000001,
    (void *)0xC30ED219, (void *)0x00000000, (void *)0xC596B400, (void *)0x00000001,
    (void *)0xC2A2A578, (void *)0x00000000, (void *)0xC593F417, (void *)0x00000001,
    (void *)0xC25AD510, (void *)0x00000000, (void *)0xC59118C1, (void *)0x00000001,
    (void *)0x43E97F91, (void *)0x00000000, (void *)0xC5553985, (void *)0x00000001,
    (void *)0x43BCC2A0, (void *)0x00000000, (void *)0xC5583042, (void *)0x00000001,
    (void *)0x44537C54, (void *)0x00000000, (void *)0xC549EC8F, (void *)0x00000001,
    (void *)0x440AA72B, (void *)0x00000000, (void *)0xC5527964, (void *)0x00000001,
    (void *)0x43888319, (void *)0x00000000, (void *)0x44C5BF5C, (void *)0x00000001,
    (void *)0x440C25BE, (void *)0x00000000, (void *)0x44A8CAF2, (void *)0x00000001,
    (void *)0x43FB801D, (void *)0x00000000, (void *)0x44B1A656, (void *)0x00000001,
    (void *)0x43DB77C8, (void *)0x00000000, (void *)0x44B9AC52, (void *)0x00000001,
    (void *)0x43B7D13B, (void *)0x00000000, (void *)0x44C07F33, (void *)0x00000001,
    (void *)0x44DDDC19, (void *)0x00000000, (void *)0xC3BA14F7, (void *)0x00000001,
    (void *)0x44EF9AA0, (void *)0x00000000, (void *)0xC40DCC40, (void *)0x00000001,
    (void *)0x45045D5C, (void *)0x00000000, (void *)0xC4551A1E, (void *)0x00000001,
    (void *)0x4532AAE1, (void *)0x00000000, (void *)0xC5145DE3, (void *)0x00000001,
    (void *)0x44E62312, (void *)0x00000000, (void *)0xC3EBD564, (void *)0x00000001,
    (void *)0x44F7B91F, (void *)0x00000000, (void *)0xC425D3A3, (void *)0x00000001,
    (void *)0x4500AB9E, (void *)0x00000000, (void *)0xC43B9422, (void *)0x00000001,
    (void *)0x4531344E, (void *)0x00000000, (void *)0xC516EDEC, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80406D34[104] = {
    (void *)0xC464E735, (void *)0x00000000, (void *)0xC59BFFF8, (void *)0x00000001,
    (void *)0xC5018BD7, (void *)0x00000000, (void *)0x423EA9DA, (void *)0x00000001,
    (void *)0xC5832750, (void *)0x00000000, (void *)0xC42616AB, (void *)0x00000001,
    (void *)0xC54935A6, (void *)0x00000000, (void *)0xC5C09F85, (void *)0x00000001,
    (void *)0xC3DF94CA, (void *)0x00000000, (void *)0xC593CA98, (void *)0x00000001,
    (void *)0xC44FAD56, (void *)0x00000000, (void *)0xC59A28DF, (void *)0x00000001,
    (void *)0xC43AB1B5, (void *)0x00000000, (void *)0xC598A01B, (void *)0x00000001,
    (void *)0xC4D04F44, (void *)0x00000000, (void *)0x42340120, (void *)0x00000001,
    (void *)0xC585B650, (void *)0x00000000, (void *)0xC3F68D2C, (void *)0x00000001,
    (void *)0xC54E3C2D, (void *)0x00000000, (void *)0xC5BF0A33, (void *)0x00000001,
    (void *)0xC3229D29, (void *)0x00000000, (void *)0xC2E8A880, (void *)0x00000001,
    (void *)0xC422A7F9, (void *)0x00000000, (void *)0xC597237B, (void *)0x00000001,
    (void *)0xC4B74323, (void *)0x00000000, (void *)0x423F649C, (void *)0x00000001,
    (void *)0xC585E466, (void *)0x00000000, (void *)0xC3C8AB09, (void *)0x00000001,
    (void *)0xC55503CB, (void *)0x00000000, (void *)0xC5BE939E, (void *)0x00000001,
    (void *)0xC3112A93, (void *)0x00000000, (void *)0xC2B0C791, (void *)0x00000001,
    (void *)0xC40B0457, (void *)0x00000000, (void *)0xC59580E5, (void *)0x00000001,
    (void *)0xC49F68DD, (void *)0x00000000, (void *)0x424DBE96, (void *)0x00000001,
    (void *)0xC58579A2, (void *)0x00000000, (void *)0xC393CDFE, (void *)0x00000001,
    (void *)0xC552AF79, (void *)0x00000000, (void *)0xC5BD2187, (void *)0x00000001,
    (void *)0xC54B4106, (void *)0x00000000, (void *)0xC5C21B00, (void *)0x00000001,
    (void *)0xC4EA3723, (void *)0x00000000, (void *)0x423FC546, (void *)0x00000001,
    (void *)0xC584BA6A, (void *)0x00000000, (void *)0xC4132DB9, (void *)0x00000001,
    (void *)0xC54FF9BA, (void *)0x00000000, (void *)0xC5C06BDB, (void *)0x00000001,
    (void *)0xC3B59910, (void *)0x00000000, (void *)0xC5921E6D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80406ED4[104] = {
    (void *)0xC583698F, (void *)0x00000000, (void *)0xC426CF3A, (void *)0x00000001,
    (void *)0xC56F46D1, (void *)0x00000000, (void *)0xC5A13E8F, (void *)0x00000001,
    (void *)0x46125E63, (void *)0x00000000, (void *)0xC5C3E668, (void *)0x00000001,
    (void *)0x45F39733, (void *)0x00000000, (void *)0xC56C702D, (void *)0x00000001,
    (void *)0x4607B61E, (void *)0x00000000, (void *)0xC4BBCBCF, (void *)0x00000001,
    (void *)0xC584C600, (void *)0x00000000, (void *)0xC4122799, (void *)0x00000001,
    (void *)0xC57210E9, (void *)0x00000000, (void *)0xC59F96D5, (void *)0x00000001,
    (void *)0x4613C061, (void *)0x00000000, (void *)0xC5C52F79, (void *)0x00000001,
    (void *)0x45F425DF, (void *)0x00000000, (void *)0xC568706F, (void *)0x00000001,
    (void *)0x4608666F, (void *)0x00000000, (void *)0xC4BC1B1B, (void *)0x00000001,
    (void *)0xC585BAAA, (void *)0x00000000, (void *)0xC3EE03E7, (void *)0x00000001,
    (void *)0xC56FA5CB, (void *)0x00000000, (void *)0xC59F8C64, (void *)0x00000001,
    (void *)0xC571986F, (void *)0x00000000, (void *)0xC5A15D8F, (void *)0x00000001,
    (void *)0x45F54B64, (void *)0x00000000, (void *)0xC56C331B, (void *)0x00000001,
    (void *)0x46079B92, (void *)0x00000000, (void *)0xC4B774EE, (void *)0x00000001,
    (void *)0xC585AA75, (void *)0x00000000, (void *)0xC3BAD495, (void *)0x00000001,
    (void *)0x45E58D12, (void *)0x00000000, (void *)0xC4E4FDFC, (void *)0x00000001,
    (void *)0x45E59F87, (void *)0x00000000, (void *)0xC4EC8A0C, (void *)0x00000001,
    (void *)0x460F3E82, (void *)0x00000000, (void *)0xC5C16702, (void *)0x00000001,
    (void *)0x460848BD, (void *)0x00000000, (void *)0xC4B7ED1F, (void *)0x00000001,
    (void *)0xC584ED5C, (void *)0x00000000, (void *)0xC381B396, (void *)0x00000001,
    (void *)0x45E6F112, (void *)0x00000000, (void *)0xC4E4B20C, (void *)0x00000001,
    (void *)0x45E704CD, (void *)0x00000000, (void *)0xC4EC94C5, (void *)0x00000001,
    (void *)0x4610C42A, (void *)0x00000000, (void *)0xC5C2E91B, (void *)0x00000001,
    (void *)0x45F28EBA, (void *)0x00000000, (void *)0xC5691D1B, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80407074[104] = {
    (void *)0xC56481BE, (void *)0x00000000, (void *)0xC647BF48, (void *)0x00000001,
    (void *)0xC4DF81BA, (void *)0x00000000, (void *)0xC6205285, (void *)0x00000001,
    (void *)0xC50743F8, (void *)0x00000000, (void *)0xC62AC41F, (void *)0x00000001,
    (void *)0xC49AE558, (void *)0x00000000, (void *)0xC5DF9DE1, (void *)0x00000001,
    (void *)0xC499E0C5, (void *)0x00000000, (void *)0xC5DE00A2, (void *)0x00000001,
    (void *)0xC56925F8, (void *)0x00000000, (void *)0xC649C3CD, (void *)0x00000001,
    (void *)0xC4DDE4A4, (void *)0x00000000, (void *)0xC61FC4D7, (void *)0x00000001,
    (void *)0xC5057B33, (void *)0x00000000, (void *)0xC62A47CD, (void *)0x00000001,
    (void *)0xC49BD53F, (void *)0x00000000, (void *)0xC5E0FDFE, (void *)0x00000001,
    (void *)0xC49CD410, (void *)0x00000000, (void *)0xC5E297D5, (void *)0x00000001,
    (void *)0xC5612056, (void *)0x00000000, (void *)0xC646999A, (void *)0x00000001,
    (void *)0xC54EFED1, (void *)0x00000000, (void *)0xC6869FF1, (void *)0x00000001,
    (void *)0xC54E5F12, (void *)0x00000000, (void *)0xC687051A, (void *)0x00000001,
    (void *)0xC54DB579, (void *)0x00000000, (void *)0xC687698F, (void *)0x00000001,
    (void *)0xC48D727F, (void *)0x00000000, (void *)0xC69E65D2, (void *)0x00000001,
    (void *)0xC5510AA4, (void *)0x00000000, (void *)0xC68586F6, (void *)0x00000001,
    (void *)0xC5503B44, (void *)0x00000000, (void *)0xC685F0A9, (void *)0x00000001,
    (void *)0xC54F9487, (void *)0x00000000, (void *)0xC68651E6, (void *)0x00000001,
    (void *)0xC48D9137, (void *)0x00000000, (void *)0xC69F3EB8, (void *)0x00000001,
    (void *)0xC48D43AE, (void *)0x00000000, (void *)0xC69EDF43, (void *)0x00000001,
    (void *)0xC48D6CDD, (void *)0x00000000, (void *)0xC69DFDA9, (void *)0x00000001,
    (void *)0xC48D3591, (void *)0x00000000, (void *)0xC69FB82E, (void *)0x00000001,
    (void *)0xC566151B, (void *)0x00000000, (void *)0xC6487900, (void *)0x00000001,
    (void *)0xC5679BF0, (void *)0x00000000, (void *)0xC64927EC, (void *)0x00000001,
    (void *)0xC562B419, (void *)0x00000000, (void *)0xC6472FE1, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80407214[104] = {
    (void *)0xC5740B3B, (void *)0x00000000, (void *)0xC661570A, (void *)0x00000001,
    (void *)0xC56F58EE, (void *)0x00000000, (void *)0xC66252B8, (void *)0x00000001,
    (void *)0x4325DC71, (void *)0x00000000, (void *)0xC61B6E0F, (void *)0x00000001,
    (void *)0x4322CBCD, (void *)0x00000000, (void *)0xC61C41AE, (void *)0x00000001,
    (void *)0x431CCE6A, (void *)0x00000000, (void *)0xC61CEBB8, (void *)0x00000001,
    (void *)0xC571979A, (void *)0x00000000, (void *)0xC661DE33, (void *)0x00000001,
    (void *)0xC56C5979, (void *)0x00000000, (void *)0xC662C052, (void *)0x00000001,
    (void *)0x432A31E5, (void *)0x00000000, (void *)0xC618F257, (void *)0x00000001,
    (void *)0x4329DF76, (void *)0x00000000, (void *)0xC619D705, (void *)0x00000001,
    (void *)0x4328748F, (void *)0x00000000, (void *)0xC61A9734, (void *)0x00000001,
    (void *)0xC5B3E20A, (void *)0x00000000, (void *)0xC629D429, (void *)0x00000001,
    (void *)0xC5B68421, (void *)0x00000000, (void *)0xC62AEA8F, (void *)0x00000001,
    (void *)0xC5BCF53B, (void *)0x00000000, (void *)0xC64A0314, (void *)0x00000001,
    (void *)0xC5B7C28D, (void *)0x00000000, (void *)0xC62B6C71, (void *)0x00000001,
    (void *)0xC5B55D42, (void *)0x00000000, (void *)0xC62A33E1, (void *)0x00000001,
    (void *)0xC50ACBAA, (void *)0x00000000, (void *)0xC5C1583B, (void *)0x00000001,
    (void *)0xC5089FC3, (void *)0x00000000, (void *)0xC5C2C2F8, (void *)0x00000001,
    (void *)0xC50633AA, (void *)0x00000000, (void *)0xC5C427B8, (void *)0x00000001,
    (void *)0xC502CB9E, (void *)0x00000000, (void *)0xC5C67FAA, (void *)0x00000001,
    (void *)0xC5046266, (void *)0x00000000, (void *)0xC5C57968, (void *)0x00000001,
    (void *)0xC5BBA1E5, (void *)0x00000000, (void *)0xC64AC75C, (void *)0x00000001,
    (void *)0xC5BA01D1, (void *)0x00000000, (void *)0xC64B9A85, (void *)0x00000001,
    (void *)0xC5B83900, (void *)0x00000000, (void *)0xC64C799A, (void *)0x00000001,
    (void *)0xC5C06B7B, (void *)0x00000000, (void *)0xC647CC33, (void *)0x00000001,
    (void *)0xC5BEE462, (void *)0x00000000, (void *)0xC648F99A, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804073B4[104] = {
    (void *)0x458F7ACF, (void *)0x00000000, (void *)0xC5CB1252, (void *)0x00000001,
    (void *)0x459026C9, (void *)0x00000000, (void *)0xC5CD0B14, (void *)0x00000001,
    (void *)0x458F5EFA, (void *)0x00000000, (void *)0xC5CCF2C9, (void *)0x00000001,
    (void *)0x458FB296, (void *)0x00000000, (void *)0xC5CEA564, (void *)0x00000001,
    (void *)0x44465A82, (void *)0x00000000, (void *)0xC5E27D1B, (void *)0x00000001,
    (void *)0x458F17FC, (void *)0x00000000, (void *)0xC5CE996A, (void *)0x00000001,
    (void *)0x4591A842, (void *)0x00000000, (void *)0xC510A404, (void *)0x00000001,
    (void *)0x4591A0F0, (void *)0x00000000, (void *)0xC513A71F, (void *)0x00000001,
    (void *)0x45903E00, (void *)0x00000000, (void *)0xC5CB1B44, (void *)0x00000001,
    (void *)0x444F4B0E, (void *)0x00000000, (void *)0xC5E480D1, (void *)0x00000001,
    (void *)0x43FF59C7, (void *)0x00000000, (void *)0xC4F660EE, (void *)0x00000001,
    (void *)0x4590EE62, (void *)0x00000000, (void *)0xC510E4E1, (void *)0x00000001,
    (void *)0x4590F0F2, (void *)0x00000000, (void *)0xC5134596, (void *)0x00000001,
    (void *)0x4590E45C, (void *)0x00000000, (void *)0xC5160EB4, (void *)0x00000001,
    (void *)0x445D657F, (void *)0x00000000, (void *)0xC5E6676F, (void *)0x00000001,
    (void *)0x4405BD52, (void *)0x00000000, (void *)0xC4F646A0, (void *)0x00000001,
    (void *)0x43FF4838, (void *)0x00000000, (void *)0xC4EC478D, (void *)0x00000001,
    (void *)0x43FFF2D1, (void *)0x00000000, (void *)0xC4F1C246, (void *)0x00000001,
    (void *)0x4405BF3A, (void *)0x00000000, (void *)0xC4FBBC00, (void *)0x00000001,
    (void *)0x446D7408, (void *)0x00000000, (void *)0xC5E86539, (void *)0x00000001,
    (void *)0x43FF0C5D, (void *)0x00000000, (void *)0xC4FBD150, (void *)0x00000001,
    (void *)0x4405C13B, (void *)0x00000000, (void *)0xC4EC4042, (void *)0x00000001,
    (void *)0x4405BCEF, (void *)0x00000000, (void *)0xC4F1BFF8, (void *)0x00000001,
    (void *)0x4591A883, (void *)0x00000000, (void *)0xC51633CB, (void *)0x00000001,
    (void *)0x447E4083, (void *)0x00000000, (void *)0xC5E9FC33, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80407554[104] = {
    (void *)0x443EE3C7, (void *)0x00000000, (void *)0xC5E03C8B, (void *)0x00000001,
    (void *)0x4438B30E, (void *)0x00000000, (void *)0xC5DE7508, (void *)0x00000001,
    (void *)0x44453316, (void *)0x00000000, (void *)0xC5E1EDEE, (void *)0x00000001,
    (void *)0x444CC75F, (void *)0x00000000, (void *)0xC5E35C8D, (void *)0x00000001,
    (void *)0x44552C02, (void *)0x00000000, (void *)0xC5E49ED3, (void *)0x00000001,
    (void *)0x445D7211, (void *)0x00000000, (void *)0xC5E60D71, (void *)0x00000001,
    (void *)0x451E0EE5, (void *)0x00000000, (void *)0xC5D8E78F, (void *)0x00000001,
    (void *)0x451DA5F0, (void *)0x00000000, (void *)0xC5DAE08B, (void *)0x00000001,
    (void *)0x458EA729, (void *)0x00000000, (void *)0xC4F9211F, (void *)0x00000001,
    (void *)0x451A86AC, (void *)0x00000000, (void *)0xC5DACFC7, (void *)0x00000001,
    (void *)0x458E1BD7, (void *)0x00000000, (void *)0xC501FA29, (void *)0x00000001,
    (void *)0x451ADE56, (void *)0x00000000, (void *)0xC5D8E29C, (void *)0x00000001,
    (void *)0x458EA8AC, (void *)0x00000000, (void *)0xC4E0D493, (void *)0x00000001,
    (void *)0x43CDE439, (void *)0x00000000, (void *)0xC40C84CE, (void *)0x00000001,
    (void *)0x43F2C210, (void *)0x00000000, (void *)0xC3F84E9B, (void *)0x00000001,
    (void *)0x45335B9A, (void *)0x00000000, (void *)0xC59527C3, (void *)0x00000001,
    (void *)0x453512A0, (void *)0x00000000, (void *)0xC5906139, (void *)0x00000001,
    (void *)0x4539BE29, (void *)0x00000000, (void *)0xC587144C, (void *)0x00000001,
    (void *)0x45375E7B, (void *)0x00000000, (void *)0xC58B80D7, (void *)0x00000001,
    (void *)0x453B8E46, (void *)0x00000000, (void *)0xC582DCD9, (void *)0x00000001,
    (void *)0x45409B64, (void *)0x00000000, (void *)0xC574CB91, (void *)0x00000001,
    (void *)0x454382BC, (void *)0x00000000, (void *)0xC56CBD50, (void *)0x00000001,
    (void *)0x453DAD7D, (void *)0x00000000, (void *)0xC57D8C4A, (void *)0x00000001,
    (void *)0x43B2E436, (void *)0x00000000, (void *)0xC41E9817, (void *)0x00000001,
    (void *)0x458EDA48, (void *)0x00000000, (void *)0xC4EEAC10, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804076F4[104] = {
    (void *)0x44028C90, (void *)0x00000000, (void *)0xC5048683, (void *)0x00000001,
    (void *)0x43E75A54, (void *)0x00000000, (void *)0xC502D842, (void *)0x00000001,
    (void *)0x43CFE22D, (void *)0x00000000, (void *)0xC50159C3, (void *)0x00000001,
    (void *)0x43B6D3DA, (void *)0x00000000, (void *)0xC4FDA581, (void *)0x00000001,
    (void *)0x439DFC6A, (void *)0x00000000, (void *)0xC4F93560, (void *)0x00000001,
    (void *)0x4239CD1E, (void *)0x00000000, (void *)0x44C08AB8, (void *)0x00000001,
    (void *)0x42327712, (void *)0x00000000, (void *)0x44C79614, (void *)0x00000001,
    (void *)0x4232042B, (void *)0x00000000, (void *)0x44CEE89C, (void *)0x00000001,
    (void *)0x42308C10, (void *)0x00000000, (void *)0x44D57591, (void *)0x00000001,
    (void *)0x4387B405, (void *)0x00000000, (void *)0xC4F487AE, (void *)0x00000001,
    (void *)0x41678A87, (void *)0x00000000, (void *)0x44C074EE, (void *)0x00000001,
    (void *)0x4160462A, (void *)0x00000000, (void *)0x44C7A029, (void *)0x00000001,
    (void *)0x4174DAC4, (void *)0x00000000, (void *)0x44CF18FE, (void *)0x00000001,
    (void *)0x4167DD4F, (void *)0x00000000, (void *)0x44D5A277, (void *)0x00000001,
    (void *)0x436E6100, (void *)0x00000000, (void *)0xC4EEF9DB, (void *)0x00000001,
    (void *)0x44CA12FA, (void *)0x00000000, (void *)0xC4A5423D, (void *)0x00000001,
    (void *)0x44C97189, (void *)0x00000000, (void *)0xC49D974C, (void *)0x00000001,
    (void *)0x44C99062, (void *)0x00000000, (void *)0xC49541EC, (void *)0x00000001,
    (void *)0x44C960CD, (void *)0x00000000, (void *)0xC48C062D, (void *)0x00000001,
    (void *)0x44C9612F, (void *)0x00000000, (void *)0xC484DAA0, (void *)0x00000001,
    (void *)0x44C5F0D5, (void *)0x00000000, (void *)0xC4A61010, (void *)0x00000001,
    (void *)0x44C59B6D, (void *)0x00000000, (void *)0xC49E013F, (void *)0x00000001,
    (void *)0x44C5EF96, (void *)0x00000000, (void *)0xC4952E4E, (void *)0x00000001,
    (void *)0x44C5FE5E, (void *)0x00000000, (void *)0xC48C8CFE, (void *)0x00000001,
    (void *)0x44C5C408, (void *)0x00000000, (void *)0xC484F537, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80407894[104] = {
    (void *)0x449A7344, (void *)0x00000000, (void *)0xC2502C10, (void *)0x00000001,
    (void *)0x4497362D, (void *)0x00000000, (void *)0x4105F264, (void *)0x00000001,
    (void *)0x44945971, (void *)0x00000000, (void *)0x428EFBA3, (void *)0x00000001,
    (void *)0x449379C3, (void *)0x00000000, (void *)0x430256DC, (void *)0x00000001,
    (void *)0x44958893, (void *)0x00000000, (void *)0xC277685B, (void *)0x00000001,
    (void *)0x42E43C9F, (void *)0x00000000, (void *)0xC56FBD8D, (void *)0x00000001,
    (void *)0x434E7EE0, (void *)0x00000000, (void *)0x4502FBF0, (void *)0x00000001,
    (void *)0x43CD3176, (void *)0x00000000, (void *)0x4509FDD3, (void *)0x00000001,
    (void *)0x448E6DC3, (void *)0x00000000, (void *)0x42F8E618, (void *)0x00000001,
    (void *)0x4492BCF6, (void *)0x00000000, (void *)0xC0FEFAF0, (void *)0x00000001,
    (void *)0x4316AC30, (void *)0x00000000, (void *)0xC572D035, (void *)0x00000001,
    (void *)0x42A91825, (void *)0x00000000, (void *)0xC56B58AC, (void *)0x00000001,
    (void *)0x4396636E, (void *)0x00000000, (void *)0x45072CD9, (void *)0x00000001,
    (void *)0x4401DB28, (void *)0x00000000, (void *)0x450B6ECD, (void *)0x00000001,
    (void *)0x448FB7E7, (void *)0x00000000, (void *)0x425B4361, (void *)0x00000001,
    (void *)0x450233A6, (void *)0x00000000, (void *)0xC57BF19E, (void *)0x00000001,
    (void *)0x450D1F81, (void *)0x00000000, (void *)0xC578CFAA, (void *)0x00000001,
    (void *)0x4348E20C, (void *)0x00000000, (void *)0xC575E371, (void *)0x00000001,
    (void *)0x45282477, (void *)0x00000000, (void *)0xC4F2366F, (void *)0x00000001,
    (void *)0x4527FF64, (void *)0x00000000, (void *)0xC4EA509C, (void *)0x00000001,
    (void *)0x44F914D5, (void *)0x00000000, (void *)0xC57CED89, (void *)0x00000001,
    (void *)0x45083B7D, (void *)0x00000000, (void *)0xC57A8C98, (void *)0x00000001,
    (void *)0x451151FC, (void *)0x00000000, (void *)0xC57741D7, (void *)0x00000001,
    (void *)0x45264E00, (void *)0x00000000, (void *)0xC4F29800, (void *)0x00000001,
    (void *)0x45261E31, (void *)0x00000000, (void *)0xC4EA6B33, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80407A34[104] = {
    (void *)0x444EF59D, (void *)0x00000000, (void *)0x42523E8C, (void *)0x00000001,
    (void *)0x433811BE, (void *)0x00000000, (void *)0x44D2A4DD, (void *)0x00000001,
    (void *)0x43D38368, (void *)0x00000000, (void *)0x44DB0B75, (void *)0x00000001,
    (void *)0x444DCEF3, (void *)0x00000000, (void *)0xC36D46D6, (void *)0x00000001,
    (void *)0x444F76AE, (void *)0x00000000, (void *)0xC208C32A, (void *)0x00000001,
    (void *)0x4127BC21, (void *)0x00000000, (void *)0x446EE434, (void *)0x00000001,
    (void *)0x4134949A, (void *)0x00000000, (void *)0x447B6CEE, (void *)0x00000001,
    (void *)0x41249820, (void *)0x00000000, (void *)0x4484176D, (void *)0x00000001,
    (void *)0x411C05A5, (void *)0x00000000, (void *)0x4489A785, (void *)0x00000001,
    (void *)0x445E5807, (void *)0x00000000, (void *)0xC2B5B62E, (void *)0x00000001,
    (void *)0xC16A5D64, (void *)0x00000000, (void *)0x446F1415, (void *)0x00000001,
    (void *)0xC18353AE, (void *)0x00000000, (void *)0x447BBD81, (void *)0x00000001,
    (void *)0xC18A0270, (void *)0x00000000, (void *)0x44840D17, (void *)0x00000001,
    (void *)0xC18DB3B1, (void *)0x00000000, (void *)0x4489949C, (void *)0x00000001,
    (void *)0x445F2D5B, (void *)0x00000000, (void *)0xC1D373B1, (void *)0x00000001,
    (void *)0x42E0CC64, (void *)0x00000000, (void *)0x44CC607B, (void *)0x00000001,
    (void *)0x43A9D25E, (void *)0x00000000, (void *)0x44DA408B, (void *)0x00000001,
    (void *)0x4411C981, (void *)0x00000000, (void *)0x44D68DF4, (void *)0x00000001,
    (void *)0x444E4ACE, (void *)0x00000000, (void *)0xC2B416F7, (void *)0x00000001,
    (void *)0x445ED4AA, (void *)0x00000000, (void *)0xC322F77A, (void *)0x00000001,
    (void *)0x445FF1EC, (void *)0x00000000, (void *)0x4241532B, (void *)0x00000001,
    (void *)0x43845461, (void *)0x00000000, (void *)0x44D85DB2, (void *)0x00000001,
    (void *)0x43FE8DFA, (void *)0x00000000, (void *)0x44D9C266, (void *)0x00000001,
    (void *)0x444E0874, (void *)0x00000000, (void *)0xC31E180A, (void *)0x00000001,
    (void *)0x445FA2F5, (void *)0x00000000, (void *)0xC3718E6A, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80407BD4[104] = {
    (void *)0xC50613B6, (void *)0x00000000, (void *)0xC4758BF6, (void *)0x00000001,
    (void *)0x44303AEB, (void *)0x00000000, (void *)0x43F0A38C, (void *)0x00000001,
    (void *)0x44233568, (void *)0x00000000, (void *)0x43E0FF7D, (void *)0x00000001,
    (void *)0xC50C121D, (void *)0x00000000, (void *)0xC5046902, (void *)0x00000001,
    (void *)0xC5050971, (void *)0x00000000, (void *)0xC480FA25, (void *)0x00000001,
    (void *)0xC58E719E, (void *)0x00000000, (void *)0xC51E21AE, (void *)0x00000001,
    (void *)0xC591C535, (void *)0x00000000, (void *)0xC5129B06, (void *)0x00000001,
    (void *)0xC5918917, (void *)0x00000000, (void *)0xC508FD50, (void *)0x00000001,
    (void *)0xC5909554, (void *)0x00000000, (void *)0xC5043154, (void *)0x00000001,
    (void *)0xC50B4CE9, (void *)0x00000000, (void *)0xC507B93F, (void *)0x00000001,
    (void *)0xC5902702, (void *)0x00000000, (void *)0xC51AA9E7, (void *)0x00000001,
    (void *)0xC5913CBE, (void *)0x00000000, (void *)0xC51717DB, (void *)0x00000001,
    (void *)0xC591DA7D, (void *)0x00000000, (void *)0xC50D6D91, (void *)0x00000001,
    (void *)0xC58F2F89, (void *)0x00000000, (void *)0xC50060B4, (void *)0x00000001,
    (void *)0xC500C1CB, (void *)0x00000000, (void *)0xC47B3BD7, (void *)0x00000001,
    (void *)0xC5035D71, (void *)0x00000000, (void *)0xC4785AD7, (void *)0x00000001,
    (void *)0x442B49F7, (void *)0x00000000, (void *)0x43D985F4, (void *)0x00000001,
    (void *)0x441D0FFE, (void *)0x00000000, (void *)0x43CCB1FF, (void *)0x00000001,
    (void *)0xC5064F9E, (void *)0x00000000, (void *)0xC5059873, (void *)0x00000001,
    (void *)0xC50F3C19, (void *)0x00000000, (void *)0xC508DDF8, (void *)0x00000001,
    (void *)0xC501D4A4, (void *)0x00000000, (void *)0xC46F02D7, (void *)0x00000001,
    (void *)0x442813C8, (void *)0x00000000, (void *)0x43F6EBCD, (void *)0x00000001,
    (void *)0x442382DB, (void *)0x00000000, (void *)0x43C4815F, (void *)0x00000001,
    (void *)0xC5079014, (void *)0x00000000, (void *)0xC5026DD7, (void *)0x00000001,
    (void *)0xC51051CB, (void *)0x00000000, (void *)0xC505AAB8, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80407D74[104] = {
    (void *)0x447DB48B, (void *)0x00000000, (void *)0x45055487, (void *)0x00000001,
    (void *)0x447BC906, (void *)0x00000000, (void *)0x450131B2, (void *)0x00000001,
    (void *)0x44832214, (void *)0x00000000, (void *)0x43D7B080, (void *)0x00000001,
    (void *)0x44CA307B, (void *)0x00000000, (void *)0xC4AE1E4E, (void *)0x00000001,
    (void *)0xC3A8EEB8, (void *)0x00000000, (void *)0xC5014A21, (void *)0x00000001,
    (void *)0x44899AA8, (void *)0x00000000, (void *)0x45053025, (void *)0x00000001,
    (void *)0x4488E256, (void *)0x00000000, (void *)0x45013DA2, (void *)0x00000001,
    (void *)0x448E1D81, (void *)0x00000000, (void *)0x43D5C100, (void *)0x00000001,
    (void *)0x44CE9981, (void *)0x00000000, (void *)0xC4B2C506, (void *)0x00000001,
    (void *)0xC3940AA0, (void *)0x00000000, (void *)0xC4FAA062, (void *)0x00000001,
    (void *)0x4493B78D, (void *)0x00000000, (void *)0x45054BA6, (void *)0x00000001,
    (void *)0x44932548, (void *)0x00000000, (void *)0x4501D8FE, (void *)0x00000001,
    (void *)0x4497A266, (void *)0x00000000, (void *)0x43D57F5F, (void *)0x00000001,
    (void *)0x44CEC5CB, (void *)0x00000000, (void *)0xC4A8C117, (void *)0x00000001,
    (void *)0xC37F9958, (void *)0x00000000, (void *)0xC4F22C31, (void *)0x00000001,
    (void *)0xC48083C7, (void *)0x00000000, (void *)0x44F0E4E5, (void *)0x00000001,
    (void *)0xC48B1A7F, (void *)0x00000000, (void *)0x44D7F4E5, (void *)0x00000001,
    (void *)0x44A069DB, (void *)0x00000000, (void *)0x43D618EF, (void *)0x00000001,
    (void *)0x44D49842, (void *)0x00000000, (void *)0xC4ABA46A, (void *)0x00000001,
    (void *)0xC34A81CB, (void *)0x00000000, (void *)0xC4EE1F2B, (void *)0x00000001,
    (void *)0xC46C1F4C, (void *)0x00000000, (void *)0x44FA63A6, (void *)0x00000001,
    (void *)0xC4878179, (void *)0x00000000, (void *)0x44E5BE4E, (void *)0x00000001,
    (void *)0x44A850FE, (void *)0x00000000, (void *)0x43D58E11, (void *)0x00000001,
    (void *)0x44C7650E, (void *)0x00000000, (void *)0xC4090F57, (void *)0x00000001,
    (void *)0x44CE2800, (void *)0x00000000, (void *)0xC419DCE0, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80407F14[104] = {
    (void *)0x45279D23, (void *)0x00000000, (void *)0x4525A487, (void *)0x00000001,
    (void *)0x4528F242, (void *)0x00000000, (void *)0x451A21B2, (void *)0x00000001,
    (void *)0x4526610A, (void *)0x00000000, (void *)0xC4B613DF, (void *)0x00000001,
    (void *)0x443060F6, (void *)0x00000000, (void *)0xC4ECDE4E, (void *)0x00000001,
    (void *)0x45280229, (void *)0x00000000, (void *)0x4432577B, (void *)0x00000001,
    (void *)0x451CFD54, (void *)0x00000000, (void *)0x45363025, (void *)0x00000001,
    (void *)0x4524E12B, (void *)0x00000000, (void *)0x452DEDA2, (void *)0x00000001,
    (void *)0x45281EC1, (void *)0x00000000, (void *)0xC49E0FBE, (void *)0x00000001,
    (void *)0x443E7302, (void *)0x00000000, (void *)0xC4F34506, (void *)0x00000001,
    (void *)0xC3940AA0, (void *)0x00000000, (void *)0xC4FAA062, (void *)0x00000001,
    (void *)0x45038BC7, (void *)0x00000000, (void *)0x4537BBA6, (void *)0x00000001,
    (void *)0x450FD2A4, (void *)0x00000000, (void *)0x453898FE, (void *)0x00000001,
    (void *)0x45287133, (void *)0x00000000, (void *)0xC487A029, (void *)0x00000001,
    (void *)0x4522A2E5, (void *)0x00000000, (void *)0xC576708B, (void *)0x00000001,
    (void *)0x4527C66A, (void *)0x00000000, (void *)0x444D679E, (void *)0x00000001,
    (void *)0xC48083C7, (void *)0x00000000, (void *)0x44F0E4E5, (void *)0x00000001,
    (void *)0x43A89604, (void *)0x00000000, (void *)0x450A3A73, (void *)0x00000001,
    (void *)0x452704EE, (void *)0x00000000, (void *)0xC461F388, (void *)0x00000001,
    (void *)0x45268C21, (void *)0x00000000, (void *)0xC5724235, (void *)0x00000001,
    (void *)0xC34A81CB, (void *)0x00000000, (void *)0xC4EE1F2B, (void *)0x00000001,
    (void *)0x43D14168, (void *)0x00000000, (void *)0x450EC1D3, (void *)0x00000001,
    (void *)0xC4878179, (void *)0x00000000, (void *)0x44E5BE4E, (void *)0x00000001,
    (void *)0x4525887F, (void *)0x00000000, (void *)0xC43A38F7, (void *)0x00000001,
    (void *)0x45216287, (void *)0x00000000, (void *)0xC53D23D7, (void *)0x00000001,
    (void *)0x45235400, (void *)0x00000000, (void *)0xC5429737, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804080B4[104] = {
    (void *)0xC574993F, (void *)0x00000000, (void *)0x4525CF8D, (void *)0x00000001,
    (void *)0xC5751025, (void *)0x00000000, (void *)0x45202639, (void *)0x00000001,
    (void *)0xC5BD73C5, (void *)0x00000000, (void *)0xC4A64C73, (void *)0x00000001,
    (void *)0xC5BCDFBE, (void *)0x00000000, (void *)0xC49F6558, (void *)0x00000001,
    (void *)0xC54A690A, (void *)0x00000000, (void *)0xC4F9ADD3, (void *)0x00000001,
    (void *)0xC572105E, (void *)0x00000000, (void *)0x4525F0DD, (void *)0x00000001,
    (void *)0xC5722127, (void *)0x00000000, (void *)0x451FE3BA, (void *)0x00000001,
    (void *)0xC5B9DAC1, (void *)0x00000000, (void *)0xC4A8987B, (void *)0x00000001,
    (void *)0xC5B9C33B, (void *)0x00000000, (void *)0xC4A2F127, (void *)0x00000001,
    (void *)0xC545C117, (void *)0x00000000, (void *)0xC4EBE604, (void *)0x00000001,
    (void *)0xC56A867F, (void *)0x00000000, (void *)0x45BAC6F0, (void *)0x00000001,
    (void *)0xC56CAC7F, (void *)0x00000000, (void *)0x45B70864, (void *)0x00000001,
    (void *)0xC5B699F8, (void *)0x00000000, (void *)0xC4AA160C, (void *)0x00000001,
    (void *)0xC5B6C081, (void *)0x00000000, (void *)0xC4A40862, (void *)0x00000001,
    (void *)0xC543986A, (void *)0x00000000, (void *)0xC4D73EC1, (void *)0x00000001,
    (void *)0xC5774E0C, (void *)0x00000000, (void *)0x45015CBC, (void *)0x00000001,
    (void *)0xC5771F6D, (void *)0x00000000, (void *)0x44F4EAE1, (void *)0x00000001,
    (void *)0xC574D95C, (void *)0x00000000, (void *)0x44B56189, (void *)0x00000001,
    (void *)0xC574F062, (void *)0x00000000, (void *)0x44AAB2D1, (void *)0x00000001,
    (void *)0xC544762D, (void *)0x00000000, (void *)0xC4C455D3, (void *)0x00000001,
    (void *)0xC5748B33, (void *)0x00000000, (void *)0x45016225, (void *)0x00000001,
    (void *)0xC574946A, (void *)0x00000000, (void *)0x44F54BD7, (void *)0x00000001,
    (void *)0xC571C466, (void *)0x00000000, (void *)0x44B5864E, (void *)0x00000001,
    (void *)0xC571D8B0, (void *)0x00000000, (void *)0x44AAA24E, (void *)0x00000001,
    (void *)0xC5495BA2, (void *)0x00000000, (void *)0xC4B15DAA, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80408254[104] = {
    (void *)0xC5B827D3, (void *)0x00000000, (void *)0xC166FEE5, (void *)0x00000001,
    (void *)0xC545E354, (void *)0x00000000, (void *)0x440549C1, (void *)0x00000001,
    (void *)0xC5AE3864, (void *)0x00000000, (void *)0x448A8614, (void *)0x00000001,
    (void *)0xC5AF617D, (void *)0x00000000, (void *)0x449B6010, (void *)0x00000001,
    (void *)0xC5A6E044, (void *)0x00000000, (void *)0x4531F55C, (void *)0x00000001,
    (void *)0xC5B76A48, (void *)0x00000000, (void *)0xC2F574F1, (void *)0x00000001,
    (void *)0xC5B5A01D, (void *)0x00000000, (void *)0x434775F7, (void *)0x00000001,
    (void *)0xC544E64A, (void *)0x00000000, (void *)0x443883E1, (void *)0x00000001,
    (void *)0xC5B0D18F, (void *)0x00000000, (void *)0x449F210E, (void *)0x00000001,
    (void *)0xC5A9E0C1, (void *)0x00000000, (void *)0x4529FEC9, (void *)0x00000001,
    (void *)0xC5B5B9D5, (void *)0x00000000, (void *)0xC3558903, (void *)0x00000001,
    (void *)0xC5B73B04, (void *)0x00000000, (void *)0x42EDF382, (void *)0x00000001,
    (void *)0xC543E1CF, (void *)0x00000000, (void *)0x441CD5B9, (void *)0x00000001,
    (void *)0xC5AF7DFC, (void *)0x00000000, (void *)0x4492CA35, (void *)0x00000001,
    (void *)0xC5AB1860, (void *)0x00000000, (void *)0x45207493, (void *)0x00000001,
    (void *)0xC5473AC1, (void *)0x00000000, (void *)0xC446F7AC, (void *)0x00000001,
    (void *)0xC5480A77, (void *)0x00000000, (void *)0xC42F63F6, (void *)0x00000001,
    (void *)0xC5496EC1, (void *)0x00000000, (void *)0xC41147DE, (void *)0x00000001,
    (void *)0xC5B11FB0, (void *)0x00000000, (void *)0x44914473, (void *)0x00000001,
    (void *)0xC5A9668D, (void *)0x00000000, (void *)0x4516D698, (void *)0x00000001,
    (void *)0xC54A5302, (void *)0x00000000, (void *)0xC4484F9C, (void *)0x00000001,
    (void *)0xC54A56B0, (void *)0x00000000, (void *)0xC42FC415, (void *)0x00000001,
    (void *)0xC54BAC4A, (void *)0x00000000, (void *)0xC41686B5, (void *)0x00000001,
    (void *)0xC5AF025A, (void *)0x00000000, (void *)0x44860646, (void *)0x00000001,
    (void *)0xC5A6BF0C, (void *)0x00000000, (void *)0x450EAFDF, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804083F4[104] = {
    (void *)0xC3252B5E, (void *)0x00000000, (void *)0xC5960814, (void *)0x00000001,
    (void *)0xC2D828CE, (void *)0x00000000, (void *)0xC5936E27, (void *)0x00000001,
    (void *)0xC2A5A27A, (void *)0x00000000, (void *)0xC590D310, (void *)0x00000001,
    (void *)0x43C270BE, (void *)0x00000000, (void *)0xC555F2F2, (void *)0x00000001,
    (void *)0x43AE6646, (void *)0x00000000, (void *)0xC5577D50, (void *)0x00000001,
    (void *)0xC30ED219, (void *)0x00000000, (void *)0xC596B400, (void *)0x00000001,
    (void *)0xC2A2A578, (void *)0x00000000, (void *)0xC593F417, (void *)0x00000001,
    (void *)0xC25AD510, (void *)0x00000000, (void *)0xC59118C1, (void *)0x00000001,
    (void *)0x43CC176D, (void *)0x00000000, (void *)0xC55895E7, (void *)0x00000001,
    (void *)0x43B88F2E, (void *)0x00000000, (void *)0xC559DE73, (void *)0x00000001,
    (void *)0x43D8485C, (void *)0x00000000, (void *)0xC5543775, (void *)0x00000001,
    (void *)0x43E3BC05, (void *)0x00000000, (void *)0xC556C7BE, (void *)0x00000001,
    (void *)0x43888319, (void *)0x00000000, (void *)0x44C5BF5C, (void *)0x00000001,
    (void *)0x440C25BE, (void *)0x00000000, (void *)0x44A8CAF2, (void *)0x00000001,
    (void *)0x43FB801D, (void *)0x00000000, (void *)0x44B1A656, (void *)0x00000001,
    (void *)0x43DB77C8, (void *)0x00000000, (void *)0x44B9AC52, (void *)0x00000001,
    (void *)0x43B7D13B, (void *)0x00000000, (void *)0x44C07F33, (void *)0x00000001,
    (void *)0x445D8861, (void *)0x00000000, (void *)0xC267E04C, (void *)0x00000001,
    (void *)0x4467482B, (void *)0x00000000, (void *)0xC3509DB2, (void *)0x00000001,
    (void *)0x44B76CDD, (void *)0x00000000, (void *)0xC494EA25, (void *)0x00000001,
    (void *)0x44B9C323, (void *)0x00000000, (void *)0xC49C908B, (void *)0x00000001,
    (void *)0x4461BB63, (void *)0x00000000, (void *)0xC3071C15, (void *)0x00000001,
    (void *)0x446D4EF0, (void *)0x00000000, (void *)0xC38303FE, (void *)0x00000001,
    (void *)0x44B2A07B, (void *)0x00000000, (void *)0xC4960F85, (void *)0x00000001,
    (void *)0x44B4CB23, (void *)0x00000000, (void *)0xC49DDC39, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80408594[104] = {
    (void *)0xC3252B5E, (void *)0x00000000, (void *)0xC5960814, (void *)0x00000001,
    (void *)0xC2D828CE, (void *)0x00000000, (void *)0xC5936E27, (void *)0x00000001,
    (void *)0xC2A5A27A, (void *)0x00000000, (void *)0xC590D310, (void *)0x00000001,
    (void *)0x443A47F6, (void *)0x00000000, (void *)0xC54CB4EE, (void *)0x00000001,
    (void *)0x44218EA0, (void *)0x00000000, (void *)0xC54FB7B2, (void *)0x00000001,
    (void *)0xC30ED219, (void *)0x00000000, (void *)0xC596B400, (void *)0x00000001,
    (void *)0xC2A2A578, (void *)0x00000000, (void *)0xC593F417, (void *)0x00000001,
    (void *)0xC25AD510, (void *)0x00000000, (void *)0xC59118C1, (void *)0x00000001,
    (void *)0x43E97F91, (void *)0x00000000, (void *)0xC5553985, (void *)0x00000001,
    (void *)0x43BCC2A0, (void *)0x00000000, (void *)0xC5583042, (void *)0x00000001,
    (void *)0x44537C54, (void *)0x00000000, (void *)0xC549EC8F, (void *)0x00000001,
    (void *)0x440AA72B, (void *)0x00000000, (void *)0xC5527964, (void *)0x00000001,
    (void *)0x43888319, (void *)0x00000000, (void *)0x44C5BF5C, (void *)0x00000001,
    (void *)0x440C25BE, (void *)0x00000000, (void *)0x44A8CAF2, (void *)0x00000001,
    (void *)0x43FB801D, (void *)0x00000000, (void *)0x44B1A656, (void *)0x00000001,
    (void *)0x43DB77C8, (void *)0x00000000, (void *)0x44B9AC52, (void *)0x00000001,
    (void *)0x43B7D13B, (void *)0x00000000, (void *)0x44C07F33, (void *)0x00000001,
    (void *)0x44DDDC19, (void *)0x00000000, (void *)0xC3BA14F7, (void *)0x00000001,
    (void *)0x44EF9AA0, (void *)0x00000000, (void *)0xC40DCC40, (void *)0x00000001,
    (void *)0x45045D5C, (void *)0x00000000, (void *)0xC4551A1E, (void *)0x00000001,
    (void *)0x4532AAE1, (void *)0x00000000, (void *)0xC5145DE3, (void *)0x00000001,
    (void *)0x44E62312, (void *)0x00000000, (void *)0xC3EBD564, (void *)0x00000001,
    (void *)0x44F7B91F, (void *)0x00000000, (void *)0xC425D3A3, (void *)0x00000001,
    (void *)0x4500AB9E, (void *)0x00000000, (void *)0xC43B9422, (void *)0x00000001,
    (void *)0x4531344E, (void *)0x00000000, (void *)0xC516EDEC, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80408734[104] = {
    (void *)0xC464E735, (void *)0x00000000, (void *)0xC59BFFF8, (void *)0x00000001,
    (void *)0xC5018BD7, (void *)0x00000000, (void *)0x423EA9DA, (void *)0x00000001,
    (void *)0xC5832750, (void *)0x00000000, (void *)0xC42616AB, (void *)0x00000001,
    (void *)0xC54935A6, (void *)0x00000000, (void *)0xC5C09F85, (void *)0x00000001,
    (void *)0xC3DF94CA, (void *)0x00000000, (void *)0xC593CA98, (void *)0x00000001,
    (void *)0xC44FAD56, (void *)0x00000000, (void *)0xC59A28DF, (void *)0x00000001,
    (void *)0xC43AB1B5, (void *)0x00000000, (void *)0xC598A01B, (void *)0x00000001,
    (void *)0xC4D04F44, (void *)0x00000000, (void *)0x42340120, (void *)0x00000001,
    (void *)0xC585B650, (void *)0x00000000, (void *)0xC3F68D2C, (void *)0x00000001,
    (void *)0xC54E3C2D, (void *)0x00000000, (void *)0xC5BF0A33, (void *)0x00000001,
    (void *)0xC3229D29, (void *)0x00000000, (void *)0xC2E8A880, (void *)0x00000001,
    (void *)0xC422A7F9, (void *)0x00000000, (void *)0xC597237B, (void *)0x00000001,
    (void *)0xC4B74323, (void *)0x00000000, (void *)0x423F649C, (void *)0x00000001,
    (void *)0xC585E466, (void *)0x00000000, (void *)0xC3C8AB09, (void *)0x00000001,
    (void *)0xC55503CB, (void *)0x00000000, (void *)0xC5BE939E, (void *)0x00000001,
    (void *)0xC3112A93, (void *)0x00000000, (void *)0xC2B0C791, (void *)0x00000001,
    (void *)0xC40B0457, (void *)0x00000000, (void *)0xC59580E5, (void *)0x00000001,
    (void *)0xC49F68DD, (void *)0x00000000, (void *)0x424DBE96, (void *)0x00000001,
    (void *)0xC58579A2, (void *)0x00000000, (void *)0xC393CDFE, (void *)0x00000001,
    (void *)0xC552AF79, (void *)0x00000000, (void *)0xC5BD2187, (void *)0x00000001,
    (void *)0xC54B4106, (void *)0x00000000, (void *)0xC5C21B00, (void *)0x00000001,
    (void *)0xC4EA3723, (void *)0x00000000, (void *)0x423FC546, (void *)0x00000001,
    (void *)0xC584BA6A, (void *)0x00000000, (void *)0xC4132DB9, (void *)0x00000001,
    (void *)0xC54FF9BA, (void *)0x00000000, (void *)0xC5C06BDB, (void *)0x00000001,
    (void *)0xC3B59910, (void *)0x00000000, (void *)0xC5921E6D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804088D4[104] = {
    (void *)0xC583698F, (void *)0x00000000, (void *)0xC426CF3A, (void *)0x00000001,
    (void *)0xC56F46D1, (void *)0x00000000, (void *)0xC5A13E8F, (void *)0x00000001,
    (void *)0x46125E63, (void *)0x00000000, (void *)0xC5C3E668, (void *)0x00000001,
    (void *)0x45F39733, (void *)0x00000000, (void *)0xC56C702D, (void *)0x00000001,
    (void *)0x4607B61E, (void *)0x00000000, (void *)0xC4BBCBCF, (void *)0x00000001,
    (void *)0xC584C600, (void *)0x00000000, (void *)0xC4122799, (void *)0x00000001,
    (void *)0xC57210E9, (void *)0x00000000, (void *)0xC59F96D5, (void *)0x00000001,
    (void *)0x4613C061, (void *)0x00000000, (void *)0xC5C52F79, (void *)0x00000001,
    (void *)0x45F425DF, (void *)0x00000000, (void *)0xC568706F, (void *)0x00000001,
    (void *)0x4608666F, (void *)0x00000000, (void *)0xC4BC1B1B, (void *)0x00000001,
    (void *)0xC585BAAA, (void *)0x00000000, (void *)0xC3EE03E7, (void *)0x00000001,
    (void *)0xC56FA5CB, (void *)0x00000000, (void *)0xC59F8C64, (void *)0x00000001,
    (void *)0xC571986F, (void *)0x00000000, (void *)0xC5A15D8F, (void *)0x00000001,
    (void *)0x45F54B64, (void *)0x00000000, (void *)0xC56C331B, (void *)0x00000001,
    (void *)0x46079B92, (void *)0x00000000, (void *)0xC4B774EE, (void *)0x00000001,
    (void *)0xC585AA75, (void *)0x00000000, (void *)0xC3BAD495, (void *)0x00000001,
    (void *)0x45E58D12, (void *)0x00000000, (void *)0xC4E4FDFC, (void *)0x00000001,
    (void *)0x45E59F87, (void *)0x00000000, (void *)0xC4EC8A0C, (void *)0x00000001,
    (void *)0x460F3E82, (void *)0x00000000, (void *)0xC5C16702, (void *)0x00000001,
    (void *)0x460848BD, (void *)0x00000000, (void *)0xC4B7ED1F, (void *)0x00000001,
    (void *)0xC584ED5C, (void *)0x00000000, (void *)0xC381B396, (void *)0x00000001,
    (void *)0x45E6F112, (void *)0x00000000, (void *)0xC4E4B20C, (void *)0x00000001,
    (void *)0x45E704CD, (void *)0x00000000, (void *)0xC4EC94C5, (void *)0x00000001,
    (void *)0x4610C42A, (void *)0x00000000, (void *)0xC5C2E91B, (void *)0x00000001,
    (void *)0x45F28EBA, (void *)0x00000000, (void *)0xC5691D1B, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80408A74[104] = {
    (void *)0xC56481BE, (void *)0x00000000, (void *)0xC647BF48, (void *)0x00000001,
    (void *)0xC4DF81BA, (void *)0x00000000, (void *)0xC6205285, (void *)0x00000001,
    (void *)0xC50743F8, (void *)0x00000000, (void *)0xC62AC41F, (void *)0x00000001,
    (void *)0xC49AE558, (void *)0x00000000, (void *)0xC5DF9DE1, (void *)0x00000001,
    (void *)0xC499E0C5, (void *)0x00000000, (void *)0xC5DE00A2, (void *)0x00000001,
    (void *)0xC56925F8, (void *)0x00000000, (void *)0xC649C3CD, (void *)0x00000001,
    (void *)0xC4DDE4A4, (void *)0x00000000, (void *)0xC61FC4D7, (void *)0x00000001,
    (void *)0xC5057B33, (void *)0x00000000, (void *)0xC62A47CD, (void *)0x00000001,
    (void *)0xC49BD53F, (void *)0x00000000, (void *)0xC5E0FDFE, (void *)0x00000001,
    (void *)0xC49CD410, (void *)0x00000000, (void *)0xC5E297D5, (void *)0x00000001,
    (void *)0xC5612056, (void *)0x00000000, (void *)0xC646999A, (void *)0x00000001,
    (void *)0xC54EFED1, (void *)0x00000000, (void *)0xC6869FF1, (void *)0x00000001,
    (void *)0xC54E5F12, (void *)0x00000000, (void *)0xC687051A, (void *)0x00000001,
    (void *)0xC54DB579, (void *)0x00000000, (void *)0xC687698F, (void *)0x00000001,
    (void *)0xC48D727F, (void *)0x00000000, (void *)0xC69E65D2, (void *)0x00000001,
    (void *)0xC5510AA4, (void *)0x00000000, (void *)0xC68586F6, (void *)0x00000001,
    (void *)0xC5503B44, (void *)0x00000000, (void *)0xC685F0A9, (void *)0x00000001,
    (void *)0xC54F9487, (void *)0x00000000, (void *)0xC68651E6, (void *)0x00000001,
    (void *)0xC48D9137, (void *)0x00000000, (void *)0xC69F3EB8, (void *)0x00000001,
    (void *)0xC48D43AE, (void *)0x00000000, (void *)0xC69EDF43, (void *)0x00000001,
    (void *)0xC48D6CDD, (void *)0x00000000, (void *)0xC69DFDA9, (void *)0x00000001,
    (void *)0xC48D3591, (void *)0x00000000, (void *)0xC69FB82E, (void *)0x00000001,
    (void *)0xC566151B, (void *)0x00000000, (void *)0xC6487900, (void *)0x00000001,
    (void *)0xC5679BF0, (void *)0x00000000, (void *)0xC64927EC, (void *)0x00000001,
    (void *)0xC562B419, (void *)0x00000000, (void *)0xC6472FE1, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80408C14[104] = {
    (void *)0xC5740B3B, (void *)0x00000000, (void *)0xC661570A, (void *)0x00000001,
    (void *)0xC56F58EE, (void *)0x00000000, (void *)0xC66252B8, (void *)0x00000001,
    (void *)0x4325DC71, (void *)0x00000000, (void *)0xC61B6E0F, (void *)0x00000001,
    (void *)0x4322CBCD, (void *)0x00000000, (void *)0xC61C41AE, (void *)0x00000001,
    (void *)0x431CCE6A, (void *)0x00000000, (void *)0xC61CEBB8, (void *)0x00000001,
    (void *)0xC571979A, (void *)0x00000000, (void *)0xC661DE33, (void *)0x00000001,
    (void *)0xC56C5979, (void *)0x00000000, (void *)0xC662C052, (void *)0x00000001,
    (void *)0x432A31E5, (void *)0x00000000, (void *)0xC618F257, (void *)0x00000001,
    (void *)0x4329DF76, (void *)0x00000000, (void *)0xC619D705, (void *)0x00000001,
    (void *)0x4328748F, (void *)0x00000000, (void *)0xC61A9734, (void *)0x00000001,
    (void *)0xC5B3E20A, (void *)0x00000000, (void *)0xC629D429, (void *)0x00000001,
    (void *)0xC5B68421, (void *)0x00000000, (void *)0xC62AEA8F, (void *)0x00000001,
    (void *)0xC5BCF53B, (void *)0x00000000, (void *)0xC64A0314, (void *)0x00000001,
    (void *)0xC5B7C28D, (void *)0x00000000, (void *)0xC62B6C71, (void *)0x00000001,
    (void *)0xC5B55D42, (void *)0x00000000, (void *)0xC62A33E1, (void *)0x00000001,
    (void *)0xC50ACBAA, (void *)0x00000000, (void *)0xC5C1583B, (void *)0x00000001,
    (void *)0xC5089FC3, (void *)0x00000000, (void *)0xC5C2C2F8, (void *)0x00000001,
    (void *)0xC50633AA, (void *)0x00000000, (void *)0xC5C427B8, (void *)0x00000001,
    (void *)0xC502CB9E, (void *)0x00000000, (void *)0xC5C67FAA, (void *)0x00000001,
    (void *)0xC5046266, (void *)0x00000000, (void *)0xC5C57968, (void *)0x00000001,
    (void *)0xC5BBA1E5, (void *)0x00000000, (void *)0xC64AC75C, (void *)0x00000001,
    (void *)0xC5BA01D1, (void *)0x00000000, (void *)0xC64B9A85, (void *)0x00000001,
    (void *)0xC5B83900, (void *)0x00000000, (void *)0xC64C799A, (void *)0x00000001,
    (void *)0xC5C06B7B, (void *)0x00000000, (void *)0xC647CC33, (void *)0x00000001,
    (void *)0xC5BEE462, (void *)0x00000000, (void *)0xC648F99A, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80408DB4[104] = {
    (void *)0x458F7ACF, (void *)0x00000000, (void *)0xC5CB1252, (void *)0x00000001,
    (void *)0x459026C9, (void *)0x00000000, (void *)0xC5CD0B14, (void *)0x00000001,
    (void *)0x458F5EFA, (void *)0x00000000, (void *)0xC5CCF2C9, (void *)0x00000001,
    (void *)0x458FB296, (void *)0x00000000, (void *)0xC5CEA564, (void *)0x00000001,
    (void *)0x44465A82, (void *)0x00000000, (void *)0xC5E27D1B, (void *)0x00000001,
    (void *)0x458F17FC, (void *)0x00000000, (void *)0xC5CE996A, (void *)0x00000001,
    (void *)0x4591A842, (void *)0x00000000, (void *)0xC510A404, (void *)0x00000001,
    (void *)0x4591A0F0, (void *)0x00000000, (void *)0xC513A71F, (void *)0x00000001,
    (void *)0x45903E00, (void *)0x00000000, (void *)0xC5CB1B44, (void *)0x00000001,
    (void *)0x444F4B0E, (void *)0x00000000, (void *)0xC5E480D1, (void *)0x00000001,
    (void *)0x43FF59C7, (void *)0x00000000, (void *)0xC4F660EE, (void *)0x00000001,
    (void *)0x4590EE62, (void *)0x00000000, (void *)0xC510E4E1, (void *)0x00000001,
    (void *)0x4590F0F2, (void *)0x00000000, (void *)0xC5134596, (void *)0x00000001,
    (void *)0x4590E45C, (void *)0x00000000, (void *)0xC5160EB4, (void *)0x00000001,
    (void *)0x445D657F, (void *)0x00000000, (void *)0xC5E6676F, (void *)0x00000001,
    (void *)0x4405BD52, (void *)0x00000000, (void *)0xC4F646A0, (void *)0x00000001,
    (void *)0x43FF4838, (void *)0x00000000, (void *)0xC4EC478D, (void *)0x00000001,
    (void *)0x43FFF2D1, (void *)0x00000000, (void *)0xC4F1C246, (void *)0x00000001,
    (void *)0x4405BF3A, (void *)0x00000000, (void *)0xC4FBBC00, (void *)0x00000001,
    (void *)0x446D7408, (void *)0x00000000, (void *)0xC5E86539, (void *)0x00000001,
    (void *)0x43FF0C5D, (void *)0x00000000, (void *)0xC4FBD150, (void *)0x00000001,
    (void *)0x4405C13B, (void *)0x00000000, (void *)0xC4EC4042, (void *)0x00000001,
    (void *)0x4405BCEF, (void *)0x00000000, (void *)0xC4F1BFF8, (void *)0x00000001,
    (void *)0x4591A883, (void *)0x00000000, (void *)0xC51633CB, (void *)0x00000001,
    (void *)0x447E4083, (void *)0x00000000, (void *)0xC5E9FC33, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80408F54[104] = {
    (void *)0x443EE3C7, (void *)0x00000000, (void *)0xC5E03C8B, (void *)0x00000001,
    (void *)0x4438B30E, (void *)0x00000000, (void *)0xC5DE7508, (void *)0x00000001,
    (void *)0x44453316, (void *)0x00000000, (void *)0xC5E1EDEE, (void *)0x00000001,
    (void *)0x444CC75F, (void *)0x00000000, (void *)0xC5E35C8D, (void *)0x00000001,
    (void *)0x44552C02, (void *)0x00000000, (void *)0xC5E49ED3, (void *)0x00000001,
    (void *)0x445D7211, (void *)0x00000000, (void *)0xC5E60D71, (void *)0x00000001,
    (void *)0x451E0EE5, (void *)0x00000000, (void *)0xC5D8E78F, (void *)0x00000001,
    (void *)0x451DA5F0, (void *)0x00000000, (void *)0xC5DAE08B, (void *)0x00000001,
    (void *)0x458EA729, (void *)0x00000000, (void *)0xC4F9211F, (void *)0x00000001,
    (void *)0x451A86AC, (void *)0x00000000, (void *)0xC5DACFC7, (void *)0x00000001,
    (void *)0x458E1BD7, (void *)0x00000000, (void *)0xC501FA29, (void *)0x00000001,
    (void *)0x451ADE56, (void *)0x00000000, (void *)0xC5D8E29C, (void *)0x00000001,
    (void *)0x458EA8AC, (void *)0x00000000, (void *)0xC4E0D493, (void *)0x00000001,
    (void *)0x43CDE439, (void *)0x00000000, (void *)0xC40C84CE, (void *)0x00000001,
    (void *)0x43F2C210, (void *)0x00000000, (void *)0xC3F84E9B, (void *)0x00000001,
    (void *)0x45335B9A, (void *)0x00000000, (void *)0xC59527C3, (void *)0x00000001,
    (void *)0x453512A0, (void *)0x00000000, (void *)0xC5906139, (void *)0x00000001,
    (void *)0x4539BE29, (void *)0x00000000, (void *)0xC587144C, (void *)0x00000001,
    (void *)0x45375E7B, (void *)0x00000000, (void *)0xC58B80D7, (void *)0x00000001,
    (void *)0x453B8E46, (void *)0x00000000, (void *)0xC582DCD9, (void *)0x00000001,
    (void *)0x45409B64, (void *)0x00000000, (void *)0xC574CB91, (void *)0x00000001,
    (void *)0x454382BC, (void *)0x00000000, (void *)0xC56CBD50, (void *)0x00000001,
    (void *)0x453DAD7D, (void *)0x00000000, (void *)0xC57D8C4A, (void *)0x00000001,
    (void *)0x43B2E436, (void *)0x00000000, (void *)0xC41E9817, (void *)0x00000001,
    (void *)0x458EDA48, (void *)0x00000000, (void *)0xC4EEAC10, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804090F4[44] = {
    (void *)0x43CFE22D, (void *)0x00000000, (void *)0xC50159C3, (void *)0x00000001,
    (void *)0x43B6D3DA, (void *)0x00000000, (void *)0xC4FDA581, (void *)0x00000001,
    (void *)0x439DFC6A, (void *)0x00000000, (void *)0xC4F93560, (void *)0x00000001,
    (void *)0x43B159E2, (void *)0x00000000, (void *)0x45086200, (void *)0x00000001,
    (void *)0x43E82296, (void *)0x00000000, (void *)0x450A444E, (void *)0x00000001,
    (void *)0x44104CAF, (void *)0x00000000, (void *)0x450AA6C9, (void *)0x00000001,
    (void *)0x4445DC58, (void *)0x00000000, (void *)0x4506C273, (void *)0x00000001,
    (void *)0x4387B405, (void *)0x00000000, (void *)0xC4F487AE, (void *)0x00000001,
    (void *)0x442DA842, (void *)0x00000000, (void *)0x4509EB3F, (void *)0x00000001,
    (void *)0x436E6100, (void *)0x00000000, (void *)0xC4EEF9DB, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804091A4[44] = {
    (void *)0x449A7344, (void *)0x00000000, (void *)0xC2502C10, (void *)0x00000001,
    (void *)0x4497362D, (void *)0x00000000, (void *)0x4105F264, (void *)0x00000001,
    (void *)0x44945971, (void *)0x00000000, (void *)0x428EFBA3, (void *)0x00000001,
    (void *)0x434E7EE0, (void *)0x00000000, (void *)0x4502FBF0, (void *)0x00000001,
    (void *)0x43CD3176, (void *)0x00000000, (void *)0x4509FDD3, (void *)0x00000001,
    (void *)0x4396636E, (void *)0x00000000, (void *)0x45072CD9, (void *)0x00000001,
    (void *)0x4401DB28, (void *)0x00000000, (void *)0x450B6ECD, (void *)0x00000001,
    (void *)0x450233A6, (void *)0x00000000, (void *)0xC57BF19E, (void *)0x00000001,
    (void *)0x450D1F81, (void *)0x00000000, (void *)0xC578CFAA, (void *)0x00000001,
    (void *)0x45083B7D, (void *)0x00000000, (void *)0xC57A8C98, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409254[44] = {
    (void *)0x444EF59D, (void *)0x00000000, (void *)0x42523E8C, (void *)0x00000001,
    (void *)0x444F76AE, (void *)0x00000000, (void *)0xC208C32A, (void *)0x00000001,
    (void *)0x4292D312, (void *)0x00000000, (void *)0xC4BCDBAE, (void *)0x00000001,
    (void *)0x42946E1F, (void *)0x00000000, (void *)0xC4B69754, (void *)0x00000001,
    (void *)0x43A91168, (void *)0x00000000, (void *)0x44D88E66, (void *)0x00000001,
    (void *)0x4411088D, (void *)0x00000000, (void *)0x44D68DF4, (void *)0x00000001,
    (void *)0x444E4ACE, (void *)0x00000000, (void *)0xC2B416F7, (void *)0x00000001,
    (void *)0x4383936B, (void *)0x00000000, (void *)0x44D5BA5E, (void *)0x00000001,
    (void *)0x43FB8A2A, (void *)0x00000000, (void *)0x44D931B2, (void *)0x00000001,
    (void *)0x444E0874, (void *)0x00000000, (void *)0xC31E180A, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409304[44] = {
    (void *)0x44233568, (void *)0x00000000, (void *)0x43E0FF7D, (void *)0x00000001,
    (void *)0xC591C535, (void *)0x00000000, (void *)0xC5129B06, (void *)0x00000001,
    (void *)0xC5918917, (void *)0x00000000, (void *)0xC508FD50, (void *)0x00000001,
    (void *)0xC5909554, (void *)0x00000000, (void *)0xC5043154, (void *)0x00000001,
    (void *)0xC5913CBE, (void *)0x00000000, (void *)0xC51717DB, (void *)0x00000001,
    (void *)0xC591DA7D, (void *)0x00000000, (void *)0xC50D6D91, (void *)0x00000001,
    (void *)0xC5035D71, (void *)0x00000000, (void *)0xC4785AD7, (void *)0x00000001,
    (void *)0x442B49F7, (void *)0x00000000, (void *)0x43D985F4, (void *)0x00000001,
    (void *)0x441D0FFE, (void *)0x00000000, (void *)0x43CCB1FF, (void *)0x00000001,
    (void *)0x442382DB, (void *)0x00000000, (void *)0x43C4815F, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804093B4[44] = {
    (void *)0x44C6307B, (void *)0x00000000, (void *)0xC4B19E4E, (void *)0x00000001,
    (void *)0x4488E256, (void *)0x00000000, (void *)0x45013DA2, (void *)0x00000001,
    (void *)0x44CE3981, (void *)0x00000000, (void *)0xC4AA6506, (void *)0x00000001,
    (void *)0x44932548, (void *)0x00000000, (void *)0x4501D8FE, (void *)0x00000001,
    (void *)0xC37F9958, (void *)0x00000000, (void *)0xC4F22C31, (void *)0x00000001,
    (void *)0xC48083C7, (void *)0x00000000, (void *)0x44F0E4E5, (void *)0x00000001,
    (void *)0xC34A81CB, (void *)0x00000000, (void *)0xC4EE1F2B, (void *)0x00000001,
    (void *)0xC4878179, (void *)0x00000000, (void *)0x44E5BE4E, (void *)0x00000001,
    (void *)0x44C7650E, (void *)0x00000000, (void *)0xC4090F57, (void *)0x00000001,
    (void *)0x44CE2800, (void *)0x00000000, (void *)0xC419DCE0, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409464[44] = {
    (void *)0x4526610A, (void *)0x00000000, (void *)0xC4B613DF, (void *)0x00000001,
    (void *)0xC3940AA0, (void *)0x00000000, (void *)0xC4FAA062, (void *)0x00000001,
    (void *)0x45287133, (void *)0x00000000, (void *)0xC487A029, (void *)0x00000001,
    (void *)0x43FF70E5, (void *)0x00000000, (void *)0x4513B273, (void *)0x00000001,
    (void *)0x43A89604, (void *)0x00000000, (void *)0x450A3A73, (void *)0x00000001,
    (void *)0xC34A81CB, (void *)0x00000000, (void *)0xC4EE1F2B, (void *)0x00000001,
    (void *)0x43D14168, (void *)0x00000000, (void *)0x450EC1D3, (void *)0x00000001,
    (void *)0x4525887F, (void *)0x00000000, (void *)0xC43A38F7, (void *)0x00000001,
    (void *)0x45216287, (void *)0x00000000, (void *)0xC53D23D7, (void *)0x00000001,
    (void *)0x45235400, (void *)0x00000000, (void *)0xC5429737, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409514[44] = {
    (void *)0xC574993F, (void *)0x00000000, (void *)0x4525CF8D, (void *)0x00000001,
    (void *)0xC5748B2F, (void *)0x00000000, (void *)0x45205B68, (void *)0x00000001,
    (void *)0xC5BCDFBE, (void *)0x00000000, (void *)0xC49F6558, (void *)0x00000001,
    (void *)0xC5B9C33B, (void *)0x00000000, (void *)0xC4A2F127, (void *)0x00000001,
    (void *)0xC56A867F, (void *)0x00000000, (void *)0x45BAC6F0, (void *)0x00000001,
    (void *)0xC56CAC7F, (void *)0x00000000, (void *)0x45B70864, (void *)0x00000001,
    (void *)0xC5762985, (void *)0x00000000, (void *)0x45015CBC, (void *)0x00000001,
    (void *)0xC575FAE5, (void *)0x00000000, (void *)0x44F4EAE1, (void *)0x00000001,
    (void *)0xC57412A0, (void *)0x00000000, (void *)0x44B56189, (void *)0x00000001,
    (void *)0xC57429A6, (void *)0x00000000, (void *)0x44AAB2D1, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804095C4[44] = {
    (void *)0xC5B827D3, (void *)0x00000000, (void *)0xC166FEE5, (void *)0x00000001,
    (void *)0xC545E354, (void *)0x00000000, (void *)0x440549C1, (void *)0x00000001,
    (void *)0xC5AE3864, (void *)0x00000000, (void *)0x448A8614, (void *)0x00000001,
    (void *)0xC5AF617D, (void *)0x00000000, (void *)0x449B6010, (void *)0x00000001,
    (void *)0xC5A6E044, (void *)0x00000000, (void *)0x4531F55C, (void *)0x00000001,
    (void *)0xC5B76A48, (void *)0x00000000, (void *)0xC2F574F1, (void *)0x00000001,
    (void *)0xC5A9E0C1, (void *)0x00000000, (void *)0x4529FEC9, (void *)0x00000001,
    (void *)0xC5B73B04, (void *)0x00000000, (void *)0x42EDF382, (void *)0x00000001,
    (void *)0xC543E1CF, (void *)0x00000000, (void *)0x441CD5B9, (void *)0x00000001,
    (void *)0xC5AF7DFC, (void *)0x00000000, (void *)0x4492CA35, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409674[44] = {
    (void *)0xC3252B5E, (void *)0x00000000, (void *)0xC5960814, (void *)0x00000001,
    (void *)0xC2D828CE, (void *)0x00000000, (void *)0xC5936E27, (void *)0x00000001,
    (void *)0xC2A5A27A, (void *)0x00000000, (void *)0xC590D310, (void *)0x00000001,
    (void *)0x43AE6646, (void *)0x00000000, (void *)0xC5577D50, (void *)0x00000001,
    (void *)0x43B88F2E, (void *)0x00000000, (void *)0xC559DE73, (void *)0x00000001,
    (void *)0x43888319, (void *)0x00000000, (void *)0x44C5BF5C, (void *)0x00000001,
    (void *)0x440C25BE, (void *)0x00000000, (void *)0x44A8CAF2, (void *)0x00000001,
    (void *)0x43FB801D, (void *)0x00000000, (void *)0x44B1A656, (void *)0x00000001,
    (void *)0x43DB77C8, (void *)0x00000000, (void *)0x44B9AC52, (void *)0x00000001,
    (void *)0x43B7D13B, (void *)0x00000000, (void *)0x44C07F33, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409724[44] = {
    (void *)0x443A47F6, (void *)0x00000000, (void *)0xC54CB4EE, (void *)0x00000001,
    (void *)0x44218EA0, (void *)0x00000000, (void *)0xC54FB7B2, (void *)0x00000001,
    (void *)0x44537C54, (void *)0x00000000, (void *)0xC549EC8F, (void *)0x00000001,
    (void *)0x43888319, (void *)0x00000000, (void *)0x44C5BF5C, (void *)0x00000001,
    (void *)0x43FB801D, (void *)0x00000000, (void *)0x44B1A656, (void *)0x00000001,
    (void *)0x43DB77C8, (void *)0x00000000, (void *)0x44B9AC52, (void *)0x00000001,
    (void *)0x43B7D13B, (void *)0x00000000, (void *)0x44C07F33, (void *)0x00000001,
    (void *)0x44F4A22D, (void *)0x00000000, (void *)0xC41ABB23, (void *)0x00000001,
    (void *)0x44E62312, (void *)0x00000000, (void *)0xC3EBD564, (void *)0x00000001,
    (void *)0x4500AB9E, (void *)0x00000000, (void *)0xC43B9422, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804097D4[44] = {
    (void *)0xC464E735, (void *)0x00000000, (void *)0xC59BFFF8, (void *)0x00000001,
    (void *)0xC54935A6, (void *)0x00000000, (void *)0xC5C09F85, (void *)0x00000001,
    (void *)0xC43AB1B5, (void *)0x00000000, (void *)0xC598A01B, (void *)0x00000001,
    (void *)0xC4D04F44, (void *)0x00000000, (void *)0x42340120, (void *)0x00000001,
    (void *)0xC54E3C2D, (void *)0x00000000, (void *)0xC5BF0A33, (void *)0x00000001,
    (void *)0xC4B74323, (void *)0x00000000, (void *)0x423F649C, (void *)0x00000001,
    (void *)0xC40B0457, (void *)0x00000000, (void *)0xC59580E5, (void *)0x00000001,
    (void *)0xC552AF79, (void *)0x00000000, (void *)0xC5BD2187, (void *)0x00000001,
    (void *)0xC4EA3723, (void *)0x00000000, (void *)0x423FC546, (void *)0x00000001,
    (void *)0xC3B59910, (void *)0x00000000, (void *)0xC5921E6D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409884[44] = {
    (void *)0xC56F46D1, (void *)0x00000000, (void *)0xC5A13E8F, (void *)0x00000001,
    (void *)0x46125E63, (void *)0x00000000, (void *)0xC5C3E668, (void *)0x00000001,
    (void *)0x4607B61E, (void *)0x00000000, (void *)0xC4BBCBCF, (void *)0x00000001,
    (void *)0x45F34D1F, (void *)0x00000000, (void *)0xC568706F, (void *)0x00000001,
    (void *)0x4608666F, (void *)0x00000000, (void *)0xC4BC1B1B, (void *)0x00000001,
    (void *)0xC571986F, (void *)0x00000000, (void *)0xC5A15D8F, (void *)0x00000001,
    (void *)0x45F472A4, (void *)0x00000000, (void *)0xC56C331B, (void *)0x00000001,
    (void *)0x46079B92, (void *)0x00000000, (void *)0xC4B774EE, (void *)0x00000001,
    (void *)0x460848BD, (void *)0x00000000, (void *)0xC4B7ED1F, (void *)0x00000001,
    (void *)0x4610C42A, (void *)0x00000000, (void *)0xC5C2E91B, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409934[44] = {
    (void *)0xC5675E93, (void *)0x00000000, (void *)0xC64985A4, (void *)0x00000001,
    (void *)0xC49E50B4, (void *)0x00000000, (void *)0xC5E32FE9, (void *)0x00000001,
    (void *)0xC49C0DDB, (void *)0x00000000, (void *)0xC5E00760, (void *)0x00000001,
    (void *)0xC499A3BE, (void *)0x00000000, (void *)0xC5DCB352, (void *)0x00000001,
    (void *)0xC56447CF, (void *)0x00000000, (void *)0xC649F9C3, (void *)0x00000001,
    (void *)0xC55575F4, (void *)0x00000000, (void *)0xC6849038, (void *)0x00000001,
    (void *)0xC551E242, (void *)0x00000000, (void *)0xC6847CE6, (void *)0x00000001,
    (void *)0xC4942312, (void *)0x00000000, (void *)0xC699ECD7, (void *)0x00000001,
    (void *)0xC4A71D50, (void *)0x00000000, (void *)0xC697EA8F, (void *)0x00000001,
    (void *)0xC4C2ED1F, (void *)0x00000000, (void *)0xC696AA3D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_804099E4[44] = {
    (void *)0x433631FF, (void *)0x00000000, (void *)0xC617CD08, (void *)0x00000001,
    (void *)0x4335512D, (void *)0x00000000, (void *)0xC619A814, (void *)0x00000001,
    (void *)0x435C2AF5, (void *)0x00000000, (void *)0xC617D672, (void *)0x00000001,
    (void *)0x435F59C1, (void *)0x00000000, (void *)0xC619A8B5, (void *)0x00000001,
    (void *)0xC5C3BA91, (void *)0x00000000, (void *)0xC644AAE1, (void *)0x00000001,
    (void *)0xC5C1744A, (void *)0x00000000, (void *)0xC64625B8, (void *)0x00000001,
    (void *)0xC5BEF568, (void *)0x00000000, (void *)0xC647A452, (void *)0x00000001,
    (void *)0xC5B70510, (void *)0x00000000, (void *)0xC64B5100, (void *)0x00000001,
    (void *)0xC5BCA74A, (void *)0x00000000, (void *)0xC648F1C3, (void *)0x00000001,
    (void *)0xC5BA08AE, (void *)0x00000000, (void *)0xC64A3014, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409A94[44] = {
    (void *)0x458E0D79, (void *)0x00000000, (void *)0xC5D0336A, (void *)0x00000001,
    (void *)0x458DC0C3, (void *)0x00000000, (void *)0xC5D2D417, (void *)0x00000001,
    (void *)0x443B0924, (void *)0x00000000, (void *)0xC5E02C48, (void *)0x00000001,
    (void *)0x458F8C5A, (void *)0x00000000, (void *)0xC5D04ED5, (void *)0x00000001,
    (void *)0x458F5BBA, (void *)0x00000000, (void *)0xC5D316CB, (void *)0x00000001,
    (void *)0x444F7F96, (void *)0x00000000, (void *)0xC5E43221, (void *)0x00000001,
    (void *)0x441834DA, (void *)0x00000000, (void *)0xC4B39979, (void *)0x00000001,
    (void *)0x4418673A, (void *)0x00000000, (void *)0xC4C4493F, (void *)0x00000001,
    (void *)0x4417E75B, (void *)0x00000000, (void *)0xC4D27968, (void *)0x00000001,
    (void *)0x4470C8B8, (void *)0x00000000, (void *)0xC5E7E26D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409B44[44] = {
    (void *)0x452E95A6, (void *)0x00000000, (void *)0xC594B98F, (void *)0x00000001,
    (void *)0x451F8EB0, (void *)0x00000000, (void *)0xC5AF1C19, (void *)0x00000001,
    (void *)0x4530DD5C, (void *)0x00000000, (void *)0xC5951462, (void *)0x00000001,
    (void *)0x452252A8, (void *)0x00000000, (void *)0xC5AF6BD5, (void *)0x00000001,
    (void *)0x454302C9, (void *)0x00000000, (void *)0xC56BF86F, (void *)0x00000001,
    (void *)0x4540440C, (void *)0x00000000, (void *)0xC56A3BE3, (void *)0x00000001,
    (void *)0x437E63C3, (void *)0x00000000, (void *)0xC449E936, (void *)0x00000001,
    (void *)0x458D6560, (void *)0x00000000, (void *)0xC4DEF0FE, (void *)0x00000001,
    (void *)0x439A5574, (void *)0x00000000, (void *)0xC44CC2A0, (void *)0x00000001,
    (void *)0x458EB375, (void *)0x00000000, (void *)0xC4DEF51F, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409BF4[44] = {
    (void *)0x43CFE22D, (void *)0x00000000, (void *)0xC50159C3, (void *)0x00000001,
    (void *)0x43B6D3DA, (void *)0x00000000, (void *)0xC4FDA581, (void *)0x00000001,
    (void *)0x439DFC6A, (void *)0x00000000, (void *)0xC4F93560, (void *)0x00000001,
    (void *)0x43B159E2, (void *)0x00000000, (void *)0x45086200, (void *)0x00000001,
    (void *)0x43E82296, (void *)0x00000000, (void *)0x450A444E, (void *)0x00000001,
    (void *)0x44104CAF, (void *)0x00000000, (void *)0x450AA6C9, (void *)0x00000001,
    (void *)0x4445DC58, (void *)0x00000000, (void *)0x4506C273, (void *)0x00000001,
    (void *)0x4387B405, (void *)0x00000000, (void *)0xC4F487AE, (void *)0x00000001,
    (void *)0x442DA842, (void *)0x00000000, (void *)0x4509EB3F, (void *)0x00000001,
    (void *)0x436E6100, (void *)0x00000000, (void *)0xC4EEF9DB, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409CA4[44] = {
    (void *)0x449A7344, (void *)0x00000000, (void *)0xC2502C10, (void *)0x00000001,
    (void *)0x4497362D, (void *)0x00000000, (void *)0x4105F264, (void *)0x00000001,
    (void *)0x44945971, (void *)0x00000000, (void *)0x428EFBA3, (void *)0x00000001,
    (void *)0x434E7EE0, (void *)0x00000000, (void *)0x4502FBF0, (void *)0x00000001,
    (void *)0x43CD3176, (void *)0x00000000, (void *)0x4509FDD3, (void *)0x00000001,
    (void *)0x4396636E, (void *)0x00000000, (void *)0x45072CD9, (void *)0x00000001,
    (void *)0x4401DB28, (void *)0x00000000, (void *)0x450B6ECD, (void *)0x00000001,
    (void *)0x450233A6, (void *)0x00000000, (void *)0xC57BF19E, (void *)0x00000001,
    (void *)0x450D1F81, (void *)0x00000000, (void *)0xC578CFAA, (void *)0x00000001,
    (void *)0x45083B7D, (void *)0x00000000, (void *)0xC57A8C98, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409D54[44] = {
    (void *)0x444EF59D, (void *)0x00000000, (void *)0x42523E8C, (void *)0x00000001,
    (void *)0x444F76AE, (void *)0x00000000, (void *)0xC208C32A, (void *)0x00000001,
    (void *)0x4292D312, (void *)0x00000000, (void *)0xC4BCDBAE, (void *)0x00000001,
    (void *)0x42946E1F, (void *)0x00000000, (void *)0xC4B69754, (void *)0x00000001,
    (void *)0x43A91168, (void *)0x00000000, (void *)0x44D88E66, (void *)0x00000001,
    (void *)0x4411088D, (void *)0x00000000, (void *)0x44D68DF4, (void *)0x00000001,
    (void *)0x444E4ACE, (void *)0x00000000, (void *)0xC2B416F7, (void *)0x00000001,
    (void *)0x4383936B, (void *)0x00000000, (void *)0x44D5BA5E, (void *)0x00000001,
    (void *)0x43FB8A2A, (void *)0x00000000, (void *)0x44D931B2, (void *)0x00000001,
    (void *)0x444E0874, (void *)0x00000000, (void *)0xC31E180A, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409E04[44] = {
    (void *)0x44233568, (void *)0x00000000, (void *)0x43E0FF7D, (void *)0x00000001,
    (void *)0xC591C535, (void *)0x00000000, (void *)0xC5129B06, (void *)0x00000001,
    (void *)0xC5918917, (void *)0x00000000, (void *)0xC508FD50, (void *)0x00000001,
    (void *)0xC5909554, (void *)0x00000000, (void *)0xC5043154, (void *)0x00000001,
    (void *)0xC5913CBE, (void *)0x00000000, (void *)0xC51717DB, (void *)0x00000001,
    (void *)0xC591DA7D, (void *)0x00000000, (void *)0xC50D6D91, (void *)0x00000001,
    (void *)0xC5035D71, (void *)0x00000000, (void *)0xC4785AD7, (void *)0x00000001,
    (void *)0x442B49F7, (void *)0x00000000, (void *)0x43D985F4, (void *)0x00000001,
    (void *)0x441D0FFE, (void *)0x00000000, (void *)0x43CCB1FF, (void *)0x00000001,
    (void *)0x442382DB, (void *)0x00000000, (void *)0x43C4815F, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409EB4[44] = {
    (void *)0x44C6307B, (void *)0x00000000, (void *)0xC4B19E4E, (void *)0x00000001,
    (void *)0x4488E256, (void *)0x00000000, (void *)0x45013DA2, (void *)0x00000001,
    (void *)0x44CE3981, (void *)0x00000000, (void *)0xC4AA6506, (void *)0x00000001,
    (void *)0x44932548, (void *)0x00000000, (void *)0x4501D8FE, (void *)0x00000001,
    (void *)0xC37F9958, (void *)0x00000000, (void *)0xC4F22C31, (void *)0x00000001,
    (void *)0xC48083C7, (void *)0x00000000, (void *)0x44F0E4E5, (void *)0x00000001,
    (void *)0xC34A81CB, (void *)0x00000000, (void *)0xC4EE1F2B, (void *)0x00000001,
    (void *)0xC4878179, (void *)0x00000000, (void *)0x44E5BE4E, (void *)0x00000001,
    (void *)0x44C7650E, (void *)0x00000000, (void *)0xC4090F57, (void *)0x00000001,
    (void *)0x44CE2800, (void *)0x00000000, (void *)0xC419DCE0, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_80409F64[44] = {
    (void *)0x4526610A, (void *)0x00000000, (void *)0xC4B613DF, (void *)0x00000001,
    (void *)0xC3940AA0, (void *)0x00000000, (void *)0xC4FAA062, (void *)0x00000001,
    (void *)0x45287133, (void *)0x00000000, (void *)0xC487A029, (void *)0x00000001,
    (void *)0x43FF70E5, (void *)0x00000000, (void *)0x4513B273, (void *)0x00000001,
    (void *)0x43A89604, (void *)0x00000000, (void *)0x450A3A73, (void *)0x00000001,
    (void *)0xC34A81CB, (void *)0x00000000, (void *)0xC4EE1F2B, (void *)0x00000001,
    (void *)0x43D14168, (void *)0x00000000, (void *)0x450EC1D3, (void *)0x00000001,
    (void *)0x4525887F, (void *)0x00000000, (void *)0xC43A38F7, (void *)0x00000001,
    (void *)0x45216287, (void *)0x00000000, (void *)0xC53D23D7, (void *)0x00000001,
    (void *)0x45235400, (void *)0x00000000, (void *)0xC5429737, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A014[44] = {
    (void *)0xC574993F, (void *)0x00000000, (void *)0x4525CF8D, (void *)0x00000001,
    (void *)0xC5748B2F, (void *)0x00000000, (void *)0x45205B68, (void *)0x00000001,
    (void *)0xC5BCDFBE, (void *)0x00000000, (void *)0xC49F6558, (void *)0x00000001,
    (void *)0xC5B9C33B, (void *)0x00000000, (void *)0xC4A2F127, (void *)0x00000001,
    (void *)0xC56A867F, (void *)0x00000000, (void *)0x45BAC6F0, (void *)0x00000001,
    (void *)0xC56CAC7F, (void *)0x00000000, (void *)0x45B70864, (void *)0x00000001,
    (void *)0xC5762985, (void *)0x00000000, (void *)0x45015CBC, (void *)0x00000001,
    (void *)0xC575FAE5, (void *)0x00000000, (void *)0x44F4EAE1, (void *)0x00000001,
    (void *)0xC57412A0, (void *)0x00000000, (void *)0x44B56189, (void *)0x00000001,
    (void *)0xC57429A6, (void *)0x00000000, (void *)0x44AAB2D1, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A0C4[44] = {
    (void *)0xC5B827D3, (void *)0x00000000, (void *)0xC166FEE5, (void *)0x00000001,
    (void *)0xC545E354, (void *)0x00000000, (void *)0x440549C1, (void *)0x00000001,
    (void *)0xC5AE3864, (void *)0x00000000, (void *)0x448A8614, (void *)0x00000001,
    (void *)0xC5AF617D, (void *)0x00000000, (void *)0x449B6010, (void *)0x00000001,
    (void *)0xC5A6E044, (void *)0x00000000, (void *)0x4531F55C, (void *)0x00000001,
    (void *)0xC5B76A48, (void *)0x00000000, (void *)0xC2F574F1, (void *)0x00000001,
    (void *)0xC5A9E0C1, (void *)0x00000000, (void *)0x4529FEC9, (void *)0x00000001,
    (void *)0xC5B73B04, (void *)0x00000000, (void *)0x42EDF382, (void *)0x00000001,
    (void *)0xC543E1CF, (void *)0x00000000, (void *)0x441CD5B9, (void *)0x00000001,
    (void *)0xC5AF7DFC, (void *)0x00000000, (void *)0x4492CA35, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A174[44] = {
    (void *)0xC3252B5E, (void *)0x00000000, (void *)0xC5960814, (void *)0x00000001,
    (void *)0xC2D828CE, (void *)0x00000000, (void *)0xC5936E27, (void *)0x00000001,
    (void *)0xC2A5A27A, (void *)0x00000000, (void *)0xC590D310, (void *)0x00000001,
    (void *)0x43AE6646, (void *)0x00000000, (void *)0xC5577D50, (void *)0x00000001,
    (void *)0x43B88F2E, (void *)0x00000000, (void *)0xC559DE73, (void *)0x00000001,
    (void *)0x43888319, (void *)0x00000000, (void *)0x44C5BF5C, (void *)0x00000001,
    (void *)0x440C25BE, (void *)0x00000000, (void *)0x44A8CAF2, (void *)0x00000001,
    (void *)0x43FB801D, (void *)0x00000000, (void *)0x44B1A656, (void *)0x00000001,
    (void *)0x43DB77C8, (void *)0x00000000, (void *)0x44B9AC52, (void *)0x00000001,
    (void *)0x43B7D13B, (void *)0x00000000, (void *)0x44C07F33, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A224[44] = {
    (void *)0x443A47F6, (void *)0x00000000, (void *)0xC54CB4EE, (void *)0x00000001,
    (void *)0x44218EA0, (void *)0x00000000, (void *)0xC54FB7B2, (void *)0x00000001,
    (void *)0x44537C54, (void *)0x00000000, (void *)0xC549EC8F, (void *)0x00000001,
    (void *)0x43888319, (void *)0x00000000, (void *)0x44C5BF5C, (void *)0x00000001,
    (void *)0x43FB801D, (void *)0x00000000, (void *)0x44B1A656, (void *)0x00000001,
    (void *)0x43DB77C8, (void *)0x00000000, (void *)0x44B9AC52, (void *)0x00000001,
    (void *)0x43B7D13B, (void *)0x00000000, (void *)0x44C07F33, (void *)0x00000001,
    (void *)0x44F4A22D, (void *)0x00000000, (void *)0xC41ABB23, (void *)0x00000001,
    (void *)0x44E62312, (void *)0x00000000, (void *)0xC3EBD564, (void *)0x00000001,
    (void *)0x4500AB9E, (void *)0x00000000, (void *)0xC43B9422, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A2D4[44] = {
    (void *)0xC464E735, (void *)0x00000000, (void *)0xC59BFFF8, (void *)0x00000001,
    (void *)0xC54935A6, (void *)0x00000000, (void *)0xC5C09F85, (void *)0x00000001,
    (void *)0xC43AB1B5, (void *)0x00000000, (void *)0xC598A01B, (void *)0x00000001,
    (void *)0xC4D04F44, (void *)0x00000000, (void *)0x42340120, (void *)0x00000001,
    (void *)0xC54E3C2D, (void *)0x00000000, (void *)0xC5BF0A33, (void *)0x00000001,
    (void *)0xC4B74323, (void *)0x00000000, (void *)0x423F649C, (void *)0x00000001,
    (void *)0xC40B0457, (void *)0x00000000, (void *)0xC59580E5, (void *)0x00000001,
    (void *)0xC552AF79, (void *)0x00000000, (void *)0xC5BD2187, (void *)0x00000001,
    (void *)0xC4EA3723, (void *)0x00000000, (void *)0x423FC546, (void *)0x00000001,
    (void *)0xC3B59910, (void *)0x00000000, (void *)0xC5921E6D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A384[44] = {
    (void *)0xC56F46D1, (void *)0x00000000, (void *)0xC5A13E8F, (void *)0x00000001,
    (void *)0x46125E63, (void *)0x00000000, (void *)0xC5C3E668, (void *)0x00000001,
    (void *)0x4607B61E, (void *)0x00000000, (void *)0xC4BBCBCF, (void *)0x00000001,
    (void *)0x45F34D1F, (void *)0x00000000, (void *)0xC568706F, (void *)0x00000001,
    (void *)0x4608666F, (void *)0x00000000, (void *)0xC4BC1B1B, (void *)0x00000001,
    (void *)0xC571986F, (void *)0x00000000, (void *)0xC5A15D8F, (void *)0x00000001,
    (void *)0x45F472A4, (void *)0x00000000, (void *)0xC56C331B, (void *)0x00000001,
    (void *)0x46079B92, (void *)0x00000000, (void *)0xC4B774EE, (void *)0x00000001,
    (void *)0x460848BD, (void *)0x00000000, (void *)0xC4B7ED1F, (void *)0x00000001,
    (void *)0x4610C42A, (void *)0x00000000, (void *)0xC5C2E91B, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A434[44] = {
    (void *)0xC5675E93, (void *)0x00000000, (void *)0xC64985A4, (void *)0x00000001,
    (void *)0xC49E50B4, (void *)0x00000000, (void *)0xC5E32FE9, (void *)0x00000001,
    (void *)0xC49C0DDB, (void *)0x00000000, (void *)0xC5E00760, (void *)0x00000001,
    (void *)0xC499A3BE, (void *)0x00000000, (void *)0xC5DCB352, (void *)0x00000001,
    (void *)0xC56447CF, (void *)0x00000000, (void *)0xC649F9C3, (void *)0x00000001,
    (void *)0xC55575F4, (void *)0x00000000, (void *)0xC6849038, (void *)0x00000001,
    (void *)0xC551E242, (void *)0x00000000, (void *)0xC6847CE6, (void *)0x00000001,
    (void *)0xC4942312, (void *)0x00000000, (void *)0xC699ECD7, (void *)0x00000001,
    (void *)0xC4A71D50, (void *)0x00000000, (void *)0xC697EA8F, (void *)0x00000001,
    (void *)0xC4C2ED1F, (void *)0x00000000, (void *)0xC696AA3D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A4E4[44] = {
    (void *)0x433631FF, (void *)0x00000000, (void *)0xC617CD08, (void *)0x00000001,
    (void *)0x4335512D, (void *)0x00000000, (void *)0xC619A814, (void *)0x00000001,
    (void *)0x435C2AF5, (void *)0x00000000, (void *)0xC617D672, (void *)0x00000001,
    (void *)0x435F59C1, (void *)0x00000000, (void *)0xC619A8B5, (void *)0x00000001,
    (void *)0xC5C3BA91, (void *)0x00000000, (void *)0xC644AAE1, (void *)0x00000001,
    (void *)0xC5C1744A, (void *)0x00000000, (void *)0xC64625B8, (void *)0x00000001,
    (void *)0xC5BEF568, (void *)0x00000000, (void *)0xC647A452, (void *)0x00000001,
    (void *)0xC5B70510, (void *)0x00000000, (void *)0xC64B5100, (void *)0x00000001,
    (void *)0xC5BCA74A, (void *)0x00000000, (void *)0xC648F1C3, (void *)0x00000001,
    (void *)0xC5BA08AE, (void *)0x00000000, (void *)0xC64A3014, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A594[44] = {
    (void *)0x458E0D79, (void *)0x00000000, (void *)0xC5D0336A, (void *)0x00000001,
    (void *)0x458DC0C3, (void *)0x00000000, (void *)0xC5D2D417, (void *)0x00000001,
    (void *)0x443B0924, (void *)0x00000000, (void *)0xC5E02C48, (void *)0x00000001,
    (void *)0x458F8C5A, (void *)0x00000000, (void *)0xC5D04ED5, (void *)0x00000001,
    (void *)0x458F5BBA, (void *)0x00000000, (void *)0xC5D316CB, (void *)0x00000001,
    (void *)0x444F7F96, (void *)0x00000000, (void *)0xC5E43221, (void *)0x00000001,
    (void *)0x441834DA, (void *)0x00000000, (void *)0xC4B39979, (void *)0x00000001,
    (void *)0x4418673A, (void *)0x00000000, (void *)0xC4C4493F, (void *)0x00000001,
    (void *)0x4417E75B, (void *)0x00000000, (void *)0xC4D27968, (void *)0x00000001,
    (void *)0x4470C8B8, (void *)0x00000000, (void *)0xC5E7E26D, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A644[44] = {
    (void *)0x452E95A6, (void *)0x00000000, (void *)0xC594B98F, (void *)0x00000001,
    (void *)0x451F8EB0, (void *)0x00000000, (void *)0xC5AF1C19, (void *)0x00000001,
    (void *)0x4530DD5C, (void *)0x00000000, (void *)0xC5951462, (void *)0x00000001,
    (void *)0x452252A8, (void *)0x00000000, (void *)0xC5AF6BD5, (void *)0x00000001,
    (void *)0x454302C9, (void *)0x00000000, (void *)0xC56BF86F, (void *)0x00000001,
    (void *)0x4540440C, (void *)0x00000000, (void *)0xC56A3BE3, (void *)0x00000001,
    (void *)0x437E63C3, (void *)0x00000000, (void *)0xC449E936, (void *)0x00000001,
    (void *)0x458D6560, (void *)0x00000000, (void *)0xC4DEF0FE, (void *)0x00000001,
    (void *)0x439A5574, (void *)0x00000000, (void *)0xC44CC2A0, (void *)0x00000001,
    (void *)0x458EB375, (void *)0x00000000, (void *)0xC4DEF51F, (void *)0x00000001,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000002,
};
void *RaceScene_GetPerspFovyForCup_data_8040A6F4[6] = {
    (void *)0xC3285D11, (void *)0xC3285D11, (void *)0x44290A62, (void *)0x42B5FA8B,
    (void *)0xC192E0DF, (void *)0x4429099E,
};
void *RaceScene_GetPerspFovyForCup_data_8040A70C[6] = {
    (void *)0xC3285CFB, (void *)0xC199CDD3, (void *)0x4418CA30, (void *)0x42B5FAF5,
    (void *)0xC19903BF, (void *)0x4418C9A4,
};
void *RaceScene_GetPerspFovyForCup_data_8040A724[24] = {
    (void *)0x41F00000, (void *)0x00000000, (void *)0x449B0000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0x44A14000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0x44A78000, (void *)0xC1F00000, (void *)0x00000000, (void *)0x44ADC000,
    (void *)0x41F00000, (void *)0x00000000, (void *)0x44B40000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0x44BA4000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0x44C08000, (void *)0xC1F00000, (void *)0x00000000, (void *)0x44C6C000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A784[24] = {
    (void *)0x41F00000, (void *)0x00000000, (void *)0xC2200000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0xC2B40000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0xC30C0000, (void *)0xC1F00000, (void *)0x00000000, (void *)0xC33E0000,
    (void *)0x41F00000, (void *)0x00000000, (void *)0xC3700000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0xC3910000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0xC3AA0000, (void *)0xC1F00000, (void *)0x00000000, (void *)0xC3C30000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A7E4[6] = {
    (void *)0xC37A0000, (void *)0x00000000, (void *)0x43960000, (void *)0x437A0000,
    (void *)0x00000000, (void *)0x43960000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A7FC[6] = {
    (void *)0xC37A0000, (void *)0x00000000, (void *)0x43660000, (void *)0x437A0000,
    (void *)0x00000000, (void *)0x43660000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A814[24] = {
    (void *)0x41D80000, (void *)0x00000000, (void *)0x44188000, (void *)0xC2040000,
    (void *)0x00000000, (void *)0x44250000, (void *)0x41D80000, (void *)0x00000000,
    (void *)0x44318000, (void *)0xC2040000, (void *)0x00000000, (void *)0x443E0000,
    (void *)0x41D80000, (void *)0x00000000, (void *)0x444A8000, (void *)0xC2040000,
    (void *)0x00000000, (void *)0x44570000, (void *)0x41D80000, (void *)0x00000000,
    (void *)0x44638000, (void *)0xC2040000, (void *)0x00000000, (void *)0x44700000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A874[24] = {
    (void *)0xC2040000, (void *)0x00000000, (void *)0xC1F00000, (void *)0x41D80000,
    (void *)0x00000000, (void *)0xC2A00000, (void *)0xC2040000, (void *)0x00000000,
    (void *)0xC3020000, (void *)0x41D80000, (void *)0x00000000, (void *)0xC3340000,
    (void *)0xC2040000, (void *)0x00000000, (void *)0xC3660000, (void *)0x41D80000,
    (void *)0x00000000, (void *)0xC38C0000, (void *)0xC2040000, (void *)0x00000000,
    (void *)0xC3A50000, (void *)0x41D80000, (void *)0x00000000, (void *)0xC3BE0000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A8D4[6] = {
    (void *)0xC3160000, (void *)0x00000000, (void *)0xC3E10000, (void *)0x43160000,
    (void *)0x00000000, (void *)0xC3E10000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A8EC[6] = {
    (void *)0xC3160000, (void *)0x00000000, (void *)0xC3FA0000, (void *)0x43160000,
    (void *)0x00000000, (void *)0xC3FA0000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A904[24] = {
    (void *)0x41F00000, (void *)0x00000000, (void *)0xC38C0000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0xC3660000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0xC3340000, (void *)0xC1F00000, (void *)0x00000000, (void *)0xC3020000,
    (void *)0x41F00000, (void *)0x00000000, (void *)0xC2A00000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0xC1F00000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0x42A00000, (void *)0xC1F00000, (void *)0x00000000, (void *)0x43020000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A964[24] = {
    (void *)0x41F00000, (void *)0x00000000, (void *)0xC4278000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0xC4340000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0xC4408000, (void *)0xC1F00000, (void *)0x00000000, (void *)0xC44D0000,
    (void *)0x41F00000, (void *)0x00000000, (void *)0xC4598000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0xC4660000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0x4485C000, (void *)0xC1F00000, (void *)0x00000000, (void *)0x448C0000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A9C4[6] = {
    (void *)0xC3960000, (void *)0x00000000, (void *)0xC4B04000, (void *)0x43960000,
    (void *)0x00000000, (void *)0xC4B04000,
};
void *RaceScene_GetPerspFovyForCup_data_8040A9DC[6] = {
    (void *)0xC5814000, (void *)0x00000000, (void *)0xC56F4000, (void *)0xC55F2000,
    (void *)0x00000000, (void *)0xC5739800,
};
void *RaceScene_GetPerspFovyForCup_data_8040A9F4[6] = {
    (void *)0xC3960000, (void *)0x00000000, (void *)0xC4B72000, (void *)0x43960000,
    (void *)0x00000000, (void *)0xC4B72000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AA0C[6] = {
    (void *)0xC580719A, (void *)0x00000000, (void *)0xC567A19A, (void *)0xC55E2800,
    (void *)0x00000000, (void *)0xC56EF800,
};
void *RaceScene_GetPerspFovyForCup_data_8040AA24[24] = {
    (void *)0x41F00000, (void *)0x00000000, (void *)0xC47F0000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0xC4728000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0xC4660000, (void *)0xC1F00000, (void *)0x00000000, (void *)0xC4598000,
    (void *)0x41F00000, (void *)0x00000000, (void *)0xC44D0000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0xC4408000, (void *)0xC1F00000, (void *)0x00000000,
    (void *)0xC4408000, (void *)0xC1F00000, (void *)0x00000000, (void *)0xC4408000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AA84[24] = {
    (void *)0xC5730000, (void *)0x00000000, (void *)0xC582B000, (void *)0xC56F4000,
    (void *)0x00000000, (void *)0xC5844000, (void *)0xC5730000, (void *)0x00000000,
    (void *)0xC585D000, (void *)0xC56F4000, (void *)0x00000000, (void *)0xC5876000,
    (void *)0xC5730000, (void *)0x00000000, (void *)0xC588F000, (void *)0xC56F4000,
    (void *)0x00000000, (void *)0xC58A8000, (void *)0xC56F4000, (void *)0x00000000,
    (void *)0xC58A8000, (void *)0x461C4000, (void *)0x00000000, (void *)0x44548000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AAE4[24] = {
    (void *)0xC1F00000, (void *)0x00000000, (void *)0xC4E82000, (void *)0x41F00000,
    (void *)0x00000000, (void *)0xC4EE6000, (void *)0xC1F00000, (void *)0x00000000,
    (void *)0xC4F4A000, (void *)0x41F00000, (void *)0x00000000, (void *)0xC4FAE000,
    (void *)0xC1F00000, (void *)0x00000000, (void *)0xC5009000, (void *)0x41F00000,
    (void *)0x00000000, (void *)0xC503B000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0xC503B000, (void *)0x41F00000, (void *)0x00000000, (void *)0xC503B000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AB44[24] = {
    (void *)0xC5636800, (void *)0x00000000, (void *)0xC5542000, (void *)0xC5658E66,
    (void *)0x00000000, (void *)0xC54FBE66, (void *)0xC560DCCD, (void *)0x00000000,
    (void *)0xC54E699A, (void *)0xC56304CD, (void *)0x00000000, (void *)0xC54A0800,
    (void *)0xC55E519A, (void *)0x00000000, (void *)0xC548B4CD, (void *)0xC560799A,
    (void *)0x00000000, (void *)0xC5445333, (void *)0xC560799A, (void *)0x00000000,
    (void *)0xC5445333, (void *)0x461C4000, (void *)0x00000000, (void *)0x44548000,
};
void *RaceScene_GetPerspFovyForCup_data_8040ABA4[6] = {
    (void *)0xC4A46000, (void *)0x00000000, (void *)0x4466E000, (void *)0xC470C000,
    (void *)0x00000000, (void *)0x4466E000,
};
void *RaceScene_GetPerspFovyForCup_data_8040ABBC[6] = {
    (void *)0xC4A46000, (void *)0x00000000, (void *)0x44568000, (void *)0xC470C000,
    (void *)0x00000000, (void *)0x44568000,
};
void *RaceScene_GetPerspFovyForCup_data_8040ABD4[24] = {
    (void *)0xC489C000, (void *)0x00000000, (void *)0x4484C000, (void *)0xC4934000,
    (void *)0x00000000, (void *)0x448B0000, (void *)0xC489C000, (void *)0x00000000,
    (void *)0x44914000, (void *)0xC4934000, (void *)0x00000000, (void *)0x44978000,
    (void *)0xC489C000, (void *)0x00000000, (void *)0x449DC000, (void *)0xC4934000,
    (void *)0x00000000, (void *)0x44A40000, (void *)0xC489C000, (void *)0x00000000,
    (void *)0x44708000, (void *)0xC4934000, (void *)0x00000000, (void *)0x447D0000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AC34[24] = {
    (void *)0xC4934000, (void *)0x00000000, (void *)0x44340000, (void *)0xC489C000,
    (void *)0x00000000, (void *)0x44278000, (void *)0xC4934000, (void *)0x00000000,
    (void *)0x441B0000, (void *)0xC489C000, (void *)0x00000000, (void *)0x440E8000,
    (void *)0xC4934000, (void *)0x00000000, (void *)0x44020000, (void *)0xC489C000,
    (void *)0x00000000, (void *)0x43EB0000, (void *)0xC4934000, (void *)0x00000000,
    (void *)0x444D0000, (void *)0xC489C000, (void *)0x00000000, (void *)0x44408000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AC94[6] = {
    (void *)0x4596F000, (void *)0x00000000, (void *)0x44849000, (void *)0x45A3FC00,
    (void *)0x00000000, (void *)0x44849000,
};
void *RaceScene_GetPerspFovyForCup_data_8040ACAC[6] = {
    (void *)0x4596F000, (void *)0x00000000, (void *)0x4469E000, (void *)0x45A3FC00,
    (void *)0x00000000, (void *)0x4469E000,
};
void *RaceScene_GetPerspFovyForCup_data_8040ACC4[24] = {
    (void *)0x459D2400, (void *)0x00000000, (void *)0x44A68000, (void *)0x459ABC00,
    (void *)0x00000000, (void *)0x44ACC000, (void *)0x459D2400, (void *)0x00000000,
    (void *)0x44B30000, (void *)0x459ABC00, (void *)0x00000000, (void *)0x44B94000,
    (void *)0x459D2400, (void *)0x00000000, (void *)0x44BF8000, (void *)0x459ABC00,
    (void *)0x00000000, (void *)0x44C5C000, (void *)0x459D2400, (void *)0x00000000,
    (void *)0x44CC0000, (void *)0x459ABC00, (void *)0x00000000, (void *)0x44D24000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AD24[24] = {
    (void *)0x459AB000, (void *)0x00000000, (void *)0x44230000, (void *)0x459D1800,
    (void *)0x00000000, (void *)0x4417C000, (void *)0x459AB000, (void *)0x00000000,
    (void *)0x440B4000, (void *)0x459D1800, (void *)0x00000000, (void *)0x43FD8000,
    (void *)0x459AB000, (void *)0x00000000, (void *)0x43E20000, (void *)0x459D1800,
    (void *)0x00000000, (void *)0x43C90000, (void *)0x459AB000, (void *)0x00000000,
    (void *)0x43B00000, (void *)0x459E0800, (void *)0x00000000, (void *)0x43970000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AD84[6] = {
    (void *)0xC4312000, (void *)0x00000000, (void *)0xC524B000, (void *)0xC38B4000,
    (void *)0x00000000, (void *)0xC524B000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AD9C[6] = {
    (void *)0xC4312000, (void *)0x00000000, (void *)0xC5375000, (void *)0xC38B4000,
    (void *)0x00000000, (void *)0xC5375000,
};
void *RaceScene_GetPerspFovyForCup_data_8040ADB4[24] = {
    (void *)0xC3E7C000, (void *)0x00000000, (void *)0xC5157000, (void *)0xC402E000,
    (void *)0x00000000, (void *)0xC5125000, (void *)0xC3E7C000, (void *)0x00000000,
    (void *)0xC50F3000, (void *)0xC402E000, (void *)0x00000000, (void *)0xC50C1000,
    (void *)0xC3E7C000, (void *)0x00000000, (void *)0xC508F000, (void *)0xC402E000,
    (void *)0x00000000, (void *)0xC505D000, (void *)0xC3E7C000, (void *)0x00000000,
    (void *)0xC502B000, (void *)0xC402E000, (void *)0x00000000, (void *)0xC4FF2000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AE14[24] = {
    (void *)0xC402E000, (void *)0x00000000, (void *)0xC5469000, (void *)0xC3E7C000,
    (void *)0x00000000, (void *)0xC549B000, (void *)0xC402E000, (void *)0x00000000,
    (void *)0xC54CD000, (void *)0xC3E7C000, (void *)0x00000000, (void *)0xC54FF000,
    (void *)0xC402E000, (void *)0x00000000, (void *)0xC5531000, (void *)0xC3E7C000,
    (void *)0x00000000, (void *)0xC5563000, (void *)0xC402E000, (void *)0x00000000,
    (void *)0xC5595000, (void *)0xC3E7C000, (void *)0x00000000, (void *)0xC55C7000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AE74[7] = {
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AE90[7] = {
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AEAC[6] = {
    (void *)0x43E60000, (void *)0x00000000, (void *)0xC58CA000, (void *)0x44520000,
    (void *)0x00000000, (void *)0xC58CA000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AEC4[6] = {
    (void *)0x43E60000, (void *)0x00000000, (void *)0xC58FC000, (void *)0x44520000,
    (void *)0x00000000, (void *)0xC58FC000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AEDC[24] = {
    (void *)0x441D8000, (void *)0x00000000, (void *)0xC57BE000, (void *)0x440E8000,
    (void *)0x00000000, (void *)0xC578C000, (void *)0x441D8000, (void *)0x00000000,
    (void *)0xC575A000, (void *)0x440E8000, (void *)0x00000000, (void *)0xC5728000,
    (void *)0x441D8000, (void *)0x00000000, (void *)0xC56F6000, (void *)0x440E8000,
    (void *)0x00000000, (void *)0xC56C4000, (void *)0x441D8000, (void *)0x00000000,
    (void *)0xC5692000, (void *)0x440E8000, (void *)0x00000000, (void *)0xC56C4000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AF3C[24] = {
    (void *)0x440E8000, (void *)0x00000000, (void *)0xC59E7000, (void *)0x441D8000,
    (void *)0x00000000, (void *)0xC5A00000, (void *)0x440E8000, (void *)0x00000000,
    (void *)0xC5A19000, (void *)0x441D8000, (void *)0x00000000, (void *)0xC5A32000,
    (void *)0x440E8000, (void *)0x00000000, (void *)0xC5A4B000, (void *)0x441D8000,
    (void *)0x00000000, (void *)0xC5A64000, (void *)0x440E8000, (void *)0x00000000,
    (void *)0xC5A7D000, (void *)0x441D8000, (void *)0x00000000, (void *)0xC5A96000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AF9C[7] = {
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AFB8[7] = {
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AFD4[7] = {
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040AFF0[7] = {
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B00C[6] = {
    (void *)0xC341B5CC, (void *)0x00000000, (void *)0x43EF8C0F, (void *)0x430BDD3E,
    (void *)0x00000000, (void *)0x43F23AF3,
};
void *RaceScene_GetPerspFovyForCup_data_8040B024[3] = {
    (void *)0x44F9C774, (void *)0xC3430000, (void *)0x43E1930E,
};
void *RaceScene_GetPerspFovyForCup_data_8040B030[6] = {
    (void *)0xC37A0000, (void *)0x00000000, (void *)0x432A0000, (void *)0x437A0000,
    (void *)0x00000000, (void *)0x432A0000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B048[3] = {
    (void *)0x41F00000, (void *)0x00000000, (void *)0x439B0000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B054[6] = {
    (void *)0xC37A0000, (void *)0x00000000, (void *)0xC32A0000, (void *)0x437A0000,
    (void *)0x00000000, (void *)0xC32A0000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B06C[3] = {
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B078[14] = {
    (void *)0x00000000, (void *)0xBF800000, (void *)0xBF800000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031BD4C, (void *)lbl_8031BD60, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B0B0[6] = {
    (void *)0xC341B5CC, (void *)0x00000000, (void *)0x43EF8C0F, (void *)0x430BDD3E,
    (void *)0x00000000, (void *)0x43F23AF3,
};
void *RaceScene_GetPerspFovyForCup_data_8040B0C8[3] = {
    (void *)0x00000000, (void *)0x00000000, (void *)0x43B90000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B0D4[6] = {
    (void *)0xC3C80000, (void *)0x00000000, (void *)0xC5CB2000, (void *)0xC4480000,
    (void *)0x00000000, (void *)0xC4BB8000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B0EC[6] = {
    (void *)0xC3C80000, (void *)0x00000000, (void *)0xC4BB8000, (void *)0xC4480000,
    (void *)0x00000000, (void *)0xC5CB2000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B104[3] = {
    (void *)0x44160000, (void *)0x00000000, (void *)0xC4960000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B110[3] = {
    (void *)0x44160000, (void *)0x00000000, (void *)0xC5D48000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B11C[63] = {
    (void *)0x00000000, (void *)0xBF800000, (void *)0xBF800000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031BD7C, (void *)lbl_8031BD90, (void *)0x00000000,
    (void *)0xBF800000, (void *)0xBF800000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031BDAC, (void *)lbl_8031BD90, (void *)0x00000000, (void *)0xBF800000,
    (void *)0xBF800000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031BDC4,
    (void *)lbl_8031BD90, (void *)0x00000000, (void *)0xBF800000, (void *)0xBF800000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031BDD4, (void *)lbl_8031BD90,
    (void *)0x00000000, (void *)0xBF800000, (void *)0xBF800000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031BDE4, (void *)lbl_8031BD90, (void *)0x00000000,
    (void *)0xBF800000, (void *)0xBF800000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031BDF8, (void *)lbl_8031BD90, (void *)0x00000000, (void *)0xBF800000,
    (void *)0xBF800000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031BE0C,
    (void *)lbl_8031BD90, (void *)0x00000000, (void *)0xBF800000, (void *)0xBF800000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031BE1C, (void *)lbl_8031BD90,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *GetCoinSpawnTable_data_8040B218[64] = {
    RaceScene_GetPerspFovyForCup_data_80405CF4, RaceScene_GetPerspFovyForCup_data_804090F4, RaceScene_GetPerspFovyForCup_data_804076F4, RaceScene_GetPerspFovyForCup_data_80409BF4,
    RaceScene_GetPerspFovyForCup_data_80405E94, RaceScene_GetPerspFovyForCup_data_804091A4, RaceScene_GetPerspFovyForCup_data_80407894, RaceScene_GetPerspFovyForCup_data_80409CA4,
    RaceScene_GetPerspFovyForCup_data_80406034, RaceScene_GetPerspFovyForCup_data_80409254, RaceScene_GetPerspFovyForCup_data_80407A34, RaceScene_GetPerspFovyForCup_data_80409D54,
    RaceScene_GetPerspFovyForCup_data_804061D4, RaceScene_GetPerspFovyForCup_data_80409304, RaceScene_GetPerspFovyForCup_data_80407BD4, RaceScene_GetPerspFovyForCup_data_80409E04,
    RaceScene_GetPerspFovyForCup_data_804069F4, RaceScene_GetPerspFovyForCup_data_80409674, RaceScene_GetPerspFovyForCup_data_804083F4, RaceScene_GetPerspFovyForCup_data_8040A174,
    RaceScene_GetPerspFovyForCup_data_80406B94, RaceScene_GetPerspFovyForCup_data_80409724, RaceScene_GetPerspFovyForCup_data_80408594, RaceScene_GetPerspFovyForCup_data_8040A224,
    RaceScene_GetPerspFovyForCup_data_80406D34, RaceScene_GetPerspFovyForCup_data_804097D4, RaceScene_GetPerspFovyForCup_data_80408734, RaceScene_GetPerspFovyForCup_data_8040A2D4,
    RaceScene_GetPerspFovyForCup_data_80406ED4, RaceScene_GetPerspFovyForCup_data_80409884, RaceScene_GetPerspFovyForCup_data_804088D4, RaceScene_GetPerspFovyForCup_data_8040A384,
    RaceScene_GetPerspFovyForCup_data_80406374, RaceScene_GetPerspFovyForCup_data_804093B4, RaceScene_GetPerspFovyForCup_data_80407D74, RaceScene_GetPerspFovyForCup_data_80409EB4,
    RaceScene_GetPerspFovyForCup_data_80406514, RaceScene_GetPerspFovyForCup_data_80409464, RaceScene_GetPerspFovyForCup_data_80407F14, RaceScene_GetPerspFovyForCup_data_80409F64,
    RaceScene_GetPerspFovyForCup_data_804066B4, RaceScene_GetPerspFovyForCup_data_80409514, RaceScene_GetPerspFovyForCup_data_804080B4, RaceScene_GetPerspFovyForCup_data_8040A014,
    RaceScene_GetPerspFovyForCup_data_80406854, RaceScene_GetPerspFovyForCup_data_804095C4, RaceScene_GetPerspFovyForCup_data_80408254, RaceScene_GetPerspFovyForCup_data_8040A0C4,
    RaceScene_GetPerspFovyForCup_data_80407074, RaceScene_GetPerspFovyForCup_data_80409934, RaceScene_GetPerspFovyForCup_data_80408A74, RaceScene_GetPerspFovyForCup_data_8040A434,
    RaceScene_GetPerspFovyForCup_data_80407214, RaceScene_GetPerspFovyForCup_data_804099E4, RaceScene_GetPerspFovyForCup_data_80408C14, RaceScene_GetPerspFovyForCup_data_8040A4E4,
    RaceScene_GetPerspFovyForCup_data_804073B4, RaceScene_GetPerspFovyForCup_data_80409A94, RaceScene_GetPerspFovyForCup_data_80408DB4, RaceScene_GetPerspFovyForCup_data_8040A594,
    RaceScene_GetPerspFovyForCup_data_80407554, RaceScene_GetPerspFovyForCup_data_80409B44, RaceScene_GetPerspFovyForCup_data_80408F54, RaceScene_GetPerspFovyForCup_data_8040A644,
};
void *DebugOverlay_GetCupLabel_data_8040B318[17] = {
    lbl_806D3600, (void *)lbl_8031BE30, (void *)lbl_8031BE3C, (void *)lbl_8031BE48,
    lbl_806D3608, (void *)lbl_8031BE54, lbl_806D3610, lbl_806D3618,
    (void *)lbl_8031BE60, (void *)lbl_8031BE6C, (void *)lbl_8031BE84, (void *)lbl_8031BE98,
    (void *)lbl_8031BEAC, (void *)lbl_8031BEC0, (void *)lbl_8031BED4, (void *)lbl_8031BEE8,
    (void *)lbl_8031BEFC,
};
void *RaceScene_GetPerspFovyForCup_data_8040B35C[6] = {
    (void *)0xC30E0000, (void *)0x00000000, (void *)0x44628000, (void *)0x42A00000,
    (void *)0x00000000, (void *)0x44628000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B374[24] = {
    (void *)0x41F00000, (void *)0x00000000, (void *)0x44848000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0x448AC000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0x44910000, (void *)0xC1F00000, (void *)0x00000000, (void *)0x44974000,
    (void *)0x41F00000, (void *)0x00000000, (void *)0x449D8000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0x44A3C000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0x44AA0000, (void *)0xC1F00000, (void *)0x00000000, (void *)0x44B04000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B3D4[6] = {
    (void *)0xC30E0000, (void *)0x00000000, (void *)0x44628000, (void *)0x42A00000,
    (void *)0x00000000, (void *)0x44628000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B3EC[24] = {
    (void *)0x41F00000, (void *)0x00000000, (void *)0x44848000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0x448AC000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0x44910000, (void *)0xC1F00000, (void *)0x00000000, (void *)0x44974000,
    (void *)0x41F00000, (void *)0x00000000, (void *)0x449D8000, (void *)0xC1F00000,
    (void *)0x00000000, (void *)0x44A3C000, (void *)0x41F00000, (void *)0x00000000,
    (void *)0x44AA0000, (void *)0xC1F00000, (void *)0x00000000, (void *)0x44B04000,
};
void *RaceScene_GetPerspFovyForCup_data_8040B44C[18] = {
    (void *)lbl_8031BF14, (void *)lbl_8031BF30, (void *)lbl_8031BF4C, (void *)lbl_8031BF68,
    (void *)lbl_8031BF88, (void *)lbl_8031BFA8, (void *)lbl_8031BFCC, (void *)lbl_8031BF68,
    (void *)lbl_8031BF88, (void *)lbl_8031BFEC, (void *)lbl_8031C004, (void *)lbl_8031C01C,
    (void *)lbl_8031C03C, (void *)0x00000000, (void *)lbl_8031C058, (void *)lbl_8031C078,
    (void *)lbl_8031C098, (void *)lbl_8031C0B8,
};
void *RaceScene_GetPerspFovyForCup_data_8040B494[18] = {
    (void *)lbl_8031BF14, (void *)lbl_8031BF30, (void *)lbl_8031BF4C, (void *)lbl_8031BF68,
    (void *)lbl_8031BF88, (void *)lbl_8031BFA8, (void *)lbl_8031BFCC, (void *)lbl_8031BF68,
    (void *)lbl_8031BF88, (void *)lbl_8031BFEC, (void *)lbl_8031C004, (void *)lbl_8031C01C,
    (void *)lbl_8031C03C, (void *)0x00000000, (void *)lbl_8031C058, (void *)lbl_8031C078,
    (void *)lbl_8031C098, (void *)lbl_8031C0B8,
};
void *RaceScene_GetPerspFovyForCup_data_8040B4DC[18] = {
    (void *)lbl_8031C0D8, (void *)lbl_8031C0F4, (void *)lbl_8031C110, (void *)lbl_8031C12C,
    (void *)lbl_8031C14C, (void *)lbl_8031C168, (void *)lbl_8031C188, (void *)lbl_8031C12C,
    (void *)lbl_8031C14C, (void *)lbl_8031C1A8, (void *)lbl_8031C1C0, (void *)lbl_8031C1D8,
    (void *)lbl_8031C1F4, (void *)0x00000000, (void *)lbl_8031C210, (void *)lbl_8031C230,
    (void *)lbl_8031C24C, (void *)lbl_8031C26C,
};
void *RaceScene_GetPerspFovyForCup_data_8040B524[18] = {
    (void *)lbl_8031C28C, (void *)lbl_8031C2A8, (void *)lbl_8031C2C4, (void *)lbl_8031C2E0,
    (void *)lbl_8031C2FC, (void *)lbl_8031C318, (void *)lbl_8031C338, (void *)lbl_8031C2E0,
    (void *)lbl_8031C2FC, (void *)lbl_8031C358, (void *)lbl_8031C36C, (void *)lbl_8031C384,
    (void *)lbl_8031C3A0, (void *)0x00000000, (void *)lbl_8031C3BC, (void *)lbl_8031C3D8,
    (void *)lbl_8031C3F4, (void *)lbl_8031C414,
};
void *RaceScene_GetPerspFovyForCup_data_8040B56C[18] = {
    (void *)lbl_8031C430, (void *)lbl_8031C44C, (void *)lbl_8031C468, (void *)lbl_8031C480,
    (void *)lbl_8031C49C, (void *)lbl_8031C4B8, (void *)lbl_8031C4D8, (void *)lbl_8031C480,
    (void *)lbl_8031C49C, (void *)lbl_8031C4F8, (void *)lbl_8031C50C, (void *)lbl_8031C520,
    (void *)lbl_8031C53C, (void *)0x00000000, (void *)lbl_8031C558, (void *)lbl_8031C574,
    (void *)lbl_8031C590, (void *)lbl_8031C5AC,
};
void *RaceScene_GetPerspFovyForCup_data_8040B5B4[18] = {
    (void *)lbl_8031C5C8, (void *)lbl_8031C5E4, (void *)lbl_8031C600, (void *)lbl_8031C61C,
    (void *)lbl_8031C63C, (void *)lbl_8031C658, (void *)lbl_8031C678, (void *)lbl_8031C61C,
    (void *)lbl_8031C63C, (void *)lbl_8031C698, (void *)lbl_8031C6B0, (void *)lbl_8031C6C8,
    (void *)lbl_8031C6E4, (void *)lbl_8031C700, (void *)lbl_8031C718, (void *)lbl_8031C738,
    (void *)lbl_8031C754, (void *)lbl_8031C774,
};
void *RaceScene_GetPerspFovyForCup_data_8040B5FC[18] = {
    (void *)lbl_8031C794, (void *)lbl_8031C7B0, (void *)lbl_8031C7CC, (void *)lbl_8031C7E4,
    (void *)lbl_8031C800, (void *)lbl_8031C81C, (void *)lbl_8031C83C, (void *)lbl_8031C7E4,
    (void *)lbl_8031C800, (void *)lbl_8031C85C, (void *)lbl_8031C870, (void *)lbl_8031C884,
    (void *)lbl_8031C8A0, (void *)0x00000000, (void *)lbl_8031C8BC, (void *)lbl_8031C8D8,
    (void *)lbl_8031C8F4, (void *)lbl_8031C910,
};
void *RaceScene_GetPerspFovyForCup_data_8040B644[18] = {
    (void *)lbl_8031C92C, (void *)lbl_8031C948, (void *)lbl_8031C964, (void *)lbl_8031C97C,
    (void *)lbl_8031C998, (void *)lbl_8031C9B4, (void *)lbl_8031C9D4, (void *)lbl_8031C97C,
    (void *)lbl_8031C998, (void *)lbl_8031C9F4, (void *)lbl_8031CA08, (void *)lbl_8031CA1C,
    (void *)lbl_8031CA38, (void *)0x00000000, (void *)lbl_8031CA54, (void *)lbl_8031CA70,
    (void *)lbl_8031CA8C, (void *)lbl_8031CAA8,
};
void *RaceScene_GetPerspFovyForCup_data_8040B68C[18] = {
    (void *)lbl_8031CAC4, (void *)lbl_8031CAE0, (void *)lbl_8031CAFC, (void *)lbl_8031CB18,
    (void *)lbl_8031CB38, (void *)lbl_8031CB58, (void *)lbl_8031CB7C, (void *)lbl_8031CB18,
    (void *)lbl_8031CB38, (void *)lbl_8031CB9C, (void *)lbl_8031CBB4, (void *)lbl_8031CBCC,
    (void *)lbl_8031CBEC, (void *)0x00000000, (void *)lbl_8031CC08, (void *)lbl_8031CC28,
    (void *)lbl_8031CC48, (void *)lbl_8031CC68,
};
void *Block2[18] = {
    (void *)lbl_8031BF14, (void *)lbl_8031BF30, (void *)lbl_8031BF4C, (void *)lbl_8031BF68,
    (void *)lbl_8031BF88, (void *)lbl_8031BFA8, (void *)lbl_8031BFCC, (void *)lbl_8031BF68,
    (void *)lbl_8031BF88, (void *)lbl_8031BFEC, (void *)lbl_8031C004, (void *)lbl_8031C01C,
    (void *)lbl_8031C03C, (void *)0x00000000, (void *)lbl_8031C058, (void *)lbl_8031C078,
    (void *)lbl_8031C098, (void *)lbl_8031C0B8,
};
void *RaceScene_GetPerspFovyForCup_data_8040B71C[18] = {
    (void *)lbl_8031C0D8, (void *)lbl_8031C0F4, (void *)lbl_8031C110, (void *)lbl_8031C12C,
    (void *)lbl_8031C14C, (void *)lbl_8031C168, (void *)lbl_8031C188, (void *)lbl_8031C12C,
    (void *)lbl_8031C14C, (void *)lbl_8031C1A8, (void *)lbl_8031C1C0, (void *)lbl_8031C1D8,
    (void *)lbl_8031C1F4, (void *)0x00000000, (void *)lbl_8031C210, (void *)lbl_8031C230,
    (void *)lbl_8031C24C, (void *)lbl_8031C26C,
};
void *RaceScene_GetPerspFovyForCup_data_8040B764[18] = {
    (void *)lbl_8031C430, (void *)lbl_8031C44C, (void *)lbl_8031C468, (void *)lbl_8031C480,
    (void *)lbl_8031C49C, (void *)lbl_8031C4B8, (void *)lbl_8031C4D8, (void *)lbl_8031C480,
    (void *)lbl_8031C49C, (void *)lbl_8031C4F8, (void *)lbl_8031C50C, (void *)lbl_8031C520,
    (void *)lbl_8031C53C, (void *)0x00000000, (void *)lbl_8031C558, (void *)lbl_8031C574,
    (void *)lbl_8031C590, (void *)lbl_8031C5AC,
};
void *RaceScene_GetPerspFovyForCup_data_8040B7AC[88] = {
    (void *)lbl_8031C5C8, (void *)lbl_8031C5E4, (void *)lbl_8031C600, (void *)lbl_8031C61C,
    (void *)lbl_8031C63C, (void *)lbl_8031C658, (void *)lbl_8031C678, (void *)lbl_8031C61C,
    (void *)lbl_8031C63C, (void *)lbl_8031C698, (void *)lbl_8031C6B0, (void *)lbl_8031C6C8,
    (void *)lbl_8031C6E4, (void *)lbl_8031C700, (void *)lbl_8031C718, (void *)lbl_8031C738,
    (void *)lbl_8031C754, (void *)lbl_8031C774, (void *)0x00000000, (void *)0xBF800000,
    (void *)0xBF800000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031CC88,
    (void *)lbl_8031CC98, (void *)0x00000000, (void *)0xBF800000, (void *)0xBF800000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031CCB4, (void *)lbl_8031CCC4,
    (void *)0x00000000, (void *)0x42C80000, (void *)0xC4160000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031CCE0, (void *)lbl_8031CCF0, (void *)0x00000000,
    (void *)0x42C80000, (void *)0xC3C80000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031CD0C, (void *)lbl_8031CD20, (void *)0x00000000, (void *)0x42C80000,
    (void *)0xC3C80000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031A08C,
    (void *)lbl_8031CD44, (void *)0x00000000, (void *)0x42C80000, (void *)0xC3C80000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031CD64, (void *)lbl_8031CD74,
    (void *)0x00000000, (void *)0xBF800000, (void *)0xBF800000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031CD94, (void *)lbl_8031CDAC, (void *)0x00000000,
    (void *)0x43480000, (void *)0xC4960000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031CDC8, (void *)lbl_8031CDE4, (void *)0x01000000, (void *)0x42C80000,
    (void *)0xC4960000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031CE04,
    (void *)lbl_8031CE1C, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
};
void *SetCourseParams_data_8040B90C[2346] = {
    (void *)lbl_8031CE38, RaceScene_GetPerspFovyForCup_data_8040B44C, RaceScene_GetPerspFovyForCup_data_8040B44C, RaceScene_GetPerspFovyForCup_data_8040B44C,
    RaceScene_GetPerspFovyForCup_data_8040B44C, (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, RaceScene_GetPerspFovyForCup_data_8040B35C, RaceScene_GetPerspFovyForCup_data_8040B374, (void *)0x43340000,
    (void *)0x00000000, (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, lbl_806D3620, lbl_806D3620, lbl_806D3620,
    lbl_806D3620, RaceScene_GetPerspFovyForCup_data_8040B3D4, RaceScene_GetPerspFovyForCup_data_8040B3EC, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, lbl_806D3620, lbl_806D3620, lbl_806D3620,
    lbl_806D3620, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031CE60, RaceScene_GetPerspFovyForCup_data_8040B44C, RaceScene_GetPerspFovyForCup_data_8040B44C,
    RaceScene_GetPerspFovyForCup_data_8040B44C, RaceScene_GetPerspFovyForCup_data_8040B44C, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)lbl_8031CE48, RaceScene_GetPerspFovyForCup_data_8040B35C, RaceScene_GetPerspFovyForCup_data_8040B374,
    (void *)0x43340000, (void *)lbl_8031CE70, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, lbl_806D3620, lbl_806D3620,
    lbl_806D3620, lbl_806D3620, RaceScene_GetPerspFovyForCup_data_8040B3D4, RaceScene_GetPerspFovyForCup_data_8040B3EC,
    (void *)0x00000000, (void *)lbl_8031CE8C, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)lbl_8031CE48,
    (void *)lbl_8031CE48, (void *)lbl_8031CE48, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, lbl_806D3620, lbl_806D3620,
    lbl_806D3620, lbl_806D3620, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031CEA8, RaceScene_GetPerspFovyForCup_data_8040B494,
    RaceScene_GetPerspFovyForCup_data_8040B494, RaceScene_GetPerspFovyForCup_data_8040B494, RaceScene_GetPerspFovyForCup_data_8040B494, (void *)lbl_8031CEBC,
    (void *)lbl_8031CECC, (void *)lbl_8031CEDC, (void *)lbl_8031CEBC, RaceScene_GetPerspFovyForCup_data_8040A6F4,
    RaceScene_GetPerspFovyForCup_data_8040A724, (void *)0x43340000, (void *)lbl_8031CEEC, (void *)lbl_8031CF08,
    (void *)lbl_8031CF20, (void *)lbl_8031CF38, (void *)lbl_8031CF38, (void *)lbl_8031CF08,
    (void *)lbl_8031CF20, (void *)lbl_8031CF38, (void *)lbl_8031CF38, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80401F74,
    RaceScene_GetPerspFovyForCup_data_80401F74, RaceScene_GetPerspFovyForCup_data_80401F74, RaceScene_GetPerspFovyForCup_data_80401F74, RaceScene_GetPerspFovyForCup_data_80405CF4,
    RaceScene_GetPerspFovyForCup_data_80405CF4, RaceScene_GetPerspFovyForCup_data_80405CF4, RaceScene_GetPerspFovyForCup_data_80405CF4, (void *)lbl_8031CF50,
    (void *)lbl_8031CF50, (void *)lbl_8031CF50, (void *)lbl_8031CF50, RaceScene_GetPerspFovyForCup_data_8040A70C,
    RaceScene_GetPerspFovyForCup_data_8040A784, (void *)0x00000000, (void *)lbl_8031CF68, (void *)lbl_8031CF08,
    (void *)lbl_8031CF20, (void *)lbl_8031CF38, (void *)lbl_8031CF38, (void *)lbl_8031CF08,
    (void *)lbl_8031CF20, (void *)lbl_8031CF38, (void *)lbl_8031CF38, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80403D94,
    RaceScene_GetPerspFovyForCup_data_80403D94, RaceScene_GetPerspFovyForCup_data_80403D94, RaceScene_GetPerspFovyForCup_data_80403D94, RaceScene_GetPerspFovyForCup_data_804076F4,
    RaceScene_GetPerspFovyForCup_data_804076F4, RaceScene_GetPerspFovyForCup_data_804076F4, RaceScene_GetPerspFovyForCup_data_804076F4, (void *)lbl_8031CF50,
    (void *)lbl_8031CF50, (void *)lbl_8031CF50, (void *)lbl_8031CF50, (void *)lbl_8031CF84,
    (void *)lbl_8031CF9C, (void *)lbl_8031CFB4, (void *)lbl_8031CF84, (void *)lbl_8031CFCC,
    RaceScene_GetPerspFovyForCup_data_8040B494, RaceScene_GetPerspFovyForCup_data_8040B494, RaceScene_GetPerspFovyForCup_data_8040B494, RaceScene_GetPerspFovyForCup_data_8040B494,
    (void *)lbl_8031CFE0, (void *)lbl_8031CFF0, (void *)lbl_8031D000, (void *)lbl_8031D010,
    RaceScene_GetPerspFovyForCup_data_8040A6F4, RaceScene_GetPerspFovyForCup_data_8040A724, (void *)0x43340000, (void *)lbl_8031CE70,
    (void *)lbl_8031D028, (void *)lbl_8031D040, (void *)lbl_8031D058, (void *)lbl_8031D058,
    (void *)lbl_8031D028, (void *)lbl_8031D040, (void *)lbl_8031D058, (void *)lbl_8031D058,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    RaceScene_GetPerspFovyForCup_data_804020B4, RaceScene_GetPerspFovyForCup_data_804020B4, RaceScene_GetPerspFovyForCup_data_804020B4, RaceScene_GetPerspFovyForCup_data_804020B4,
    RaceScene_GetPerspFovyForCup_data_80405E94, RaceScene_GetPerspFovyForCup_data_80405E94, RaceScene_GetPerspFovyForCup_data_80405E94, RaceScene_GetPerspFovyForCup_data_80405E94,
    (void *)lbl_8031D070, (void *)lbl_8031D070, (void *)lbl_8031D070, (void *)lbl_8031D070,
    RaceScene_GetPerspFovyForCup_data_8040A70C, RaceScene_GetPerspFovyForCup_data_8040A784, (void *)0x00000000, (void *)lbl_8031CE8C,
    (void *)lbl_8031D028, (void *)lbl_8031D040, (void *)lbl_8031D058, (void *)lbl_8031D058,
    (void *)lbl_8031D028, (void *)lbl_8031D040, (void *)lbl_8031D058, (void *)lbl_8031D058,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    RaceScene_GetPerspFovyForCup_data_80403ED4, RaceScene_GetPerspFovyForCup_data_80403ED4, RaceScene_GetPerspFovyForCup_data_80403ED4, RaceScene_GetPerspFovyForCup_data_80403ED4,
    RaceScene_GetPerspFovyForCup_data_80407894, RaceScene_GetPerspFovyForCup_data_80407894, RaceScene_GetPerspFovyForCup_data_80407894, RaceScene_GetPerspFovyForCup_data_80407894,
    (void *)lbl_8031D070, (void *)lbl_8031D070, (void *)lbl_8031D070, (void *)lbl_8031D070,
    (void *)lbl_8031D084, (void *)lbl_8031D09C, (void *)lbl_8031D0B4, (void *)lbl_8031D084,
    (void *)lbl_8031D0CC, RaceScene_GetPerspFovyForCup_data_8040B4DC, RaceScene_GetPerspFovyForCup_data_8040B4DC, RaceScene_GetPerspFovyForCup_data_8040B4DC,
    RaceScene_GetPerspFovyForCup_data_8040B4DC, (void *)lbl_8031D0E0, (void *)lbl_8031D0F0, (void *)lbl_8031D100,
    (void *)lbl_8031D110, RaceScene_GetPerspFovyForCup_data_8040A7E4, RaceScene_GetPerspFovyForCup_data_8040A814, (void *)0x43340000,
    (void *)lbl_8031D128, (void *)lbl_8031D144, (void *)lbl_8031D15C, (void *)lbl_8031D110,
    (void *)lbl_8031D110, (void *)lbl_8031D144, (void *)lbl_8031D15C, (void *)lbl_8031D110,
    (void *)lbl_8031D110, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_804021F4, RaceScene_GetPerspFovyForCup_data_804021F4, RaceScene_GetPerspFovyForCup_data_804021F4,
    RaceScene_GetPerspFovyForCup_data_804021F4, RaceScene_GetPerspFovyForCup_data_80406034, RaceScene_GetPerspFovyForCup_data_80406034, RaceScene_GetPerspFovyForCup_data_80406034,
    RaceScene_GetPerspFovyForCup_data_80406034, (void *)lbl_8031D174, (void *)lbl_8031D174, (void *)lbl_8031D174,
    (void *)lbl_8031D174, RaceScene_GetPerspFovyForCup_data_8040A7FC, RaceScene_GetPerspFovyForCup_data_8040A874, (void *)0x00000000,
    (void *)lbl_8031D188, (void *)lbl_8031D144, (void *)lbl_8031D15C, (void *)lbl_8031D110,
    (void *)lbl_8031D110, (void *)lbl_8031D144, (void *)lbl_8031D15C, (void *)lbl_8031D110,
    (void *)lbl_8031D110, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_804040A4, RaceScene_GetPerspFovyForCup_data_804040A4, RaceScene_GetPerspFovyForCup_data_804040A4,
    RaceScene_GetPerspFovyForCup_data_804040A4, RaceScene_GetPerspFovyForCup_data_80407A34, RaceScene_GetPerspFovyForCup_data_80407A34, RaceScene_GetPerspFovyForCup_data_80407A34,
    RaceScene_GetPerspFovyForCup_data_80407A34, (void *)lbl_8031D174, (void *)lbl_8031D174, (void *)lbl_8031D174,
    (void *)lbl_8031D174, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031D1A4, RaceScene_GetPerspFovyForCup_data_8040B4DC, RaceScene_GetPerspFovyForCup_data_8040B4DC,
    RaceScene_GetPerspFovyForCup_data_8040B4DC, RaceScene_GetPerspFovyForCup_data_8040B4DC, (void *)lbl_8031D1B8, (void *)lbl_8031D1C8,
    (void *)lbl_8031D1D8, (void *)lbl_8031D1E8, RaceScene_GetPerspFovyForCup_data_8040A7E4, RaceScene_GetPerspFovyForCup_data_8040A814,
    (void *)0x43340000, (void *)lbl_8031D200, (void *)lbl_8031D218, (void *)lbl_8031D230,
    (void *)lbl_8031D1E8, (void *)lbl_8031D1E8, (void *)lbl_8031D218, (void *)lbl_8031D230,
    (void *)lbl_8031D1E8, (void *)lbl_8031D1E8, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80402334, RaceScene_GetPerspFovyForCup_data_80402334,
    RaceScene_GetPerspFovyForCup_data_80402334, RaceScene_GetPerspFovyForCup_data_80402334, RaceScene_GetPerspFovyForCup_data_804061D4, RaceScene_GetPerspFovyForCup_data_804061D4,
    RaceScene_GetPerspFovyForCup_data_804061D4, RaceScene_GetPerspFovyForCup_data_804061D4, (void *)lbl_8031D248, (void *)lbl_8031D248,
    (void *)lbl_8031D248, (void *)lbl_8031D248, RaceScene_GetPerspFovyForCup_data_8040A7FC, RaceScene_GetPerspFovyForCup_data_8040A874,
    (void *)0x00000000, (void *)lbl_8031D25C, (void *)lbl_8031D218, (void *)lbl_8031D230,
    (void *)lbl_8031D1E8, (void *)lbl_8031D1E8, (void *)lbl_8031D218, (void *)lbl_8031D230,
    (void *)lbl_8031D1E8, (void *)lbl_8031D1E8, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_804041E4, RaceScene_GetPerspFovyForCup_data_804041E4,
    RaceScene_GetPerspFovyForCup_data_804041E4, RaceScene_GetPerspFovyForCup_data_804041E4, RaceScene_GetPerspFovyForCup_data_80407BD4, RaceScene_GetPerspFovyForCup_data_80407BD4,
    RaceScene_GetPerspFovyForCup_data_80407BD4, RaceScene_GetPerspFovyForCup_data_80407BD4, (void *)lbl_8031D248, (void *)lbl_8031D248,
    (void *)lbl_8031D248, (void *)lbl_8031D248, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D278, RaceScene_GetPerspFovyForCup_data_8040B524,
    RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524, (void *)lbl_8031D28C,
    (void *)lbl_8031D298, (void *)lbl_8031D298, (void *)lbl_8031D2A4, RaceScene_GetPerspFovyForCup_data_8040A8D4,
    RaceScene_GetPerspFovyForCup_data_8040A904, (void *)0x43340000, (void *)lbl_8031D2B0, (void *)lbl_8031D2C8,
    (void *)lbl_8031D2E0, (void *)lbl_8031D2F8, (void *)lbl_8031D2F8, (void *)lbl_8031D2C8,
    (void *)lbl_8031D2E0, (void *)lbl_8031D2F8, (void *)lbl_8031D2F8, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80402D64,
    RaceScene_GetPerspFovyForCup_data_80402D64, RaceScene_GetPerspFovyForCup_data_80402D64, RaceScene_GetPerspFovyForCup_data_80402D64, RaceScene_GetPerspFovyForCup_data_804069F4,
    RaceScene_GetPerspFovyForCup_data_804069F4, RaceScene_GetPerspFovyForCup_data_804069F4, RaceScene_GetPerspFovyForCup_data_804069F4, (void *)lbl_8031D310,
    (void *)lbl_8031D310, (void *)lbl_8031D310, (void *)lbl_8031D310, RaceScene_GetPerspFovyForCup_data_8040A8EC,
    RaceScene_GetPerspFovyForCup_data_8040A964, (void *)0x00000000, (void *)lbl_8031D324, (void *)lbl_8031D2C8,
    (void *)lbl_8031D2E0, (void *)lbl_8031D2F8, (void *)lbl_8031D2F8, (void *)lbl_8031D2C8,
    (void *)lbl_8031D2E0, (void *)lbl_8031D2F8, (void *)lbl_8031D2F8, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80404CB4,
    RaceScene_GetPerspFovyForCup_data_80404CB4, RaceScene_GetPerspFovyForCup_data_80404CB4, RaceScene_GetPerspFovyForCup_data_80404CB4, RaceScene_GetPerspFovyForCup_data_804083F4,
    RaceScene_GetPerspFovyForCup_data_804083F4, RaceScene_GetPerspFovyForCup_data_804083F4, RaceScene_GetPerspFovyForCup_data_804083F4, (void *)lbl_8031D310,
    (void *)lbl_8031D310, (void *)lbl_8031D310, (void *)lbl_8031D310, (void *)lbl_8031D340,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D340, (void *)lbl_8031D358,
    RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524,
    (void *)lbl_8031D28C, (void *)lbl_8031D298, (void *)lbl_8031D298, (void *)lbl_8031D2A4,
    RaceScene_GetPerspFovyForCup_data_8040A8D4, RaceScene_GetPerspFovyForCup_data_8040A904, (void *)0x43340000, (void *)lbl_8031D36C,
    (void *)lbl_8031D384, (void *)lbl_8031D398, (void *)lbl_8031D3AC, (void *)lbl_8031D3AC,
    (void *)lbl_8031D384, (void *)lbl_8031D398, (void *)lbl_8031D3AC, (void *)lbl_8031D3AC,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    RaceScene_GetPerspFovyForCup_data_80402E64, RaceScene_GetPerspFovyForCup_data_80402E64, RaceScene_GetPerspFovyForCup_data_80402E64, RaceScene_GetPerspFovyForCup_data_80402E64,
    RaceScene_GetPerspFovyForCup_data_80406B94, RaceScene_GetPerspFovyForCup_data_80406B94, RaceScene_GetPerspFovyForCup_data_80406B94, RaceScene_GetPerspFovyForCup_data_80406B94,
    (void *)lbl_8031D3C0, (void *)lbl_8031D3C0, (void *)lbl_8031D3C0, (void *)lbl_8031D3C0,
    RaceScene_GetPerspFovyForCup_data_8040A8EC, RaceScene_GetPerspFovyForCup_data_8040A964, (void *)0x00000000, (void *)lbl_8031D3D4,
    (void *)lbl_8031D384, (void *)lbl_8031D398, (void *)lbl_8031D3AC, (void *)lbl_8031D3AC,
    (void *)lbl_8031D384, (void *)lbl_8031D398, (void *)lbl_8031D3AC, (void *)lbl_8031D3AC,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    RaceScene_GetPerspFovyForCup_data_80404DB4, RaceScene_GetPerspFovyForCup_data_80404DB4, RaceScene_GetPerspFovyForCup_data_80404DB4, RaceScene_GetPerspFovyForCup_data_80404DB4,
    RaceScene_GetPerspFovyForCup_data_80408594, RaceScene_GetPerspFovyForCup_data_80408594, RaceScene_GetPerspFovyForCup_data_80408594, RaceScene_GetPerspFovyForCup_data_80408594,
    (void *)lbl_8031D3C0, (void *)lbl_8031D3C0, (void *)lbl_8031D3C0, (void *)lbl_8031D3C0,
    (void *)lbl_8031D3F0, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D3F0,
    (void *)lbl_8031D408, RaceScene_GetPerspFovyForCup_data_8040B56C, RaceScene_GetPerspFovyForCup_data_8040B56C, RaceScene_GetPerspFovyForCup_data_8040B56C,
    RaceScene_GetPerspFovyForCup_data_8040B56C, (void *)lbl_8031D418, (void *)lbl_8031D418, (void *)lbl_8031D418,
    (void *)lbl_8031D418, RaceScene_GetPerspFovyForCup_data_8040A9C4, RaceScene_GetPerspFovyForCup_data_8040AA24, (void *)0x43340000,
    (void *)lbl_8031D428, (void *)lbl_8031D440, (void *)lbl_8031D440, (void *)lbl_8031D440,
    (void *)lbl_8031D440, (void *)lbl_8031D440, (void *)lbl_8031D440, (void *)lbl_8031D440,
    (void *)lbl_8031D440, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80402FD4, RaceScene_GetPerspFovyForCup_data_80402FD4, RaceScene_GetPerspFovyForCup_data_80402FD4,
    RaceScene_GetPerspFovyForCup_data_80402FD4, RaceScene_GetPerspFovyForCup_data_80406D34, RaceScene_GetPerspFovyForCup_data_80406D34, RaceScene_GetPerspFovyForCup_data_80406D34,
    RaceScene_GetPerspFovyForCup_data_80406D34, (void *)lbl_8031D454, (void *)lbl_8031D468, (void *)lbl_8031D47C,
    (void *)lbl_8031D490, RaceScene_GetPerspFovyForCup_data_8040A9F4, RaceScene_GetPerspFovyForCup_data_8040AAE4, (void *)0x00000000,
    (void *)lbl_8031D4A4, (void *)lbl_8031D440, (void *)lbl_8031D440, (void *)lbl_8031D440,
    (void *)lbl_8031D440, (void *)lbl_8031D440, (void *)lbl_8031D440, (void *)lbl_8031D440,
    (void *)lbl_8031D440, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80404F34, RaceScene_GetPerspFovyForCup_data_80404F34, RaceScene_GetPerspFovyForCup_data_80404F34,
    RaceScene_GetPerspFovyForCup_data_80404F34, RaceScene_GetPerspFovyForCup_data_80408734, RaceScene_GetPerspFovyForCup_data_80408734, RaceScene_GetPerspFovyForCup_data_80408734,
    RaceScene_GetPerspFovyForCup_data_80408734, (void *)lbl_8031D454, (void *)lbl_8031D468, (void *)lbl_8031D47C,
    (void *)lbl_8031D490, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031D4C0, RaceScene_GetPerspFovyForCup_data_8040B56C, RaceScene_GetPerspFovyForCup_data_8040B56C,
    RaceScene_GetPerspFovyForCup_data_8040B56C, RaceScene_GetPerspFovyForCup_data_8040B56C, (void *)lbl_8031D4D0, (void *)lbl_8031D4D0,
    (void *)lbl_8031D4D0, (void *)lbl_8031D4D0, RaceScene_GetPerspFovyForCup_data_8040A9DC, RaceScene_GetPerspFovyForCup_data_8040AA84,
    (void *)0x00000000, (void *)lbl_8031D4E0, (void *)lbl_8031D4F8, (void *)lbl_8031D4F8,
    (void *)lbl_8031D4F8, (void *)lbl_8031D4F8, (void *)lbl_8031D4F8, (void *)lbl_8031D4F8,
    (void *)lbl_8031D4F8, (void *)lbl_8031D4F8, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80403154, RaceScene_GetPerspFovyForCup_data_80403154,
    RaceScene_GetPerspFovyForCup_data_80403154, RaceScene_GetPerspFovyForCup_data_80403154, RaceScene_GetPerspFovyForCup_data_80406ED4, RaceScene_GetPerspFovyForCup_data_80406ED4,
    RaceScene_GetPerspFovyForCup_data_80406ED4, RaceScene_GetPerspFovyForCup_data_80406ED4, (void *)lbl_8031D50C, (void *)lbl_8031D520,
    (void *)lbl_8031D534, (void *)lbl_8031D548, RaceScene_GetPerspFovyForCup_data_8040AA0C, RaceScene_GetPerspFovyForCup_data_8040AB44,
    (void *)0x434C0000, (void *)lbl_8031D55C, (void *)lbl_8031D4F8, (void *)lbl_8031D4F8,
    (void *)lbl_8031D4F8, (void *)lbl_8031D4F8, (void *)lbl_8031D4F8, (void *)lbl_8031D4F8,
    (void *)lbl_8031D4F8, (void *)lbl_8031D4F8, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_804050B4, RaceScene_GetPerspFovyForCup_data_804050B4,
    RaceScene_GetPerspFovyForCup_data_804050B4, RaceScene_GetPerspFovyForCup_data_804050B4, RaceScene_GetPerspFovyForCup_data_804088D4, RaceScene_GetPerspFovyForCup_data_804088D4,
    RaceScene_GetPerspFovyForCup_data_804088D4, RaceScene_GetPerspFovyForCup_data_804088D4, (void *)lbl_8031D50C, (void *)lbl_8031D520,
    (void *)lbl_8031D534, (void *)lbl_8031D548, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D574, RaceScene_GetPerspFovyForCup_data_8040B5B4,
    RaceScene_GetPerspFovyForCup_data_8040B5B4, RaceScene_GetPerspFovyForCup_data_8040B5B4, RaceScene_GetPerspFovyForCup_data_8040B5B4, (void *)lbl_8031D588,
    (void *)lbl_8031D588, (void *)lbl_8031D588, (void *)lbl_8031D598, RaceScene_GetPerspFovyForCup_data_8040ABA4,
    RaceScene_GetPerspFovyForCup_data_8040ABD4, (void *)0x43340000, (void *)lbl_8031D5B0, (void *)lbl_8031D598,
    (void *)lbl_8031D598, (void *)lbl_8031D598, (void *)lbl_8031D598, (void *)lbl_8031D598,
    (void *)lbl_8031D598, (void *)lbl_8031D598, (void *)lbl_8031D598, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80402434,
    RaceScene_GetPerspFovyForCup_data_80402434, RaceScene_GetPerspFovyForCup_data_80402434, RaceScene_GetPerspFovyForCup_data_80402434, RaceScene_GetPerspFovyForCup_data_80406374,
    RaceScene_GetPerspFovyForCup_data_80406374, RaceScene_GetPerspFovyForCup_data_80406374, RaceScene_GetPerspFovyForCup_data_80406374, (void *)lbl_8031D5CC,
    (void *)lbl_8031D5CC, (void *)lbl_8031D5CC, (void *)lbl_8031D5CC, RaceScene_GetPerspFovyForCup_data_8040ABBC,
    RaceScene_GetPerspFovyForCup_data_8040AC34, (void *)0x00000000, (void *)lbl_8031D5E0, (void *)lbl_8031D598,
    (void *)lbl_8031D598, (void *)lbl_8031D598, (void *)lbl_8031D598, (void *)lbl_8031D598,
    (void *)lbl_8031D598, (void *)lbl_8031D598, (void *)lbl_8031D598, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80404394,
    RaceScene_GetPerspFovyForCup_data_80404394, RaceScene_GetPerspFovyForCup_data_80404394, RaceScene_GetPerspFovyForCup_data_80404394, RaceScene_GetPerspFovyForCup_data_80407D74,
    RaceScene_GetPerspFovyForCup_data_80407D74, RaceScene_GetPerspFovyForCup_data_80407D74, RaceScene_GetPerspFovyForCup_data_80407D74, (void *)lbl_8031D5CC,
    (void *)lbl_8031D5CC, (void *)lbl_8031D5CC, (void *)lbl_8031D5CC, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D5FC,
    RaceScene_GetPerspFovyForCup_data_8040B5B4, RaceScene_GetPerspFovyForCup_data_8040B5B4, RaceScene_GetPerspFovyForCup_data_8040B5B4, RaceScene_GetPerspFovyForCup_data_8040B5B4,
    (void *)lbl_8031D610, (void *)lbl_8031D610, (void *)lbl_8031D610, (void *)lbl_8031D620,
    RaceScene_GetPerspFovyForCup_data_8040ABA4, RaceScene_GetPerspFovyForCup_data_8040ABD4, (void *)0x43340000, (void *)lbl_8031D638,
    (void *)lbl_8031D620, (void *)lbl_8031D620, (void *)lbl_8031D620, (void *)lbl_8031D620,
    (void *)lbl_8031D620, (void *)lbl_8031D620, (void *)lbl_8031D620, (void *)lbl_8031D620,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    RaceScene_GetPerspFovyForCup_data_804025A4, RaceScene_GetPerspFovyForCup_data_804025A4, RaceScene_GetPerspFovyForCup_data_804025A4, RaceScene_GetPerspFovyForCup_data_804025A4,
    RaceScene_GetPerspFovyForCup_data_80406514, RaceScene_GetPerspFovyForCup_data_80406514, RaceScene_GetPerspFovyForCup_data_80406514, RaceScene_GetPerspFovyForCup_data_80406514,
    (void *)lbl_8031D650, (void *)lbl_8031D650, (void *)lbl_8031D650, (void *)lbl_8031D650,
    RaceScene_GetPerspFovyForCup_data_8040ABBC, RaceScene_GetPerspFovyForCup_data_8040AC34, (void *)0x00000000, (void *)lbl_8031D664,
    (void *)lbl_8031D620, (void *)lbl_8031D620, (void *)lbl_8031D620, (void *)lbl_8031D620,
    (void *)lbl_8031D620, (void *)lbl_8031D620, (void *)lbl_8031D620, (void *)lbl_8031D620,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    RaceScene_GetPerspFovyForCup_data_804044F4, RaceScene_GetPerspFovyForCup_data_804044F4, RaceScene_GetPerspFovyForCup_data_804044F4, RaceScene_GetPerspFovyForCup_data_804044F4,
    RaceScene_GetPerspFovyForCup_data_80407F14, RaceScene_GetPerspFovyForCup_data_80407F14, RaceScene_GetPerspFovyForCup_data_80407F14, RaceScene_GetPerspFovyForCup_data_80407F14,
    (void *)lbl_8031D650, (void *)lbl_8031D650, (void *)lbl_8031D650, (void *)lbl_8031D650,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031D680, RaceScene_GetPerspFovyForCup_data_8040B5FC, RaceScene_GetPerspFovyForCup_data_8040B5FC, RaceScene_GetPerspFovyForCup_data_8040B5FC,
    RaceScene_GetPerspFovyForCup_data_8040B5FC, (void *)lbl_8031D690, (void *)lbl_8031D6A0, (void *)lbl_8031D6B0,
    (void *)lbl_8031D6C0, RaceScene_GetPerspFovyForCup_data_8040AC94, RaceScene_GetPerspFovyForCup_data_8040ACC4, (void *)0x43340000,
    (void *)lbl_8031D6D0, (void *)lbl_8031D6E8, (void *)lbl_8031D6FC, (void *)lbl_8031D710,
    (void *)lbl_8031D724, (void *)lbl_8031D6E8, (void *)lbl_8031D6FC, (void *)lbl_8031D710,
    (void *)lbl_8031D724, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80402724, RaceScene_GetPerspFovyForCup_data_80402724, RaceScene_GetPerspFovyForCup_data_80402724,
    RaceScene_GetPerspFovyForCup_data_80402724, RaceScene_GetPerspFovyForCup_data_804066B4, RaceScene_GetPerspFovyForCup_data_804066B4, RaceScene_GetPerspFovyForCup_data_804066B4,
    RaceScene_GetPerspFovyForCup_data_804066B4, (void *)lbl_8031D738, (void *)lbl_8031D738, (void *)lbl_8031D738,
    (void *)lbl_8031D738, RaceScene_GetPerspFovyForCup_data_8040ACAC, RaceScene_GetPerspFovyForCup_data_8040AD24, (void *)0x00000000,
    (void *)lbl_8031D74C, (void *)lbl_8031D6E8, (void *)lbl_8031D6FC, (void *)lbl_8031D710,
    (void *)lbl_8031D724, (void *)lbl_8031D6E8, (void *)lbl_8031D6FC, (void *)lbl_8031D710,
    (void *)lbl_8031D724, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80404654, RaceScene_GetPerspFovyForCup_data_80404654, RaceScene_GetPerspFovyForCup_data_80404654,
    RaceScene_GetPerspFovyForCup_data_80404654, RaceScene_GetPerspFovyForCup_data_804080B4, RaceScene_GetPerspFovyForCup_data_804080B4, RaceScene_GetPerspFovyForCup_data_804080B4,
    RaceScene_GetPerspFovyForCup_data_804080B4, (void *)lbl_8031D738, (void *)lbl_8031D738, (void *)lbl_8031D738,
    (void *)lbl_8031D738, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031D768, RaceScene_GetPerspFovyForCup_data_8040B5FC, RaceScene_GetPerspFovyForCup_data_8040B5FC,
    RaceScene_GetPerspFovyForCup_data_8040B5FC, RaceScene_GetPerspFovyForCup_data_8040B5FC, (void *)lbl_8031D690, (void *)lbl_8031D6A0,
    (void *)lbl_8031D6B0, (void *)lbl_8031D6C0, RaceScene_GetPerspFovyForCup_data_8040AC94, RaceScene_GetPerspFovyForCup_data_8040ACC4,
    (void *)0x43340000, (void *)lbl_8031D778, (void *)lbl_8031D790, (void *)lbl_8031D7A4,
    (void *)lbl_8031D7B8, (void *)lbl_8031D7CC, (void *)lbl_8031D790, (void *)lbl_8031D7A4,
    (void *)lbl_8031D7B8, (void *)lbl_8031D7CC, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80402A44, RaceScene_GetPerspFovyForCup_data_80402A44,
    RaceScene_GetPerspFovyForCup_data_80402A44, RaceScene_GetPerspFovyForCup_data_80402A44, RaceScene_GetPerspFovyForCup_data_80406854, RaceScene_GetPerspFovyForCup_data_80406854,
    RaceScene_GetPerspFovyForCup_data_80406854, RaceScene_GetPerspFovyForCup_data_80406854, (void *)lbl_8031D7E0, (void *)lbl_8031D7E0,
    (void *)lbl_8031D7E0, (void *)lbl_8031D7E0, RaceScene_GetPerspFovyForCup_data_8040ACAC, RaceScene_GetPerspFovyForCup_data_8040AD24,
    (void *)0x00000000, (void *)lbl_8031D7F4, (void *)lbl_8031D80C, (void *)lbl_8031D824,
    (void *)lbl_8031D83C, (void *)lbl_8031D854, (void *)lbl_8031D80C, (void *)lbl_8031D824,
    (void *)lbl_8031D83C, (void *)lbl_8031D854, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, RaceScene_GetPerspFovyForCup_data_80404994, RaceScene_GetPerspFovyForCup_data_80404994,
    RaceScene_GetPerspFovyForCup_data_80404994, RaceScene_GetPerspFovyForCup_data_80404994, RaceScene_GetPerspFovyForCup_data_80408254, RaceScene_GetPerspFovyForCup_data_80408254,
    RaceScene_GetPerspFovyForCup_data_80408254, RaceScene_GetPerspFovyForCup_data_80408254, (void *)lbl_8031D86C, (void *)lbl_8031D86C,
    (void *)lbl_8031D86C, (void *)lbl_8031D86C, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D880, RaceScene_GetPerspFovyForCup_data_8040B644,
    RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, RaceScene_GetPerspFovyForCup_data_8040AD84,
    RaceScene_GetPerspFovyForCup_data_8040ADB4, (void *)0x43340000, (void *)lbl_8031D8A4, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, RaceScene_GetPerspFovyForCup_data_8040AE74,
    RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_80403324,
    RaceScene_GetPerspFovyForCup_data_80403324, RaceScene_GetPerspFovyForCup_data_80403324, RaceScene_GetPerspFovyForCup_data_80403324, RaceScene_GetPerspFovyForCup_data_80407074,
    RaceScene_GetPerspFovyForCup_data_80407074, RaceScene_GetPerspFovyForCup_data_80407074, RaceScene_GetPerspFovyForCup_data_80407074, (void *)lbl_8031D8BC,
    (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, RaceScene_GetPerspFovyForCup_data_8040AD9C,
    RaceScene_GetPerspFovyForCup_data_8040AE14, (void *)0x00000000, (void *)lbl_8031D8D0, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, RaceScene_GetPerspFovyForCup_data_8040AE74,
    RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_80405284,
    RaceScene_GetPerspFovyForCup_data_80405284, RaceScene_GetPerspFovyForCup_data_80405284, RaceScene_GetPerspFovyForCup_data_80405284, RaceScene_GetPerspFovyForCup_data_80408A74,
    RaceScene_GetPerspFovyForCup_data_80408A74, RaceScene_GetPerspFovyForCup_data_80408A74, RaceScene_GetPerspFovyForCup_data_80408A74, (void *)lbl_8031D8BC,
    (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D8EC,
    RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644,
    (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC,
    RaceScene_GetPerspFovyForCup_data_8040AD84, RaceScene_GetPerspFovyForCup_data_8040ADB4, (void *)0x43340000, (void *)lbl_8031D910,
    (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC,
    (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC,
    RaceScene_GetPerspFovyForCup_data_8040AE90, RaceScene_GetPerspFovyForCup_data_8040AE90, RaceScene_GetPerspFovyForCup_data_8040AE90, RaceScene_GetPerspFovyForCup_data_8040AE90,
    RaceScene_GetPerspFovyForCup_data_80403654, RaceScene_GetPerspFovyForCup_data_80403654, RaceScene_GetPerspFovyForCup_data_80403654, RaceScene_GetPerspFovyForCup_data_80403654,
    RaceScene_GetPerspFovyForCup_data_80407214, RaceScene_GetPerspFovyForCup_data_80407214, RaceScene_GetPerspFovyForCup_data_80407214, RaceScene_GetPerspFovyForCup_data_80407214,
    (void *)lbl_8031D928, (void *)lbl_8031D928, (void *)lbl_8031D928, (void *)lbl_8031D928,
    RaceScene_GetPerspFovyForCup_data_8040AD9C, RaceScene_GetPerspFovyForCup_data_8040AE14, (void *)0x00000000, (void *)lbl_8031D93C,
    (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC,
    (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC, (void *)lbl_8031D8FC,
    RaceScene_GetPerspFovyForCup_data_8040AE90, RaceScene_GetPerspFovyForCup_data_8040AE90, RaceScene_GetPerspFovyForCup_data_8040AE90, RaceScene_GetPerspFovyForCup_data_8040AE90,
    RaceScene_GetPerspFovyForCup_data_804055B4, RaceScene_GetPerspFovyForCup_data_804055B4, RaceScene_GetPerspFovyForCup_data_804055B4, RaceScene_GetPerspFovyForCup_data_804055B4,
    RaceScene_GetPerspFovyForCup_data_80408C14, RaceScene_GetPerspFovyForCup_data_80408C14, RaceScene_GetPerspFovyForCup_data_80408C14, RaceScene_GetPerspFovyForCup_data_80408C14,
    (void *)lbl_8031D928, (void *)lbl_8031D928, (void *)lbl_8031D928, (void *)lbl_8031D928,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031D954, RaceScene_GetPerspFovyForCup_data_8040B68C, RaceScene_GetPerspFovyForCup_data_8040B68C, RaceScene_GetPerspFovyForCup_data_8040B68C,
    RaceScene_GetPerspFovyForCup_data_8040B68C, (void *)lbl_8031D968, (void *)lbl_8031D968, (void *)lbl_8031D968,
    (void *)lbl_8031D968, RaceScene_GetPerspFovyForCup_data_8040AEAC, RaceScene_GetPerspFovyForCup_data_8040AEDC, (void *)0x43340000,
    (void *)lbl_8031D980, (void *)lbl_8031D968, (void *)lbl_8031D968, (void *)lbl_8031D968,
    (void *)lbl_8031D968, (void *)lbl_8031D968, (void *)lbl_8031D968, (void *)lbl_8031D968,
    (void *)lbl_8031D968, RaceScene_GetPerspFovyForCup_data_8040AF9C, RaceScene_GetPerspFovyForCup_data_8040AF9C, RaceScene_GetPerspFovyForCup_data_8040AF9C,
    RaceScene_GetPerspFovyForCup_data_8040AF9C, RaceScene_GetPerspFovyForCup_data_804039B4, RaceScene_GetPerspFovyForCup_data_804039B4, RaceScene_GetPerspFovyForCup_data_804039B4,
    RaceScene_GetPerspFovyForCup_data_804039B4, RaceScene_GetPerspFovyForCup_data_804073B4, RaceScene_GetPerspFovyForCup_data_804073B4, RaceScene_GetPerspFovyForCup_data_804073B4,
    RaceScene_GetPerspFovyForCup_data_804073B4, (void *)lbl_8031D99C, (void *)lbl_8031D99C, (void *)lbl_8031D99C,
    (void *)lbl_8031D99C, RaceScene_GetPerspFovyForCup_data_8040AEC4, RaceScene_GetPerspFovyForCup_data_8040AF3C, (void *)0x00000000,
    (void *)lbl_8031D9B4, (void *)lbl_8031D968, (void *)lbl_8031D968, (void *)lbl_8031D968,
    (void *)lbl_8031D968, (void *)lbl_8031D968, (void *)lbl_8031D968, (void *)lbl_8031D968,
    (void *)lbl_8031D968, RaceScene_GetPerspFovyForCup_data_8040AFD4, RaceScene_GetPerspFovyForCup_data_8040AFD4, RaceScene_GetPerspFovyForCup_data_8040AFD4,
    RaceScene_GetPerspFovyForCup_data_8040AFD4, RaceScene_GetPerspFovyForCup_data_80405914, RaceScene_GetPerspFovyForCup_data_80405914, RaceScene_GetPerspFovyForCup_data_80405914,
    RaceScene_GetPerspFovyForCup_data_80405914, RaceScene_GetPerspFovyForCup_data_80408DB4, RaceScene_GetPerspFovyForCup_data_80408DB4, RaceScene_GetPerspFovyForCup_data_80408DB4,
    RaceScene_GetPerspFovyForCup_data_80408DB4, (void *)lbl_8031D99C, (void *)lbl_8031D99C, (void *)lbl_8031D99C,
    (void *)lbl_8031D99C, (void *)lbl_8031D9D0, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031D9E8, RaceScene_GetPerspFovyForCup_data_8040B68C, RaceScene_GetPerspFovyForCup_data_8040B68C,
    RaceScene_GetPerspFovyForCup_data_8040B68C, RaceScene_GetPerspFovyForCup_data_8040B68C, (void *)lbl_8031D9FC, (void *)lbl_8031D9FC,
    (void *)lbl_8031D9FC, (void *)lbl_8031D9FC, RaceScene_GetPerspFovyForCup_data_8040AEAC, RaceScene_GetPerspFovyForCup_data_8040AEDC,
    (void *)0x43340000, (void *)lbl_8031DA14, (void *)lbl_8031D9FC, (void *)lbl_8031D9FC,
    (void *)lbl_8031D9FC, (void *)lbl_8031D9FC, (void *)lbl_8031D9FC, (void *)lbl_8031D9FC,
    (void *)lbl_8031D9FC, (void *)lbl_8031D9FC, RaceScene_GetPerspFovyForCup_data_8040AFB8, RaceScene_GetPerspFovyForCup_data_8040AFB8,
    RaceScene_GetPerspFovyForCup_data_8040AFB8, RaceScene_GetPerspFovyForCup_data_8040AFB8, RaceScene_GetPerspFovyForCup_data_80403BA4, RaceScene_GetPerspFovyForCup_data_80403BA4,
    RaceScene_GetPerspFovyForCup_data_80403BA4, RaceScene_GetPerspFovyForCup_data_80403BA4, RaceScene_GetPerspFovyForCup_data_80407554, RaceScene_GetPerspFovyForCup_data_80407554,
    RaceScene_GetPerspFovyForCup_data_80407554, RaceScene_GetPerspFovyForCup_data_80407554, (void *)lbl_8031DA30, (void *)lbl_8031DA30,
    (void *)lbl_8031DA30, (void *)lbl_8031DA44, RaceScene_GetPerspFovyForCup_data_8040AEC4, RaceScene_GetPerspFovyForCup_data_8040AF3C,
    (void *)0x00000000, (void *)lbl_8031DA5C, (void *)lbl_8031D9FC, (void *)lbl_8031D9FC,
    (void *)lbl_8031D9FC, (void *)lbl_8031D9FC, (void *)lbl_8031D9FC, (void *)lbl_8031D9FC,
    (void *)lbl_8031D9FC, (void *)lbl_8031D9FC, RaceScene_GetPerspFovyForCup_data_8040AFF0, RaceScene_GetPerspFovyForCup_data_8040AFF0,
    RaceScene_GetPerspFovyForCup_data_8040AFF0, RaceScene_GetPerspFovyForCup_data_8040AFF0, RaceScene_GetPerspFovyForCup_data_80405B04, RaceScene_GetPerspFovyForCup_data_80405B04,
    RaceScene_GetPerspFovyForCup_data_80405B04, RaceScene_GetPerspFovyForCup_data_80405B04, RaceScene_GetPerspFovyForCup_data_80408F54, RaceScene_GetPerspFovyForCup_data_80408F54,
    RaceScene_GetPerspFovyForCup_data_80408F54, RaceScene_GetPerspFovyForCup_data_80408F54, (void *)lbl_8031DA30, (void *)lbl_8031DA30,
    (void *)lbl_8031DA30, (void *)lbl_8031DA44, (void *)lbl_8031DA78, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DA90, Block2,
    Block2, Block2, Block2, (void *)lbl_8031CEBC,
    (void *)lbl_8031CEBC, (void *)lbl_8031CEBC, (void *)lbl_8031CEBC, RaceScene_GetPerspFovyForCup_data_8040B00C,
    RaceScene_GetPerspFovyForCup_data_8040B024, (void *)0x43A50000, (void *)0x00000000, (void *)lbl_8031DAA8,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DAC4,
    (void *)lbl_8031DAC4, (void *)lbl_8031DAC4, (void *)lbl_8031DAC4, RaceScene_GetPerspFovyForCup_data_8040B00C,
    RaceScene_GetPerspFovyForCup_data_8040B024, (void *)0x43A50000, (void *)0x00000000, (void *)lbl_8031DAA8,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DAC4,
    (void *)lbl_8031DAC4, (void *)lbl_8031DAC4, (void *)lbl_8031DAC4, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DA90,
    Block2, Block2, Block2, Block2,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8,
    RaceScene_GetPerspFovyForCup_data_8040B00C, RaceScene_GetPerspFovyForCup_data_8040B024, (void *)0x43A50000, (void *)0x00000000,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DAC4, (void *)lbl_8031DAC4, (void *)lbl_8031DAC4, (void *)lbl_8031DAC4,
    RaceScene_GetPerspFovyForCup_data_8040B00C, RaceScene_GetPerspFovyForCup_data_8040B024, (void *)0x43A50000, (void *)0x00000000,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8,
    (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8, (void *)lbl_8031DAA8,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DAC4, (void *)lbl_8031DAC4, (void *)lbl_8031DAC4, (void *)lbl_8031DAC4,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DAE0, RaceScene_GetPerspFovyForCup_data_8040B71C, RaceScene_GetPerspFovyForCup_data_8040B71C, RaceScene_GetPerspFovyForCup_data_8040B71C,
    RaceScene_GetPerspFovyForCup_data_8040B71C, (void *)lbl_8031D0E0, (void *)lbl_8031D0E0, (void *)lbl_8031D0E0,
    (void *)lbl_8031D0E0, RaceScene_GetPerspFovyForCup_data_8040B030, RaceScene_GetPerspFovyForCup_data_8040B048, (void *)0x43340000,
    (void *)0x00000000, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031D174, (void *)lbl_8031D174, (void *)lbl_8031D174,
    (void *)lbl_8031D174, RaceScene_GetPerspFovyForCup_data_8040B030, RaceScene_GetPerspFovyForCup_data_8040B048, (void *)0x43340000,
    (void *)0x00000000, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031D174, (void *)lbl_8031D174, (void *)lbl_8031D174,
    (void *)lbl_8031D174, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DAE0, RaceScene_GetPerspFovyForCup_data_8040B71C, RaceScene_GetPerspFovyForCup_data_8040B71C,
    RaceScene_GetPerspFovyForCup_data_8040B71C, RaceScene_GetPerspFovyForCup_data_8040B71C, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, RaceScene_GetPerspFovyForCup_data_8040B030, RaceScene_GetPerspFovyForCup_data_8040B048,
    (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D174, (void *)lbl_8031D174,
    (void *)lbl_8031D174, (void *)lbl_8031D174, RaceScene_GetPerspFovyForCup_data_8040B030, RaceScene_GetPerspFovyForCup_data_8040B048,
    (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)lbl_8031DAF4,
    (void *)lbl_8031DAF4, (void *)lbl_8031DAF4, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D174, (void *)lbl_8031D174,
    (void *)lbl_8031D174, (void *)lbl_8031D174, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DB0C, RaceScene_GetPerspFovyForCup_data_8040B524,
    RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524, (void *)lbl_8031D28C,
    (void *)lbl_8031D28C, (void *)lbl_8031D28C, (void *)lbl_8031D28C, RaceScene_GetPerspFovyForCup_data_8040A8D4,
    RaceScene_GetPerspFovyForCup_data_8040A904, (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DB20,
    (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20,
    (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D310,
    (void *)lbl_8031D310, (void *)lbl_8031D310, (void *)lbl_8031D310, RaceScene_GetPerspFovyForCup_data_8040A8D4,
    RaceScene_GetPerspFovyForCup_data_8040A904, (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DB20,
    (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20,
    (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D310,
    (void *)lbl_8031D310, (void *)lbl_8031D310, (void *)lbl_8031D310, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DB0C,
    RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524, RaceScene_GetPerspFovyForCup_data_8040B524,
    (void *)lbl_8031D28C, (void *)lbl_8031D28C, (void *)lbl_8031D28C, (void *)lbl_8031D28C,
    RaceScene_GetPerspFovyForCup_data_8040A8D4, RaceScene_GetPerspFovyForCup_data_8040A904, (void *)0x43340000, (void *)0x00000000,
    (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20,
    (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DB38, (void *)lbl_8031DB38, (void *)lbl_8031DB38, (void *)lbl_8031DB38,
    RaceScene_GetPerspFovyForCup_data_8040A8D4, RaceScene_GetPerspFovyForCup_data_8040A904, (void *)0x43340000, (void *)0x00000000,
    (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20,
    (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20, (void *)lbl_8031DB20,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DB38, (void *)lbl_8031DB38, (void *)lbl_8031DB38, (void *)lbl_8031DB38,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DB50, RaceScene_GetPerspFovyForCup_data_8040B764, RaceScene_GetPerspFovyForCup_data_8040B764, RaceScene_GetPerspFovyForCup_data_8040B764,
    RaceScene_GetPerspFovyForCup_data_8040B764, (void *)lbl_8031D418, (void *)lbl_8031D418, (void *)lbl_8031D418,
    (void *)lbl_8031D418, RaceScene_GetPerspFovyForCup_data_8040B054, RaceScene_GetPerspFovyForCup_data_8040B06C, (void *)0x43340000,
    (void *)0x00000000, (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64,
    (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64,
    (void *)lbl_8031DB64, RaceScene_GetPerspFovyForCup_data_8040B078, RaceScene_GetPerspFovyForCup_data_8040B078, RaceScene_GetPerspFovyForCup_data_8040B078,
    RaceScene_GetPerspFovyForCup_data_8040B078, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DB7C, (void *)lbl_8031DB7C, (void *)lbl_8031DB7C,
    (void *)lbl_8031DB7C, RaceScene_GetPerspFovyForCup_data_8040B054, RaceScene_GetPerspFovyForCup_data_8040B06C, (void *)0x43340000,
    (void *)0x00000000, (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64,
    (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64,
    (void *)lbl_8031DB64, RaceScene_GetPerspFovyForCup_data_8040B078, RaceScene_GetPerspFovyForCup_data_8040B078, RaceScene_GetPerspFovyForCup_data_8040B078,
    RaceScene_GetPerspFovyForCup_data_8040B078, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DB7C, (void *)lbl_8031DB7C, (void *)lbl_8031DB7C,
    (void *)lbl_8031DB7C, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DB50, RaceScene_GetPerspFovyForCup_data_8040B764, RaceScene_GetPerspFovyForCup_data_8040B764,
    RaceScene_GetPerspFovyForCup_data_8040B764, RaceScene_GetPerspFovyForCup_data_8040B764, (void *)lbl_8031D4D0, (void *)lbl_8031D4D0,
    (void *)lbl_8031D4D0, (void *)lbl_8031D4D0, RaceScene_GetPerspFovyForCup_data_8040B054, RaceScene_GetPerspFovyForCup_data_8040B06C,
    (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DB64, (void *)lbl_8031DB64,
    (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64,
    (void *)lbl_8031DB64, (void *)lbl_8031DB64, RaceScene_GetPerspFovyForCup_data_8040B078, RaceScene_GetPerspFovyForCup_data_8040B078,
    RaceScene_GetPerspFovyForCup_data_8040B078, RaceScene_GetPerspFovyForCup_data_8040B078, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DB7C, (void *)lbl_8031DB7C,
    (void *)lbl_8031DB7C, (void *)lbl_8031DB7C, RaceScene_GetPerspFovyForCup_data_8040B054, RaceScene_GetPerspFovyForCup_data_8040B06C,
    (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DB64, (void *)lbl_8031DB64,
    (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64, (void *)lbl_8031DB64,
    (void *)lbl_8031DB64, (void *)lbl_8031DB64, RaceScene_GetPerspFovyForCup_data_8040B078, RaceScene_GetPerspFovyForCup_data_8040B078,
    RaceScene_GetPerspFovyForCup_data_8040B078, RaceScene_GetPerspFovyForCup_data_8040B078, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DB7C, (void *)lbl_8031DB7C,
    (void *)lbl_8031DB7C, (void *)lbl_8031DB7C, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DB94, RaceScene_GetPerspFovyForCup_data_8040B7AC,
    RaceScene_GetPerspFovyForCup_data_8040B7AC, RaceScene_GetPerspFovyForCup_data_8040B7AC, RaceScene_GetPerspFovyForCup_data_8040B7AC, (void *)lbl_8031DBA8,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, RaceScene_GetPerspFovyForCup_data_8040B0B0,
    RaceScene_GetPerspFovyForCup_data_8040B0C8, (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DBA8,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DBC0,
    (void *)lbl_8031DBC0, (void *)lbl_8031DBC0, (void *)lbl_8031DBC0, RaceScene_GetPerspFovyForCup_data_8040B0B0,
    RaceScene_GetPerspFovyForCup_data_8040B0C8, (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DBA8,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DBC0,
    (void *)lbl_8031DBC0, (void *)lbl_8031DBC0, (void *)lbl_8031DBC0, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DB94,
    RaceScene_GetPerspFovyForCup_data_8040B7AC, RaceScene_GetPerspFovyForCup_data_8040B7AC, RaceScene_GetPerspFovyForCup_data_8040B7AC, RaceScene_GetPerspFovyForCup_data_8040B7AC,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8,
    RaceScene_GetPerspFovyForCup_data_8040B0B0, RaceScene_GetPerspFovyForCup_data_8040B0C8, (void *)0x43340000, (void *)0x00000000,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DBC0, (void *)lbl_8031DBC0, (void *)lbl_8031DBC0, (void *)lbl_8031DBC0,
    RaceScene_GetPerspFovyForCup_data_8040B0B0, RaceScene_GetPerspFovyForCup_data_8040B0C8, (void *)0x43340000, (void *)0x00000000,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8,
    (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8, (void *)lbl_8031DBA8,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DBC0, (void *)lbl_8031DBC0, (void *)lbl_8031DBC0, (void *)lbl_8031DBC0,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DBD8, RaceScene_GetPerspFovyForCup_data_8040B5FC, RaceScene_GetPerspFovyForCup_data_8040B5FC, RaceScene_GetPerspFovyForCup_data_8040B5FC,
    RaceScene_GetPerspFovyForCup_data_8040B5FC, (void *)lbl_8031D6B0, (void *)lbl_8031D6B0, (void *)lbl_8031D6B0,
    (void *)lbl_8031D6B0, RaceScene_GetPerspFovyForCup_data_8040AC94, RaceScene_GetPerspFovyForCup_data_8040ACC4, (void *)0x43340000,
    (void *)0x00000000, (void *)lbl_8031D710, (void *)lbl_8031D710, (void *)lbl_8031D710,
    (void *)lbl_8031D710, (void *)lbl_8031D710, (void *)lbl_8031D710, (void *)lbl_8031D710,
    (void *)lbl_8031D710, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031D738, (void *)lbl_8031D738, (void *)lbl_8031D738,
    (void *)lbl_8031D738, RaceScene_GetPerspFovyForCup_data_8040AC94, RaceScene_GetPerspFovyForCup_data_8040ACC4, (void *)0x43340000,
    (void *)0x00000000, (void *)lbl_8031D710, (void *)lbl_8031D710, (void *)lbl_8031D710,
    (void *)lbl_8031D710, (void *)lbl_8031D710, (void *)lbl_8031D710, (void *)lbl_8031D710,
    (void *)lbl_8031D710, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031D738, (void *)lbl_8031D738, (void *)lbl_8031D738,
    (void *)lbl_8031D738, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DBD8, RaceScene_GetPerspFovyForCup_data_8040B5FC, RaceScene_GetPerspFovyForCup_data_8040B5FC,
    RaceScene_GetPerspFovyForCup_data_8040B5FC, RaceScene_GetPerspFovyForCup_data_8040B5FC, (void *)lbl_8031D7B8, (void *)lbl_8031D7B8,
    (void *)lbl_8031D7B8, (void *)lbl_8031D7B8, RaceScene_GetPerspFovyForCup_data_8040AC94, RaceScene_GetPerspFovyForCup_data_8040ACC4,
    (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031D7B8, (void *)lbl_8031D7B8,
    (void *)lbl_8031D7B8, (void *)lbl_8031D7B8, (void *)lbl_8031D7B8, (void *)lbl_8031D7B8,
    (void *)lbl_8031D7B8, (void *)lbl_8031D7B8, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DBEC, (void *)lbl_8031DBEC,
    (void *)lbl_8031DBEC, (void *)lbl_8031DBEC, RaceScene_GetPerspFovyForCup_data_8040AC94, RaceScene_GetPerspFovyForCup_data_8040ACC4,
    (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031D7B8, (void *)lbl_8031D7B8,
    (void *)lbl_8031D7B8, (void *)lbl_8031D7B8, (void *)lbl_8031D7B8, (void *)lbl_8031D7B8,
    (void *)lbl_8031D7B8, (void *)lbl_8031D7B8, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DBEC, (void *)lbl_8031DBEC,
    (void *)lbl_8031DBEC, (void *)lbl_8031DBEC, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DC04, RaceScene_GetPerspFovyForCup_data_8040B644,
    RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, RaceScene_GetPerspFovyForCup_data_8040AD84,
    RaceScene_GetPerspFovyForCup_data_8040ADB4, (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, RaceScene_GetPerspFovyForCup_data_8040AE74,
    RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D8BC,
    (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, RaceScene_GetPerspFovyForCup_data_8040AD84,
    RaceScene_GetPerspFovyForCup_data_8040ADB4, (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, RaceScene_GetPerspFovyForCup_data_8040AE74,
    RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031D8BC,
    (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DC04,
    RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644, RaceScene_GetPerspFovyForCup_data_8040B644,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    RaceScene_GetPerspFovyForCup_data_8040AD84, RaceScene_GetPerspFovyForCup_data_8040ADB4, (void *)0x43340000, (void *)0x00000000,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)lbl_8031D8BC,
    RaceScene_GetPerspFovyForCup_data_8040AD84, RaceScene_GetPerspFovyForCup_data_8040ADB4, (void *)0x43340000, (void *)0x00000000,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890, (void *)lbl_8031D890,
    RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74, RaceScene_GetPerspFovyForCup_data_8040AE74,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)lbl_8031D8BC, (void *)lbl_8031D8BC,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)lbl_8031DC18, RaceScene_GetPerspFovyForCup_data_8040B68C, RaceScene_GetPerspFovyForCup_data_8040B68C, RaceScene_GetPerspFovyForCup_data_8040B68C,
    RaceScene_GetPerspFovyForCup_data_8040B68C, (void *)lbl_8031D968, (void *)lbl_8031D968, (void *)lbl_8031D968,
    (void *)lbl_8031D968, RaceScene_GetPerspFovyForCup_data_8040B0D4, RaceScene_GetPerspFovyForCup_data_8040B104, (void *)0x43340000,
    (void *)0x00000000, (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30,
    (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30,
    (void *)lbl_8031DC30, RaceScene_GetPerspFovyForCup_data_8040B11C, RaceScene_GetPerspFovyForCup_data_8040B11C, RaceScene_GetPerspFovyForCup_data_8040B11C,
    RaceScene_GetPerspFovyForCup_data_8040B11C, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DC4C, (void *)lbl_8031DC4C, (void *)lbl_8031DC4C,
    (void *)lbl_8031DC4C, RaceScene_GetPerspFovyForCup_data_8040B0EC, RaceScene_GetPerspFovyForCup_data_8040B110, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30,
    (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30,
    (void *)lbl_8031DC30, RaceScene_GetPerspFovyForCup_data_8040B11C, RaceScene_GetPerspFovyForCup_data_8040B11C, RaceScene_GetPerspFovyForCup_data_8040B11C,
    RaceScene_GetPerspFovyForCup_data_8040B11C, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DC4C, (void *)lbl_8031DC4C, (void *)lbl_8031DC4C,
    (void *)lbl_8031DC4C, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)lbl_8031DC18, RaceScene_GetPerspFovyForCup_data_8040B68C, RaceScene_GetPerspFovyForCup_data_8040B68C,
    RaceScene_GetPerspFovyForCup_data_8040B68C, RaceScene_GetPerspFovyForCup_data_8040B68C, (void *)lbl_8031D968, (void *)lbl_8031D968,
    (void *)lbl_8031D968, (void *)lbl_8031D968, RaceScene_GetPerspFovyForCup_data_8040B0D4, RaceScene_GetPerspFovyForCup_data_8040B104,
    (void *)0x43340000, (void *)0x00000000, (void *)lbl_8031DC30, (void *)lbl_8031DC30,
    (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30,
    (void *)lbl_8031DC30, (void *)lbl_8031DC30, RaceScene_GetPerspFovyForCup_data_8040B11C, RaceScene_GetPerspFovyForCup_data_8040B11C,
    RaceScene_GetPerspFovyForCup_data_8040B11C, RaceScene_GetPerspFovyForCup_data_8040B11C, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DC4C, (void *)lbl_8031DC4C,
    (void *)lbl_8031DC4C, (void *)lbl_8031DC4C, RaceScene_GetPerspFovyForCup_data_8040B0EC, RaceScene_GetPerspFovyForCup_data_8040B110,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DC30, (void *)lbl_8031DC30,
    (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30, (void *)lbl_8031DC30,
    (void *)lbl_8031DC30, (void *)lbl_8031DC30, RaceScene_GetPerspFovyForCup_data_8040B11C, RaceScene_GetPerspFovyForCup_data_8040B11C,
    RaceScene_GetPerspFovyForCup_data_8040B11C, RaceScene_GetPerspFovyForCup_data_8040B11C, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000, (void *)lbl_8031DC4C, (void *)lbl_8031DC4C,
    (void *)lbl_8031DC4C, (void *)lbl_8031DC4C, (void *)0x00000000, (void *)0x00000000,
    (void *)0x00000000, (void *)0x00000000,
};
float lbl_8040DDB4[2][4] = {
    {65535.0f, 3000.0f, 65535.0f, 65535.0f},
    {65535.0f, 3000.0f, 65535.0f, 65535.0f},
};
float lbl_8040DDD4[2][4] = {
    {5000.0f, 5000.0f, 5000.0f, 5000.0f},
    {5000.0f, 5000.0f, 5000.0f, 5000.0f},
};
float lbl_8040DDF4[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
float lbl_8040DE14[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
float lbl_8040DE34[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
float lbl_8040DE54[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
float lbl_8040DE74[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
#pragma push
#pragma explicit_zero_data on   /* zero-initialised objects stay in the data section */
#pragma force_active on

/* element type read off the values (all floats), not from code */
float TaMode_GetDemoCameraBookend_data_8040DE94[204] = {
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f, -95.0f, -115.0f, 0.0f, 0.0f,
    0.0f, 1000.0f, -95.0f, -115.0f, 0.0f, 0.0f, 0.0f, 1000.0f,
    -95.0f, -50.0f, 0.0f, 0.0f, 0.0f, 1000.0f, -95.0f, -50.0f,
    0.0f, 0.0f, 0.0f, 1000.0f, -95.0f, -70.0f, 0.0f, 0.0f,
    0.0f, -1000.0f, -95.0f, -70.0f, 0.0f, 0.0f, 0.0f, -1000.0f,
    -95.0f, -50.0f, 0.0f, 0.0f, 0.0f, -1000.0f, -3755.0f, 180.0f,
    -4776.0f, -3972.0f, 500.0f, -3647.0f, -1140.0f, 30.0f, 800.0f, -1130.7f,
    60.0f, 1000.0f, -1140.0f, 30.0f, 800.0f, -1130.7f, 60.0f, 1000.0f,
    5250.0f, 400.0f, 100.0f, 0.0f, 0.0f, 0.0f, 5250.0f, 400.0f,
    100.0f, 0.0f, 0.0f, 0.0f, -196.14f, 1306.5f, -4731.09f, -1005.6f,
    1880.0f, -6343.12f, -803.0f, 1306.5f, -4731.09f, 71.933f, 1880.0f, -6343.12f,
    739.2979f, 50.2515f, -4135.98f, 542.3983f, 172.7389f, -4558.9f, 3867.444f, 300.0f,
    -914.565f, 302.506f, 300.7389f, -484.37f, 0.0f, 0.0f, -100.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f
};

#pragma force_active reset
#pragma pop
/* Race context unit, .text 0x8009BAC4..0x8009DD64: race/rank/kart-slot
 * accessors, course table getters, SetCourseParams, the player-data
 * wrappers, the cold reset, the RaceContext class (ctor / dtor / singleton)
 * and the static constructor of the driver array.
 * One TU: it owns the .bss pool 0x805AC600..0x805D2AA8, and
 * RaceFlow_ResetState_FullColdInit / RaceContext_InitDefaults reach several
 * pool objects off one section anchor (`addi r5, r30, 0x6348`), which MWCC
 * only does in the unit that defines them. Merged from 14 over-split files;
 * each part keeps its own local views of the pool behind #define/#undef
 * renames (tools/extab_user_renames.json maps X_pN back to X). */

/* .bss pool, in address order. Defined in C++ mode: C orders pooled .bss by
 * first use, C++ by definition. */
typedef struct RaceKartSlot {
    int driverId;               /* 0x00 */
    int charId;                 /* 0x04 */
    int field8;                 /* 0x08 */
    int fieldC;                 /* 0x0C */
    int kartVariant;            /* 0x10 */
    unsigned char items[3];     /* 0x14 */
    unsigned char pad17;
} RaceKartSlot;

C_REGION_END
#pragma cplusplus on
extern "C" {
RaceKartSlot SetCourseParams_bss_805AC600[8];
unsigned char KartDriverArray_StaticCtor_bss_805AC6C0[0xC];     /* global-object registration node */
unsigned char SetCourseParams_bss_805AC6CC[0x5E00];  /* driver array */
unsigned char SetCourseParams_bss_805B24CC[0xA0];    /* rank rows [2][5], 0x10 each */
unsigned char RaceResult_StoreLatest_bss_805B256C[0x14];    /* latest result */
unsigned char SetCourseParams_bss_805B2580[0x20000]; /* four 0x8000 banks */
unsigned char g_playerData[0x1DC];
unsigned char SetCourseParams_bss_805D275C[0x1DC];
unsigned char RaceSlot_ResetAll_bss_805D2938[0x10];    /* per-slot counters (written 8 wide) */
unsigned char SetCourseParams_bss_805D2948[0x160];   /* 8 rank slots, 0x2C each */
}
#pragma cplusplus off
C_REGION_BEGIN

C_REGION_END
#pragma cplusplus on
/* clGame: the race context singleton. */
template <class T> class teSingleton {
public:
    teSingleton();
    virtual ~teSingleton();
};
class clGame;
extern "C" teSingleton<clGame> *lbl_806D12DC;
template <class T> inline teSingleton<T>::teSingleton() { lbl_806D12DC = this; }
template <> teSingleton<clGame>::~teSingleton();
class clGame : public teSingleton<clGame> {
public:
    clGame();
    virtual ~clGame();
};
static inline void SetDefaultCourseParameters(void);
#pragma cplusplus off
C_REGION_BEGIN
/* ==== KartDriverArray_StaticCtor.c ==== */
#define RaceContextArray_Dtor RaceContextArray_Dtor_p14
#define RaceContextArray_Init RaceContextArray_Init_p14
#define __register_global_object __register_global_object_p14
#define KartDriverArray_StaticCtor_bss_805AC6C0 ((unsigned char *)KartDriverArray_StaticCtor_bss_805AC6C0)
#define SetCourseParams_bss_805AC6CC ((unsigned char *)SetCourseParams_bss_805AC6CC)
#pragma use_lmw_stmw off
extern void *RaceContextArray_Init(void *);
extern void *RaceContextArray_Dtor(void *, short);
extern void __register_global_object(void *object, void *dtor, void *regmem);

void KartDriverArray_StaticCtor(void)
{
    __register_global_object(RaceContextArray_Init(SetCourseParams_bss_805AC6CC), (void *)RaceContextArray_Dtor, KartDriverArray_StaticCtor_bss_805AC6C0);
}


__declspec(section ".ctors") static void (*const s_KartDriverArray_StaticCtor_ctor)(void) = KartDriverArray_StaticCtor;
#undef RaceContextArray_Dtor
#undef RaceContextArray_Init
#undef __register_global_object
#undef KartDriverArray_StaticCtor_bss_805AC6C0
#undef SetCourseParams_bss_805AC6CC
#pragma cplusplus off
/* ==== RaceContext_EnsureSingleton.c ==== */
#pragma use_lmw_stmw off
#include "game/singleton.h"
/* Lazily created race context singleton. */
C_REGION_END
#pragma cplusplus on

/* Generated here, after RaceContext_EnsureSingleton, in the original (the
 * compiler alone would put it after the constructor); see
 * docs/notes/rtti_classes.md (clGame). */
#pragma auto_inline on
template <> teSingleton<clGame>::~teSingleton() {}
#pragma auto_inline reset

extern "C" clGame *RaceContext_EnsureSingleton(void)
{
    teSingleton<clGame> *instance = SINGLETON_INSTANCE(lbl_806D12DC);
    if (instance == 0) {
        new clGame;
    }
    return (clGame *)SINGLETON_INSTANCE(lbl_806D12DC);
}

#pragma cplusplus off
C_REGION_BEGIN

/* ==== RaceContext_InitDefaults.c ==== */
#define CreditMgr_GetCreditCount CreditMgr_GetCreditCount_p12
#define ItemTable_PopulateAliasedSlots ItemTable_PopulateAliasedSlots_p12
#define TitleTracker_GetOrCreateSingleton TitleTracker_GetOrCreateSingleton_p12
#define fn_8018CC64 fn_8018CC64_p12
#define fn_801D7610 fn_801D7610_p12
#define g_ccClass g_ccClass_p12
#define g_consecutiveWinsTier g_consecutiveWinsTier_p12
#define g_currentSceneState g_currentSceneState_p12
#define g_gameMode g_gameMode_p12
#define g_humanPlayerCount g_humanPlayerCount_p12
#define g_isCommHost g_isCommHost_p12
#define g_isPcbHost g_isPcbHost_p12
#define g_kartVariant g_kartVariant_p12
#define g_lakituStartAnimDone g_lakituStartAnimDone_p12
#define g_localPcbRole g_localPcbRole_p12
#define g_timerModeEnabled g_timerModeEnabled_p12
#define lbl_80598A60 lbl_80598A60_p12
#define lbl_806CF110 lbl_806CF110_p12
#define lbl_806CF12C lbl_806CF12C_p12
#define lbl_806D117C lbl_806D117C_p12
#define RaceContext_InitDefaults_bss_806D1259 lbl_806D1259_p12
#define lbl_806D1264 lbl_806D1264_p12
#define lbl_806D1290 lbl_806D1290_p12
#define lbl_806D12B0 lbl_806D12B0_p12
#define lbl_806D12E1 lbl_806D12E1_p12
#define lbl_806D12E2 lbl_806D12E2_p12
#define lbl_806D12E4 lbl_806D12E4_p12
#define memset memset_p12
C_REGION_END
#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on

extern "C" {
void ItemTable_PopulateAliasedSlots(void);
int CreditMgr_GetCreditCount(int);
void *TitleTracker_GetOrCreateSingleton(void);
void fn_8018CC64(void);
void fn_801D7610(void *, unsigned char);
void *memset(void *, int, unsigned long);
extern int g_ccClass, g_consecutiveWinsTier;
extern int g_currentSceneState, g_gameMode, g_humanPlayerCount, g_kartVariant;
extern int g_localPcbRole, g_timerModeEnabled, lbl_806CF110, lbl_806CF12C;
extern unsigned char g_isCommHost, g_isPcbHost, g_lakituStartAnimDone;
extern unsigned char lbl_806D117C, RaceContext_InitDefaults_bss_806D1259, lbl_806D1290;
extern unsigned char lbl_806D12B0, lbl_806D12E1, lbl_806D12E2;
extern unsigned char lbl_806D1264[3], lbl_806D12E4[3];
extern unsigned char lbl_80598A60[];
}


#pragma inline_depth(12)
#pragma inline_max_size(1000)
/* fakematch (permuter): retain the slot and rank temporaries when the default
 * course reset is inlined. natural: call the course reset with cup 1. */
#pragma opt_dead_assignments off
#define RACE_SLOTS ((RaceKartSlot *)SetCourseParams_bss_805AC600)
clGame::clGame() {
    int slot;
    bool noCredit;

    ItemTable_PopulateAliasedSlots();
    if (RaceContext_InitDefaults_bss_806D1259 != 1) {
        for (int bank = 0; bank <= 3; ++bank) {
            signed char fill = (signed char)((signed char)lbl_80598A60[0x21] - 1);
            memset(SetCourseParams_bss_805B2580 + bank * 0x8000, fill, 0x8000);
        }
        RaceContext_InitDefaults_bss_806D1259 = 1;
    }

    g_timerModeEnabled = 1;
    SetDefaultCourseParameters();

    g_ccClass = 0;
    slot = 0;

    /* fakematch (permuter): CW stores the first driver through the pool anchor.
     * natural: initialize the seven CPU slots together. */
    SetCourseParams_bss_805AC600[0].driverId = 6;
    RACE_SLOTS[slot].charId = 1;
    RACE_SLOTS[slot].field8 = 1;
    RACE_SLOTS[slot].fieldC = 0;
    RACE_SLOTS[slot].kartVariant = 0;
    for (slot = 1; slot < 7; ++slot) {
        RACE_SLOTS[slot].driverId = 6;
        RACE_SLOTS[slot].charId = slot + 1;
        RACE_SLOTS[slot].field8 = 1;
        RACE_SLOTS[slot].fieldC = 0;
        RACE_SLOTS[slot].kartVariant = 0;
    }
    RACE_SLOTS[7].driverId = 0;
    RACE_SLOTS[7].charId = 0;
    RACE_SLOTS[7].field8 = 1;
    RACE_SLOTS[7].fieldC = 0;
    RACE_SLOTS[7].kartVariant = 0;
    RACE_SLOTS[7].items[0] = 0x2B;
    RACE_SLOTS[7].items[1] = 0x2D;
    RACE_SLOTS[7].items[2] = 0x32;
    lbl_806D1264[0] = 0x2B;
    lbl_806D1264[1] = 0x2D;
    lbl_806D1264[2] = 0x32;
    g_lakituStartAnimDone = 0;
    lbl_806D1290 = 0;
    lbl_806CF110 = 1;
    g_gameMode = 0;
    g_isCommHost = 0;
    g_currentSceneState = 2;
    g_isPcbHost = 0;
    g_localPcbRole = 0;
    lbl_806D12B0 = 0;
    g_kartVariant = -1;
    g_humanPlayerCount = -1;
    g_consecutiveWinsTier = 0;
    lbl_806CF12C = -1;
    memset(g_playerData, 0, 0x1DC);
    fn_801D7610(g_playerData, 1);
    fn_8018CC64();
    TitleTracker_GetOrCreateSingleton();
    noCredit = CreditMgr_GetCreditCount(0) <= 0;
    lbl_806D12E1 = 0;
    lbl_806D117C = noCredit;
    lbl_806D12E2 = 0;
    lbl_806D12E4[0] = 0;
    lbl_806D12E4[1] = 0;
    lbl_806D12E4[2] = 0;
}


#undef RACE_SLOTS
#pragma pop
#pragma cplusplus off
C_REGION_BEGIN
#undef CreditMgr_GetCreditCount
#undef ItemTable_PopulateAliasedSlots
#undef TitleTracker_GetOrCreateSingleton
#undef fn_8018CC64
#undef fn_801D7610
#undef g_ccClass
#undef g_consecutiveWinsTier
#undef g_currentSceneState
#undef g_gameMode
#undef g_humanPlayerCount
#undef g_isCommHost
#undef g_isPcbHost
#undef g_kartVariant
#undef g_lakituStartAnimDone
#undef g_localPcbRole
#undef g_timerModeEnabled
#undef lbl_80598A60
#undef lbl_806CF110
#undef lbl_806CF12C
#undef lbl_806D117C
#undef RaceContext_InitDefaults_bss_806D1259
#undef lbl_806D1264
#undef lbl_806D1290
#undef lbl_806D12B0
#undef lbl_806D12E1
#undef lbl_806D12E2
#undef lbl_806D12E4
#undef memset
#pragma cplusplus off

/* ==== RaceContext_Dtor.c ==== */
C_REGION_END
#pragma cplusplus on
#pragma use_lmw_stmw off
/* The title tracker singleton (clRankLog, game/RankLog.cpp); only its
 * virtual destructor is used here. */
class clRankLog {
public:
    virtual ~clRankLog();
};
extern "C" clRankLog *lbl_806D10A0;

clGame::~clGame()
{
    delete lbl_806D10A0;
    lbl_806D10A0 = 0;
}
#pragma cplusplus off
C_REGION_BEGIN

/* ==== ProcessSystemTick.c ==== */
#define Frame_Begin Frame_Begin_p10
#define Frame_PostDrawOverlay Frame_PostDrawOverlay_p10
#define Frame_PostDraw_BackupBuffer Frame_PostDraw_BackupBuffer_p10
#define Frame_UpdatePerFrameState Frame_UpdatePerFrameState_p10
#define PCBComm_Process PCBComm_Process_p10
#define SpriteHandlePool_GC SpriteHandlePool_GC_p10
#define Timer_Decrement Timer_Decrement_p10
#pragma use_lmw_stmw off
/*
 * ProcessSystemTick @ 0x8009D5F8 (size 0x40).
 *
 * Per-frame system tick: fan-out wrapper that drives the frame-begin/end
 * helpers, the sprite-handle GC pass, the global decrementing timer, and the
 * PCB communication subsystem in a fixed order.
 *
 * The TU sits in `game` lib (CW 1.3.2).
 */

extern void Frame_Begin(void);
extern void SpriteHandlePool_GC(void);
extern void Frame_PostDraw_BackupBuffer(void);
extern void Timer_Decrement(void);
extern void PCBComm_Process(int a, int b);
extern void Frame_PostDrawOverlay(void);
extern void Frame_UpdatePerFrameState(void);

void ProcessSystemTick(void) {
    Frame_Begin();
    SpriteHandlePool_GC();
    Frame_PostDraw_BackupBuffer();
    Timer_Decrement();
    PCBComm_Process(1, 1);
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
}

#undef Frame_Begin
#undef Frame_PostDrawOverlay
#undef Frame_PostDraw_BackupBuffer
#undef Frame_UpdatePerFrameState
#undef PCBComm_Process
#undef SpriteHandlePool_GC
#undef Timer_Decrement
#pragma cplusplus off

/* ==== RaceFlow_ResetState_FullColdInit.c ==== */
#define KartSlot KartSlot_p9
#define RaceEntries_Reset RaceEntries_Reset_p9
#define RaceEntry RaceEntry_p9
#define RaceEntry_Init RaceEntry_Init_p9
#define RankRow RankRow_p9
#define fn_8018CC64 fn_8018CC64_p9
#define fn_801D7610 fn_801D7610_p9
#define g_ccClass g_ccClass_p9
#define g_consecutiveWinsTier g_consecutiveWinsTier_p9
#define g_courseVariantIdx g_courseVariantIdx_p9
#define g_cupId g_cupId_p9
#define g_currentSceneState g_currentSceneState_p9
#define g_finalLapCoinJumpEnabled g_finalLapCoinJumpEnabled_p9
#define g_isCommHost g_isCommHost_p9
#define g_isPcbHost g_isPcbHost_p9
#define g_localPcbRole g_localPcbRole_p9
#define g_longRoundFlag g_longRoundFlag_p9
#define g_namCamFlag g_namCamFlag_p9
#define g_nonFirstFinishFlag g_nonFirstFinishFlag_p9
#define g_raceStarted g_raceStarted_p9
#define g_reverseRoundFlag g_reverseRoundFlag_p9
#define SetCourseParams_data_806CF10C lbl_806CF10C_p9
#define SetCourseParams_bss_806D1258 lbl_806D1258_p9
#define SetCourseParams_bss_806D1280 lbl_806D1280_p9
#define lbl_806D12AD lbl_806D12AD_p9
#define lbl_806D12AE lbl_806D12AE_p9
#define lbl_806D12AF lbl_806D12AF_p9
#define lbl_806D12B0 lbl_806D12B0_p9
#define lbl_806D12C0 lbl_806D12C0_p9
#define SetCourseParams_bss_806D12D8 lbl_806D12D8_p9
#define lbl_806D12E4 lbl_806D12E4_p9
#define lbl_806D4790 lbl_806D4790_p9
#define lbl_806D4798 lbl_806D4798_p9
#define memset memset_p9
#define SetCourseParams_bss_805AC600 ((KartSlot *)SetCourseParams_bss_805AC600)
#define SetCourseParams_bss_805D2948 ((RaceEntry *)SetCourseParams_bss_805D2948)
#define RaceSlot_ResetAll_bss_805D2938 ((int *)RaceSlot_ResetAll_bss_805D2938)
#define SetCourseParams_bss_805B24CC ((RankRow *)SetCourseParams_bss_805B24CC)
#define RaceResult_StoreLatest_bss_805B256C (*(volatile RankRow *)RaceResult_StoreLatest_bss_805B256C)
#define g_playerData ((unsigned char *)g_playerData)
#pragma use_lmw_stmw off
/* RaceFlow_ResetState_FullColdInit (0x8009D07C): cold reset of the race
 * flow state. Clears player data, eight race entries, kart slots and flow
 * flags; on the first call it also resets the ranking table.
 *
 * These objects share the .bss pool defined in SetCourseParams.c. Keep a
 * byte-addressed view because the eight score stores at pool+0x26338
 * extend into the first race entry at pool+0x26348. A four-element score
 * member indexed eight times would exceed that member's bounds.
 *
 */

typedef struct KartSlot {
    int character;      /* 0x00 */
    int variant;        /* 0x04 */
    int active;         /* 0x08 */
    int pad0C;
    int score;          /* 0x10 */
    unsigned char colorA;  /* 0x14 */
    unsigned char colorB;  /* 0x15 */
    unsigned char colorC;  /* 0x16 */
    unsigned char pad17;
} KartSlot;

typedef struct RankRow {
    int id;
    int group;
    float time;
    float best;
} RankRow;

typedef struct RaceEntry {
    unsigned char used;    /* 0x00 */
    unsigned char pad01;
    short count;           /* 0x02 */
    unsigned char pad04[0xC];
    int kart;              /* 0x10 */
    int driver;            /* 0x14 */
    unsigned char flagA;   /* 0x18 */
    unsigned char flagB;   /* 0x19 */
    unsigned char pad1A[2];
    int lap;               /* 0x1C */
    float time;            /* 0x20 */
    float lapTime;         /* 0x24 */
    unsigned char alive;   /* 0x28 */
    unsigned char pad29[3];
} RaceEntry;

/* The score view extends into the race-entry storage. */

extern const float lbl_806D4790; /* 0.0 */
extern const float lbl_806D4798; /* 1000.0 */

extern unsigned char lbl_806D12AD;
extern unsigned char lbl_806D12AE;
extern unsigned char lbl_806D12AF;
extern unsigned char lbl_806D12B0;
extern int lbl_806D12C0;
extern int SetCourseParams_bss_806D12D8;
extern unsigned char lbl_806D12E4[3];
extern volatile unsigned char SetCourseParams_bss_806D1258;
extern volatile int SetCourseParams_bss_806D1280;
extern int SetCourseParams_data_806CF10C;
extern unsigned char g_namCamFlag;
extern unsigned char g_isCommHost;
extern unsigned char g_isPcbHost;
extern unsigned char g_raceStarted;
extern unsigned char g_nonFirstFinishFlag;
extern unsigned char g_finalLapCoinJumpEnabled;
extern int g_currentSceneState;
extern int g_localPcbRole;
extern int g_consecutiveWinsTier;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_reverseRoundFlag;
extern int g_ccClass;

extern void *memset(void *, int, unsigned long);
extern void fn_801D7610(void *playerData, int enabled);
extern void fn_8018CC64(void);

static inline void RaceEntry_Init(RaceEntry *e, float zero, int enabled)
{
    e->used = 0;
    e->count = 0;
    e->kart = -1;
    e->driver = -1;
    e->flagA = 0;
    e->flagB = 0;
    e->lap = 0;
    e->time = zero;
    e->lapTime = zero;
    e->alive = enabled;
}

static inline void RaceEntries_Reset(RaceEntry *e, float zero, int enabled)
{
    int i;

    for (i = 0; i < 8; i++) {
        RaceEntry_Init(&e[i], zero, enabled);
    }
    SetCourseParams_bss_806D12D8 = 0;
}

#pragma push
/* fakematch (permuter): preserve the registers and ordered loads used by the lap reset.
 * natural: initialize each lap to zero and 1000.0f and reset the rank entries. */
#pragma opt_dead_assignments off
void RaceFlow_ResetState_FullColdInit(void)
{
    int i;

    memset(g_playerData, 0, 0x1DC);
    fn_801D7610(g_playerData, 1);
    RaceEntries_Reset(SetCourseParams_bss_805D2948, lbl_806D4790, 1);
    fn_8018CC64();

    lbl_806D12AD = 0;
    lbl_806D12AE = 0;
    lbl_806D12AF = 0;
    g_namCamFlag = 0;
    lbl_806D12C0 = 0;
    g_isCommHost = 0;
    g_currentSceneState = 2;
    g_isPcbHost = 0;
    g_localPcbRole = 0;
    g_consecutiveWinsTier = 0;
    lbl_806D12B0 = 0;
    g_cupId = 1;
    g_longRoundFlag = 0;
    g_courseVariantIdx = 0;
    g_reverseRoundFlag = 0;

    for (i = 0; i < 8; i++) {
        SetCourseParams_bss_805AC600[i].character = -1;
        SetCourseParams_bss_805AC600[i].variant = -1;
        SetCourseParams_bss_805AC600[i].active = 1;
        SetCourseParams_bss_805AC600[i].colorA = 0x24;
        SetCourseParams_bss_805AC600[i].colorB = 0x25;
        SetCourseParams_bss_805AC600[i].colorC = 0x26;
        SetCourseParams_bss_805AC600[i].score = 0;
        RaceSlot_ResetAll_bss_805D2938[i] = 0;
    }

    if (g_cupId >= 0 && g_longRoundFlag >= 0) {
        g_raceStarted = 0;
    }

    SetCourseParams_data_806CF10C = 0;
    if (!SetCourseParams_bss_806D1258) {
        RaceEntry *rank = SetCourseParams_bss_805D2948;
        volatile RankRow *row = SetCourseParams_bss_805B24CC;
        float limit, zero;
        int enabled = 1;

        row[0].id = 0;
        zero = *(volatile const float *)&lbl_806D4790;
        row[0].group = 0;
        limit = *(volatile const float *)&lbl_806D4798;
        row[0].time = zero;
        row[0].best = limit;
        for (i = 1; i < 5; ++i) {
            row[i].id = 0;
            row[i].group = 0;
            row[i].time = zero;
            row[i].best = limit;
        }
        for (i = 5; i < 10; i++) {
            row[i].id = 0;
            row[i].group = enabled;
            row[i].time = zero;
            row[i].best = limit;
        }
        RaceResult_StoreLatest_bss_805B256C.id = 0;
        RaceResult_StoreLatest_bss_805B256C.group = 0;
        RaceResult_StoreLatest_bss_805B256C.time = zero;
        RaceResult_StoreLatest_bss_805B256C.best = limit;
        SetCourseParams_bss_806D1280 = 4;
        SetCourseParams_bss_806D1258 = enabled;
        RaceEntries_Reset(rank, zero, enabled);
    }

    g_ccClass = 0;
    g_nonFirstFinishFlag = 0;
    g_finalLapCoinJumpEnabled = 0;
    lbl_806D12E4[0] = 0;
    lbl_806D12E4[1] = 0;
    lbl_806D12E4[2] = 0;
}

#pragma pop

#undef KartSlot
#undef RaceEntries_Reset
#undef RaceEntry
#undef RaceEntry_Init
#undef RankRow
#undef fn_8018CC64
#undef fn_801D7610
#undef g_ccClass
#undef g_consecutiveWinsTier
#undef g_courseVariantIdx
#undef g_cupId
#undef g_currentSceneState
#undef g_finalLapCoinJumpEnabled
#undef g_isCommHost
#undef g_isPcbHost
#undef g_localPcbRole
#undef g_longRoundFlag
#undef g_namCamFlag
#undef g_nonFirstFinishFlag
#undef g_raceStarted
#undef g_reverseRoundFlag
#undef SetCourseParams_data_806CF10C
#undef SetCourseParams_bss_806D1258
#undef SetCourseParams_bss_806D1280
#undef lbl_806D12AD
#undef lbl_806D12AE
#undef lbl_806D12AF
#undef lbl_806D12B0
#undef lbl_806D12C0
#undef SetCourseParams_bss_806D12D8
#undef lbl_806D12E4
#undef lbl_806D4790
#undef lbl_806D4798
#undef memset
#undef g_playerData
#undef SetCourseParams_bss_805AC600
#undef SetCourseParams_bss_805B24CC
#undef RaceResult_StoreLatest_bss_805B256C
#undef RaceSlot_ResetAll_bss_805D2938
#undef SetCourseParams_bss_805D2948
#pragma cplusplus off

/* ==== PlayerData_ResetForFlow.c ==== */
#define fn_801D7610 fn_801D7610_p8
#define memset memset_p8
#define g_playerData ((unsigned char *)g_playerData)
#pragma use_lmw_stmw off
extern void *memset(void *, int, unsigned long);
extern void fn_801D7610(void *playerData, int flag);

void PlayerData_ResetForFlow(void)
{
    memset(g_playerData, 0, 0x1DC);
    fn_801D7610(g_playerData, 1);
}

#undef fn_801D7610
#undef memset
#undef g_playerData
#pragma cplusplus off

/* ==== PlayerData_GetUnlockedItemIdByIndex_U8.c ==== */
#define PlayerData_ResolveUnlockedIdByIndex PlayerData_ResolveUnlockedIdByIndex_p7
#define g_playerData ((unsigned char *)g_playerData)
#pragma use_lmw_stmw off
extern int PlayerData_ResolveUnlockedIdByIndex(void *playerData, int index);

unsigned char PlayerData_GetUnlockedItemIdByIndex_U8(int index)
{
    return PlayerData_ResolveUnlockedIdByIndex(g_playerData, index);
}

#undef PlayerData_ResolveUnlockedIdByIndex
#undef g_playerData
#pragma cplusplus off

/* ==== PlayerData_ApplyItemUnlockById.c ==== */
#define fn_801D5F74 fn_801D5F74_p6
#define g_playerData ((unsigned char *)g_playerData)
#pragma use_lmw_stmw off
extern void fn_801D5F74(void *playerData, int id, int value);

void PlayerData_ApplyItemUnlockById(int id)
{
    fn_801D5F74(g_playerData, id, 1);
}

#undef fn_801D5F74
#undef g_playerData
#pragma cplusplus off

/* ==== SetCourseParams.c ==== */
C_REGION_END
#pragma cplusplus on
#define KartSlot KartSlot_p5
#define LapEntry LapEntry_p5
#define LapExtra LapExtra_p5
#define RankSlot RankSlot_p5
#define ResetRankSlot ResetRankSlot_p5
#define g_courseVariantIdx g_courseVariantIdx_p5
#define g_cupId g_cupId_p5
#define g_longRoundFlag g_longRoundFlag_p5
#define g_raceStarted g_raceStarted_p5
#define g_reverseRoundFlag g_reverseRoundFlag_p5
#define SetCourseParams_data_806CF10C lbl_806CF10C_p5
#define SetCourseParams_bss_806D1258 lbl_806D1258_p5
#define SetCourseParams_bss_806D1280 lbl_806D1280_p5
#define SetCourseParams_bss_806D12D8 lbl_806D12D8_p5
#define lbl_806D4790 lbl_806D4790_p5
#define lbl_806D4798 lbl_806D4798_p5
#define SetCourseParams_bss_805AC600 ((KartSlot *)SetCourseParams_bss_805AC600)
#define KartDriverArray_StaticCtor_bss_805AC6C0 ((unsigned char *)KartDriverArray_StaticCtor_bss_805AC6C0)
#define SetCourseParams_bss_805AC6CC ((unsigned char *)SetCourseParams_bss_805AC6CC)
#define SetCourseParams_bss_805B24CC ((LapEntry *)SetCourseParams_bss_805B24CC)
#define RaceResult_StoreLatest_bss_805B256C (*(volatile struct LapExtra *)RaceResult_StoreLatest_bss_805B256C)
#define SetCourseParams_bss_805B2580 ((unsigned char *)SetCourseParams_bss_805B2580)
#define g_playerData ((unsigned char *)g_playerData)
#define SetCourseParams_bss_805D275C ((unsigned char *)SetCourseParams_bss_805D275C)
#define RaceSlot_ResetAll_bss_805D2938 ((int *)RaceSlot_ResetAll_bss_805D2938)
#define SetCourseParams_bss_805D2948 ((RankSlot *)SetCourseParams_bss_805D2948)
#pragma use_lmw_stmw off
/* SetCourseParams (0x8009CBFC): select cup/round/variant and reset the
 * per-race kart, lap and rank slots.
 *
 * The target addresses these .bss objects pooled off one base. Compiled as
 * C++ (-lang=c++, extern "C" names) MWCC lays uninitialized globals out in
 * definition order, which matches; as C it uses first-use order.
 */

extern "C" {
typedef RaceKartSlot KartSlot;

typedef struct LapEntry {
    int a;
    int b;
    float c;
    float d;
} LapEntry;

struct LapExtra {
    LapEntry e;
    int f10;
};

typedef struct RankSlot {
    unsigned char active;
    unsigned char pad1;
    unsigned short count;
    unsigned char pad4[0xC];
    int target;
    int source;
    unsigned char flag18;
    unsigned char flag19;
    unsigned char pad1A[2];
    int timer;
    float value20;
    float value24;
    unsigned char enabled;
    unsigned char pad29[3];
} RankSlot;

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_reverseRoundFlag;
extern unsigned char g_raceStarted;
extern volatile unsigned char SetCourseParams_bss_806D1258;
extern int SetCourseParams_data_806CF10C;
extern volatile int SetCourseParams_bss_806D1280;
extern int SetCourseParams_bss_806D12D8;
extern volatile const float lbl_806D4790;
extern volatile const float lbl_806D4798;

static inline void ResetRankSlot(RankSlot *slot, float zero, int enabled)
{
    slot->active = 0;
    slot->count = 0;
    slot->target = -1;
    slot->source = -1;
    slot->flag18 = 0;
    slot->flag19 = 0;
    slot->timer = 0;
    slot->value20 = zero;
    slot->value24 = zero;
    slot->enabled = enabled;
}


static inline void ResetCourseRanks(RankSlot *rank, float zero, int enabled)
{
    int i;
    for (i = 0; i < 8; ++i) {
        ResetRankSlot(&rank[i], zero, enabled);
    }
    SetCourseParams_bss_806D12D8 = 0;
}

#pragma push
/* fakematch (permuter): preserve the registers and ordered loads used by the lap reset.
 * natural: initialize each lap to zero and 1000.0f and reset the rank entries. */
#pragma opt_dead_assignments off
/* fakematch (permuter): share the loop index with the following lap reset.
 * natural: reset the eight kart slots with a local index. */
static inline void ResetCourseKarts(int cup, int longRound, int variant, int reverse, int &i)
{
    g_cupId = cup;
    g_longRoundFlag = longRound;
    g_courseVariantIdx = variant;
    g_reverseRoundFlag = reverse;
    for (i = 0; i < 8; ++i) {
        SetCourseParams_bss_805AC600[i].driverId = -1;
        SetCourseParams_bss_805AC600[i].charId = -1;
        SetCourseParams_bss_805AC600[i].field8 = 1;
        SetCourseParams_bss_805AC600[i].items[0] = 0x24;
        SetCourseParams_bss_805AC600[i].items[1] = 0x25;
        SetCourseParams_bss_805AC600[i].items[2] = 0x26;
        SetCourseParams_bss_805AC600[i].kartVariant = 0;
#ifdef __MWERKS__
        RaceSlot_ResetAll_bss_805D2938[i] = 0;
#else
        /* This eight-word clear crosses from the four counters into the
         * first four words of the adjacent rank table in the game image. */
        unsigned char *counter = i < 4
            ? (unsigned char *)RaceSlot_ResetAll_bss_805D2938 + 4 * i
            : (unsigned char *)SetCourseParams_bss_805D2948 + 4 * (i - 4);
        for (int byte = 0; byte < 4; ++byte) {
            counter[byte] = 0;
        }
#endif
    }
    /* fakematch: the target reloads both globals after the slot loop;
     * natural code: if (g_cupId >= 0 && g_longRoundFlag >= 0) */
    if (*(volatile int *)&g_cupId >= 0 && *(volatile int *)&g_longRoundFlag >= 0) {
        g_raceStarted = 0;
    }
}

int SetCourseParams(int cup, int longRound, int variant, int reverse)
{
    int i;

    if (cup < 0 || cup >= 17) {
        return 0;
    }
    if (longRound < 0 || longRound >= 2) {
        return 0;
    }
    ResetCourseKarts(cup, longRound, variant, reverse, i);
    SetCourseParams_data_806CF10C = 0;
    if (!SetCourseParams_bss_806D1258) {
        RankSlot *rank = SetCourseParams_bss_805D2948;
        volatile LapEntry *lap = SetCourseParams_bss_805B24CC;
        float limit, zero;
        int enabled = 1;

        lap[0].a = 0;
        zero = lbl_806D4790;
        lap[0].b = 0;
        limit = lbl_806D4798;
        lap[0].c = zero;
        lap[0].d = limit;
        for (i = 1; i < 5; ++i) {
            lap[i].a = 0;
            lap[i].b = 0;
            lap[i].c = zero;
            lap[i].d = limit;
        }
        for (i = 5; i < 10; i++) {
            lap[i].a = 0;
            lap[i].b = enabled;
            lap[i].c = zero;
            lap[i].d = limit;
        }
        RaceResult_StoreLatest_bss_805B256C.e.a = 0;
        RaceResult_StoreLatest_bss_805B256C.e.b = 0;
        RaceResult_StoreLatest_bss_805B256C.e.c = zero;
        RaceResult_StoreLatest_bss_805B256C.e.d = limit;
        SetCourseParams_bss_806D1280 = 4;
        SetCourseParams_bss_806D1258 = enabled;
        ResetCourseRanks(rank, zero, enabled);
    }
    return 1;
}


static inline void ResetDefaultLap(volatile LapEntry *lap, int enabled, float zero, float limit)
{
    lap->a = 0;
    lap->b = enabled;
    lap->c = zero;
    lap->d = limit;
}

/* The constructor inlines the default course reset. Its lap loads and rank
 * stores use a different register order from the parameterized entry point. */
static inline void SetDefaultCourseParameters(void)
{
    int i;

    ResetCourseKarts(1, 0, 0, 0, i);
    SetCourseParams_data_806CF10C = 0;
    if (!SetCourseParams_bss_806D1258) {
        volatile LapEntry *lap = SetCourseParams_bss_805B24CC;
        RankSlot *rank = SetCourseParams_bss_805D2948;
        float zero, limit;
        int enabled = 1;

        lap[0].a = 0;
        zero = lbl_806D4790;
        lap[0].b = 0;
        limit = lbl_806D4798;
        lap[0].c = zero;
        lap[0].d = limit;
        for (i = 1; i < 5; ++i) {
            ResetDefaultLap(&lap[i], 0, zero, limit);
        }
        for (i = 5; i < 10; i++) {
            ResetDefaultLap(&lap[i], enabled, zero, limit);
        }
        ResetDefaultLap(&RaceResult_StoreLatest_bss_805B256C.e, 0, zero, limit);
        SetCourseParams_bss_806D1280 = 4;
        SetCourseParams_bss_806D1258 = enabled;
        ResetCourseRanks(rank, zero, 1);
    }
}

}
#undef KartSlot
#undef LapEntry
#undef LapExtra
#undef RankSlot
#pragma pop

#undef ResetRankSlot
#undef g_courseVariantIdx
#undef g_cupId
#undef g_longRoundFlag
#undef g_raceStarted
#undef g_reverseRoundFlag
#undef SetCourseParams_data_806CF10C
#undef SetCourseParams_bss_806D1258
#undef SetCourseParams_bss_806D1280
#undef SetCourseParams_bss_806D12D8
#undef lbl_806D4790
#undef lbl_806D4798
#undef g_playerData
#undef SetCourseParams_bss_805AC600
#undef KartDriverArray_StaticCtor_bss_805AC6C0
#undef SetCourseParams_bss_805AC6CC
#undef SetCourseParams_bss_805B24CC
#undef RaceResult_StoreLatest_bss_805B256C
#undef SetCourseParams_bss_805B2580
#undef SetCourseParams_bss_805D275C
#undef RaceSlot_ResetAll_bss_805D2938
#undef SetCourseParams_bss_805D2948
#pragma cplusplus off
C_REGION_BEGIN

/* ==== RaceData_8009BEF4.c ==== */
#define CharacterData CharacterData_p4
#define CourseData CourseData_p4
#define CourseDir CourseDir_p4
#define DisplayState DisplayState_p4
#define GetStartPositionPtr GetStartPositionPtr_p4
#define RankEntry RankEntry_p4
#define Vec3f Vec3f_p4
#define g_ccClass g_ccClass_p4
#define g_characterDataTable g_characterDataTable_p4
#define g_courseScene3D g_courseScene3D_p4
#define g_courseVariantIdx g_courseVariantIdx_p4
#define g_cupId g_cupId_p4
#define g_gameMode g_gameMode_p4
#define g_longRoundFlag g_longRoundFlag_p4
#define g_raceStarted g_raceStarted_p4
#define g_reverseRoundFlag g_reverseRoundFlag_p4
#define g_timerModeEnabled g_timerModeEnabled_p4
#define SetCourseParams_rodata_80320604 lbl_80320604_p4
#define RaceScene_GetPerspFovyForCup_data_80401118 lbl_80401118_p4
#define GetCoinSpawnTable_data_8040B218 lbl_8040B218_p4
#define DebugOverlay_GetCupLabel_data_8040B318 lbl_8040B318_p4
#define SetCourseParams_data_8040B90C lbl_8040B90C_p4
#define lbl_80598A60 lbl_80598A60_p4
#define DebugOverlay_GetLongRoundLabel_data_806CF100 lbl_806CF100_p4
#define SetCourseParams_bss_806D1278 lbl_806D1278_p4
#define SetCourseParams_bss_806D1280 lbl_806D1280_p4
#define lbl_806D46CC lbl_806D46CC_p4
#define lbl_806D46D4 lbl_806D46D4_p4
#define lbl_806D46DC lbl_806D46DC_p4
#define lbl_806D4790 lbl_806D4790_p4
#define SetCourseParams_bss_805B2580 ((unsigned char *)SetCourseParams_bss_805B2580)
#define RaceResult_StoreLatest_bss_805B256C (*(RankEntry *)RaceResult_StoreLatest_bss_805B256C)
#define SetCourseParams_bss_805B24CC ((RankEntry (*)[5])SetCourseParams_bss_805B24CC)
#define SetCourseParams_bss_805AC6CC ((unsigned char *)SetCourseParams_bss_805AC6CC)
#define RaceSlot_ResetAll_bss_805D2938 ((int *)RaceSlot_ResetAll_bss_805D2938)
#pragma use_lmw_stmw off
/* --- owned .data 0x8040E1C4..0x8040E450 (tools/own_data.py) --- */
extern char lbl_806D46CC[];
extern char lbl_806D46D4[];
extern char lbl_806D46DC[];
extern const unsigned int SetCourseParams_rodata_80320604[6];
#pragma force_active on
void *DebugOverlay_GetDaytimeLabel_data_8040E1C4[163] = {
    (void *)&lbl_806D46CC,
    (void *)&lbl_806D46D4,
    (void *)&lbl_806D46DC,
    (void *)&SetCourseParams_rodata_80320604,
    (void *)TEXT_WORD('E', 'R', 'R', 'O'),
    (void *)TEXT_WORD('R', '!', ' ', 'N'),
    (void *)TEXT_WORD('o', ' ', 's', 't'),
    (void *)TEXT_WORD('a', 'g', 'e', ' '),
    (void *)TEXT_WORD('n', 'u', 'm', 'b'),
    (void *)TEXT_WORD('e', 'r', '.', 0),
    (void *)TEXT_WORD('E', 'R', 'R', 'O'),
    (void *)TEXT_WORD('R', '!', ' ', 'N'),
    (void *)TEXT_WORD('o', ' ', 's', 't'),
    (void *)TEXT_WORD('a', 'g', 'e', ' '),
    (void *)TEXT_WORD('t', 'y', 'p', 'e'),
    (void *)TEXT_WORD('.', 0, 0, 0),
    (void *)0x2B,
    (void *)0x2D,
    (void *)0x39,
    (void *)0x2B,
    (void *)0x5D,
    (void *)0x39,
    (void *)0x2D,
    (void *)0x5C,
    (void *)0x73,
    (void *)0x5D,
    (void *)0x5B,
    (void *)0x71,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x39,
    (void *)0x5B,
    (void *)0x4E,
    (void *)0x3D,
    (void *)0x4E,
    (void *)0x3E,
    (void *)0x8,
    (void *)0x22,
    (void *)0x2B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3D,
    (void *)0x2D,
    (void *)0x5C,
    (void *)0x2B,
    (void *)0x32,
    (void *)0x69,
    (void *)0x46,
    (void *)0x50,
    (void *)0x40,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x39,
    (void *)0x5B,
    (void *)0x4A,
    (void *)0x31,
    (void *)0x2E,
    (void *)0x32,
    (void *)0x1A,
    (void *)0x46,
    (void *)0x50,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x2B,
    (void *)0x39,
    (void *)0x32,
    (void *)0x72,
    (void *)0x4E,
    (void *)0x46,
    (void *)0x72,
    (void *)0x54,
    (void *)0x8,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x3D,
    (void *)0x2D,
    (void *)0x5C,
    (void *)0x17,
    (void *)0x17,
    (void *)0x17,
    (void *)0x8,
    (void *)0x8,
    (void *)0x8,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F
};
#pragma force_active reset
/* Race/course data accessors (0x8009BEF4..0x8009CBFC): display buffers,
 * race result ranking, the per-course data table (SetCourseParams_data_8040B90C, indexed
 * [cup][longRound], with per-reverse and per-variant sub-arrays), kart
 * slots and debug overlay labels. */

#include "game/types/Vec3f.h"

#include "game/types/RankEntry.h"

typedef struct CourseDir {
    void *finishLine;           /* 0x00 */
    Vec3f *startPos;            /* 0x04 */
    float startYaw;             /* 0x08 */
    void *bgmPath;              /* 0x0C */
    void *model[4];             /* 0x10 */
    void *modelTimer[4];        /* 0x20 */
    void *objectTable[4];       /* 0x30 */
    void *bgm[4];               /* 0x40 */
    void *unk50[4];             /* 0x50 */
    void *collision[4];         /* 0x60 */
} CourseDir;

typedef struct CourseData {
    void *unk0;                 /* 0x000 */
    void *jointNames[4];        /* 0x004 */
    void *collisionBin[4];      /* 0x014 */
    CourseDir dir[2];           /* 0x024 */
    void *variantTable[4];      /* 0x104 */
} CourseData;

typedef RaceKartSlot KartSlot;

#include "game/types/CharacterData.h"

typedef struct DisplayState {
    unsigned char pad[0x21];
    signed char bufferIndex;
} DisplayState;

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_reverseRoundFlag;
extern int g_timerModeEnabled;
extern int g_ccClass;
extern int g_gameMode;
extern unsigned char g_raceStarted;
extern void *g_courseScene3D;
extern void *SetCourseParams_bss_806D1278;
extern void *SetCourseParams_bss_806D1280;
extern const float lbl_806D4790;

extern DisplayState lbl_80598A60;

extern CourseData SetCourseParams_data_8040B90C[][2];
extern void *GetCoinSpawnTable_data_8040B218[][2][2][2];

extern unsigned char RaceScene_GetPerspFovyForCup_data_80401118[];
extern CharacterData g_characterDataTable[15];
extern void *DebugOverlay_GetLongRoundLabel_data_806CF100[2];
extern void *DebugOverlay_GetCupLabel_data_8040B318[17];

























static inline Vec3f *GetStartPositionPtr(int i)
{
    if (i < 0) {
        return 0;
    }
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return &SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].startPos[i];
}


















void SetReverseRoundFlag(int v)
{
    g_reverseRoundFlag = v;
}

void *DebugOverlay_GetCupLabel(int i)
{
    if (i <= -1) {
        i = g_cupId;
    }
    if (i >= 17) {
        return 0;
    }
    return DebugOverlay_GetCupLabel_data_8040B318[i];
}

void *DebugOverlay_GetLongRoundLabel(int i)
{
    if (i <= -1) {
        i = g_longRoundFlag;
    }
    if (i >= 2) {
        return 0;
    }
    return DebugOverlay_GetLongRoundLabel_data_806CF100[i];
}

void *DebugOverlay_GetDaytimeLabel(int i)
{
    if (i <= -1) {
        i = g_courseVariantIdx;
    }
    if (i >= 4) {
        return 0;
    }
    return DebugOverlay_GetDaytimeLabel_data_8040E1C4[i];
}

int SetTimerModeEnabled(int v)
{
    g_timerModeEnabled = v;
    return 1;
}

int IsTimerModeEnabled(void)
{
    return g_timerModeEnabled;
}

void RaceSlot_ResetAll(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        SetCourseParams_bss_805AC600[i].driverId = -1;
        SetCourseParams_bss_805AC600[i].charId = -1;
        SetCourseParams_bss_805AC600[i].field8 = 1;
        SetCourseParams_bss_805AC600[i].items[0] = 0x24;
        SetCourseParams_bss_805AC600[i].items[1] = 0x25;
        SetCourseParams_bss_805AC600[i].items[2] = 0x26;
        SetCourseParams_bss_805AC600[i].kartVariant = 0;
        RaceSlot_ResetAll_bss_805D2938[i] = 0;
    }
}

int RaceSlot_InitSlot(int i, int driver, int chara, int f8, int fc)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    if (driver < 0 || driver >= 8) {
        return 0;
    }
    if (chara < 0 || chara >= 15) {
        return 0;
    }
    SetCourseParams_bss_805AC600[i].driverId = driver;
    SetCourseParams_bss_805AC600[i].charId = chara;
    SetCourseParams_bss_805AC600[i].field8 = f8;
    SetCourseParams_bss_805AC600[i].fieldC = fc;
    SetCourseParams_bss_805AC600[i].kartVariant = 0;
    return 1;
}

int RaceSlot_SetItemSlotByte(int i, int slot, unsigned char v)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    if (slot < 0 || slot >= 3) {
        return 0;
    }
    SetCourseParams_bss_805AC600[i].items[slot] = v;
    return 1;
}

int RaceSlot_SetDriverPtr(int i, int v)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    SetCourseParams_bss_805AC600[i].kartVariant = v;
    return 1;
}

int GetKartSlotKartVariant(int i)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    return SetCourseParams_bss_805AC600[i].kartVariant;
}

int RaceSlot_GetDriverId(int i)
{
    if (i < 0 || i >= 8) {
        return -1;
    }
    return SetCourseParams_bss_805AC600[i].driverId;
}

int GetKartSlotCharId(int i)
{
    if (i < 0 || i >= 8) {
        return -1;
    }
    return SetCourseParams_bss_805AC600[i].charId;
}

CharacterData *GetCharacterDataEntry(int i)
{
    if (i < 0 || i >= 15) {
        return 0;
    }
    return &g_characterDataTable[i];
}

void *GetCharacterName(int i)
{
    if (i < 0 || i >= 15) {
        return 0;
    }
    return g_characterDataTable[i].name;
}

void *GetKartModelNameEntry(int chara, int kart)
{
    int k;

    if (chara < 0 || chara >= 15) {
        return 0;
    }
    k = kart;
    if (kart == -1) {
        k = 0;
    }
    if (kart == 3) {
        k = 2;
    }
    return RaceScene_GetPerspFovyForCup_data_80401118 + k * 0x9C + chara * 0xC;
}

int GetKartStartSlot(int driver)
{
    int i;

    if (driver <= -1 || driver >= 6) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (driver == SetCourseParams_bss_805AC600[i].driverId) {
            return i;
        }
    }
    return -1;
}

int GetStartPosition(int i, float *x, float *y, float *z)
{
    Vec3f *p = GetStartPositionPtr(i);

    if (p == 0) {
        return 0;
    }
    if (x != 0) {
        *x = p->x;
    }
    if (y != 0) {
        *y = p->y;
    }
    if (z != 0) {
        *z = p->z;
    }
    return 1;
}

float GetCourseStartYaw(void)
{
    if (g_cupId < 0) {
        return lbl_806D4790;
    }
    if (g_longRoundFlag < 0) {
        return lbl_806D4790;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].startYaw;
}

void *GetCollisionBinFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].collisionBin[g_courseVariantIdx];
}

void *GetJointNameTable(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].jointNames[g_courseVariantIdx];
}

void *GetCollisionFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].collision[g_courseVariantIdx];
}

void *GetCourseObjectTable(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].objectTable[g_courseVariantIdx];
}

void *GetCourseModelFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_timerModeEnabled == 0) {
        return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].model[g_courseVariantIdx];
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].modelTimer[g_courseVariantIdx];
}

void *GetFinishLineSegment(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].finishLine;
}

void *CourseVariantTableLookup(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].variantTable[g_courseVariantIdx];
}

void *GetCourseBgmEntry(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].bgm[g_courseVariantIdx];
}

void *GetCoinSpawnTable(void)
{
    int cup = g_cupId - 1;
    int cc = g_ccClass == 2;
    int lr = g_longRoundFlag;
    int rev = g_reverseRoundFlag;

    if (cup < 0) {
        return 0;
    }
    if (lr < 0) {
        return 0;
    }
    if (rev < 0) {
        return 0;
    }
    if (cc < 0) {
        return 0;
    }
    if (g_gameMode == 1) {
        return GetCoinSpawnTable_data_8040B218[cup][lr][rev][cc];
    }
    return GetCoinSpawnTable_data_8040B218[cup][lr][rev][0];
}

void *GetCourseBgmFilePath(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].bgmPath;
}

int IsRaceStarted(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return g_raceStarted;
}

void SetRaceStartFlag(unsigned char v)
{
    if (g_cupId < 0) {
        return;
    }
    if (g_longRoundFlag < 0) {
        return;
    }
    g_raceStarted = v;
}

void *GetCourseScene3D(void)
{
    return g_courseScene3D;
}

void SetCourseScene3D(void *p)
{
    g_courseScene3D = p;
}

void *GetPlayerCarObject(void)
{
    return SetCourseParams_bss_806D1278;
}

void SetPlayerCarObject(void *p)
{
    SetCourseParams_bss_806D1278 = p;
}

void *GetRaceContextPtr(void)
{
    return SetCourseParams_bss_805AC6CC;
}

int RaceResult_InsertSortedRank(int a, int b, float score, float time)
{
    RankEntry *e;
    int off;
    int i;
    int j;

    off = g_longRoundFlag * 0x50;
    e = (RankEntry *)((unsigned char *)SetCourseParams_bss_805B24CC + off);

    for (i = 0; i < 5; i++) {
        if (lbl_806D4790 == e[i].time || time <= e[i].time) {
            break;
        }
    }
    if (i >= 5) {
        return -1;
    }
    if (i != 4) {
        for (j = 4; j > i; j--) {
            e[j].a = e[j - 1].a;
            e[j].b = e[j - 1].b;
            e[j].score = e[j - 1].score;
            e[j].time = e[j - 1].time;
        }
    }
    e[i].a = a;
    {
        unsigned char *u = (unsigned char *)SetCourseParams_bss_805B24CC;
        RankEntry *t;

        u += off;
        t = (RankEntry *)u + i;
        t->b = b;
        t->score = score;
        t->time = time;
    }
    return i;
}

RankEntry *RaceResult_GetRankEntry(int i)
{
    if (i < 0 || i >= 5) {
        return 0;
    }
    return &SetCourseParams_bss_805B24CC[g_longRoundFlag][i];
}

void RaceResult_StoreLatest(int a, int b, float score, float time)
{
    RaceResult_StoreLatest_bss_805B256C.a = a;
    RaceResult_StoreLatest_bss_805B256C.b = b;
    RaceResult_StoreLatest_bss_805B256C.score = score;
    RaceResult_StoreLatest_bss_805B256C.time = time;
}

void SetRaceResultLatestPtr(void *p)
{
    SetCourseParams_bss_806D1280 = p;
}

int GetDisplayBufferIndex(void)
{
    return lbl_80598A60.bufferIndex - 1;
}

void *GetDisplayContext(int i)
{
    if (i < 0 || i > 3) {
        return 0;
    }
    return SetCourseParams_bss_805B2580 + (i << 15);
}

#undef CharacterData
#undef CourseData
#undef CourseDir
#undef DisplayState
#undef GetStartPositionPtr
#undef RankEntry
#undef Vec3f
#undef g_ccClass
#undef g_characterDataTable
#undef g_courseScene3D
#undef g_courseVariantIdx
#undef g_cupId
#undef g_gameMode
#undef g_longRoundFlag
#undef g_raceStarted
#undef g_reverseRoundFlag
#undef g_timerModeEnabled
#undef SetCourseParams_rodata_80320604
#undef RaceScene_GetPerspFovyForCup_data_80401118
#undef GetCoinSpawnTable_data_8040B218
#undef DebugOverlay_GetCupLabel_data_8040B318
#undef SetCourseParams_data_8040B90C
#undef lbl_80598A60
#undef DebugOverlay_GetLongRoundLabel_data_806CF100
#undef SetCourseParams_bss_806D1278
#undef SetCourseParams_bss_806D1280
#undef lbl_806D46CC
#undef lbl_806D46D4
#undef lbl_806D46DC
#undef lbl_806D4790
#undef SetCourseParams_bss_805AC6CC
#undef SetCourseParams_bss_805B24CC
#undef RaceResult_StoreLatest_bss_805B256C
#undef SetCourseParams_bss_805B2580
#undef RaceSlot_ResetAll_bss_805D2938
#pragma cplusplus off

/* ==== VSMode_SeedRandomItemSequence.c ==== */
#define KartSlot KartSlot_p3
#define KartSlot_Set KartSlot_Set_p3
#define rand rand_p3
#define SetCourseParams_bss_805AC600 ((KartSlot *)SetCourseParams_bss_805AC600)
#pragma use_lmw_stmw off
/* VSMode_SeedRandomItemSequence (0x8009BDC0): fill `count` consecutive kart
 * slots starting at `slot` with CPU drivers (driverId 6) whose characters are
 * drawn at random without repetition from the 13 selectable characters;
 * `exclude` (the player's character) is never drawn. Returns the next slot. */

extern int rand(void);

typedef struct KartSlot {
    int driverId;           /* 0x00 */
    int charId;             /* 0x04 */
    int field8;             /* 0x08 */
    int fieldC;             /* 0x0C */
    int kartVariant;        /* 0x10 */
    unsigned char items[3]; /* 0x14 */
    unsigned char pad17;
} KartSlot;

static inline void KartSlot_Set(int i, int driver, int chr)
{
    if (i < 0 || i >= 8 || chr < 0 || chr >= 15) {
        return;
    }
    SetCourseParams_bss_805AC600[i].driverId = driver;
    SetCourseParams_bss_805AC600[i].charId = chr;
    SetCourseParams_bss_805AC600[i].field8 = 1;
    SetCourseParams_bss_805AC600[i].fieldC = 0;
    SetCourseParams_bss_805AC600[i].kartVariant = 0;
}

#pragma use_lmw_stmw on
int VSMode_SeedRandomItemSequence(int slot, int exclude, int count)
{
    unsigned char used[13];
    int i;
    int chr;

    for (i = 0; i < 13; i++) {
        used[i] = 0;
    }
    used[exclude] = 1;
    for (i = 0; i < count; i++) {
        do {
            chr = rand() % 13;
        } while (used[chr]);
        used[chr] = 1;
        KartSlot_Set(slot, 6, chr);
        slot++;
    }
    return slot;
}

#pragma use_lmw_stmw off
#undef KartSlot
#undef KartSlot_Set
#undef rand
#undef SetCourseParams_bss_805AC600
#pragma cplusplus off

/* ==== RankSlot_AppendOrUpdate.c ==== */
#define RankSlot RankSlot_p2
#define RankSlotTime RankSlotTime_p2
#define SetCourseParams_bss_806D12D8 lbl_806D12D8_p2
#define SetCourseParams_bss_805D2948 ((RankSlot *)SetCourseParams_bss_805D2948)
#pragma use_lmw_stmw off
typedef struct RankSlotTime {
    unsigned short v[5];
} RankSlotTime;

typedef struct RankSlot {
    unsigned char kart;
    unsigned char pad01;
    unsigned short time[6];
    unsigned char pad0e[2];
    int field10;
    int field14;
    unsigned char field18;
    unsigned char field19;
    unsigned char pad1a[2];
    int field1c;
    float field20;
    float field24;
    unsigned char field28;
    unsigned char pad29[3];
} RankSlot;

extern int SetCourseParams_bss_806D12D8;

int RankSlot_AppendOrUpdate(unsigned char kart, int a1, int a2, RankSlotTime *time,
                            unsigned char b18, unsigned char b19, int a1c, unsigned char b28,
                            float f20, float f24, int index)
{
    int slot = SetCourseParams_bss_806D12D8;
    RankSlot *p;

    if (index > -1) {
        slot = index;
    }
    if (slot >= 8) {
        return -1;
    }
    p = &SetCourseParams_bss_805D2948[slot];
    SetCourseParams_bss_806D12D8 = slot + 1;
    p->kart = kart;
    p->field10 = a1;
    p->field14 = a2;
    p->field18 = b18;
    p->field19 = b19;
    p->field1c = a1c;
    p->field20 = f20;
    p->field24 = f24;
    p->field28 = b28;
    if (time == 0) {
        p->time[0] = 0;
    } else {
        p->time[0] = time->v[0];
        p->time[1] = time->v[1];
        p->time[2] = time->v[2];
        p->time[3] = time->v[3];
        p->time[4] = time->v[4];
        p->time[5] = 0;
    }
    return slot;
}

#undef RankSlot
#undef RankSlotTime
#undef SetCourseParams_bss_806D12D8
#undef SetCourseParams_bss_805D2948
#pragma cplusplus off

/* ==== RaceSys_8009BAC4.c ==== */
#define RankSlot RankSlot_p1
#define g_courseVariantIdx g_courseVariantIdx_p1
#define g_cupId g_cupId_p1
#define g_currentSceneState g_currentSceneState_p1
#define g_gameMode g_gameMode_p1
#define g_isPcbHost g_isPcbHost_p1
#define g_kartVariant g_kartVariant_p1
#define g_localPcbRole g_localPcbRole_p1
#define g_longRoundFlag g_longRoundFlag_p1
#define g_raceFrameCounterLo2digits g_raceFrameCounterLo2digits_p1
#define TaMode_GetDemoCameraBookend_data_8040DE94 lbl_8040DE94_p1
#define lbl_806D12AD lbl_806D12AD_p1
#define SetCourseParams_bss_806D12D8 lbl_806D12D8_p1
#define lbl_806D4790 lbl_806D4790_p1
#define lbl_806D4794 lbl_806D4794_p1
#define SetCourseParams_bss_805D2948 ((RankSlot *)SetCourseParams_bss_805D2948)
#pragma use_lmw_stmw off
/* Race/session accessors and setters (0x8009BAC4..0x8009BD04). */

typedef struct RankSlot {
    unsigned char active;
    unsigned char pad1;
    unsigned short count;
    unsigned char pad4[0xC];
    int target;
    int source;
    unsigned char flag18;
    unsigned char flag19;
    unsigned char pad1A[2];
    int timer;
    float value20;
    float value24;
    unsigned char enabled;
    unsigned char pad29[3];
} RankSlot;

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_currentSceneState;
extern int g_gameMode;
extern int g_raceFrameCounterLo2digits;
extern unsigned char lbl_806D12AD;
extern int g_kartVariant;
extern int g_localPcbRole;
extern signed char g_isPcbHost;
extern int SetCourseParams_bss_806D12D8;

extern const float lbl_806D4790;
extern const float lbl_806D4794;









RankSlot *RankSlot_GetByIndex(int i)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    return &SetCourseParams_bss_805D2948[i];
}

void ItemUse_ResetAllKartUseSlots(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        RankSlot *s = &SetCourseParams_bss_805D2948[i];
        s->active = 0;
        s->count = 0;
        s->target = -1;
        s->source = -1;
        s->flag18 = 0;
        s->flag19 = 0;
        s->timer = 0;
        s->value20 = lbl_806D4790;
        s->value24 = lbl_806D4790;
        s->enabled = 1;
    }
    SetCourseParams_bss_806D12D8 = 0;
}

void SetSyncTarget(int v)
{
    g_currentSceneState = v;
}

void SetLocalPcbRole(int role)
{
    g_localPcbRole = role;
    g_isPcbHost = role == 1;
}

int PcbRole_PromoteToClientConfirmed(int arg)
{
    if (g_localPcbRole < 2 || g_localPcbRole > 4) {
        return 0;
    }
    g_localPcbRole = 5;
    return arg;
}

void SetKartVariant(int v)
{
    g_kartVariant = v;
}

void SetCardVolumeFlagByte(unsigned char v)
{
    lbl_806D12AD = v;
}

int BattleRoulette_TickAndGetCounter(void)
{
    if (g_gameMode == 2) {
        g_raceFrameCounterLo2digits++;
    }
    return g_raceFrameCounterLo2digits;
}

int Input_IsItemButtonPressed(int buttons)
{
    if ((g_currentSceneState == 4 || g_currentSceneState == 5) && (buttons & 0x2000)) {
        return 1;
    }
    if (buttons & 0xC000) {
        return 1;
    }
    return 0;
}

#undef RankSlot
#undef g_courseVariantIdx
#undef g_cupId
#undef g_currentSceneState
#undef g_gameMode
#undef g_isPcbHost
#undef g_kartVariant
#undef g_localPcbRole
#undef g_longRoundFlag
#undef g_raceFrameCounterLo2digits
#undef TaMode_GetDemoCameraBookend_data_8040DE94
#undef lbl_806D12AD
#undef SetCourseParams_bss_806D12D8
#undef lbl_806D4790
#undef lbl_806D4794
#undef SetCourseParams_bss_805D2948
#pragma cplusplus off


/* ==== RaceScene_GetPerspFovyForCup ==== */
#pragma use_lmw_stmw off
float RaceScene_GetPerspFovyForCup(void)
{
    if (g_cupId < 0) {
        return lbl_806D4790;
    }
    if (g_longRoundFlag < 0) {
        return lbl_806D4790;
    }
    if (g_courseVariantIdx < 0) {
        return lbl_806D4790;
    }
    switch (g_cupId) {
    case 2:
        return lbl_8040DDB4[g_longRoundFlag][g_courseVariantIdx];
    case 3:
        return lbl_8040DDD4[g_longRoundFlag][g_courseVariantIdx];
    case 4:
        return lbl_8040DDF4[g_longRoundFlag][g_courseVariantIdx];
    case 5:
        return lbl_8040DE14[g_longRoundFlag][g_courseVariantIdx];
    case 6:
        return lbl_8040DE34[g_longRoundFlag][g_courseVariantIdx];
    }
    return lbl_806D4794;
}

/* ==== TaMode_GetDemoCameraBookend ==== */
/* Race/session accessors and setters (0x8009B98C..0x8009B9D0). */

#include "game/types/RankSlot.h"

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_currentSceneState;
extern int g_gameMode;
extern int g_raceFrameCounterLo2digits;
extern unsigned char lbl_806D12AD;
extern int g_kartVariant;
extern int g_localPcbRole;
extern signed char g_isPcbHost;
extern int SetCourseParams_bss_806D12D8;
extern const float lbl_806D4790;
extern const float lbl_806D4794;

void *TaMode_GetDemoCameraBookend(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return (unsigned char *)TaMode_GetDemoCameraBookend_data_8040DE94 + g_cupId * 0x30 + g_longRoundFlag * 0x18;
}

/* ==== card-name check ==== */
#include "game/types/text_word.h"
/* NameCheck: card-name filter (0x80099994..0x8009B98C), merged from
 * NameCheck_CardName.c + NameCheck_ScanBanned.c.
 *
 * Both functions address their tables through this TU's .rodata section
 * anchor (0x80318270, +0x10000 for offsets past 32K), so the TU owns the whole
 * pool 0x80318270..0x80320960; the tables and strings the code reads are
 * static objects, everything referenced from other TUs keeps its global name.
 * docs/mwcc_internals.md "Vreg numbering" (NameCheck_CardName).
 */
#include "game/NameCheck_ScanBanned_private.h"

extern NameCode *wcscpy(NameCode *, const NameCode *);
extern void DebugPrintf(const char *, ...);
extern unsigned int wcslen(const unsigned short *);
extern unsigned char NameCheck_ScanBannedWords(unsigned short *);



/* --- .rodata 0x80318270..0x8031B7C0 (tools/data2c.py) --- */
#pragma force_active on
/* element type read off the values (all floats), not from code */
const float NameCheck_CardName_rodata_80318270[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};
const char lbl_8031866C[] = "cart_mario.dat";
const char lbl_8031867C[] = "cart_mario_mid.dat";
const char lbl_80318690[] = "cart_mario_low.dat";
const char lbl_803186A4[] = "cart_luigi.dat";
const char lbl_803186B4[] = "cart_luigi_mid.dat";
const char lbl_803186C8[] = "cart_luigi_low.dat";
const char lbl_803186DC[] = "cart_wario.dat";
const char lbl_803186EC[] = "cart_wario_mid.dat";
const char lbl_80318700[] = "cart_wario_low.dat";
const char lbl_80318714[] = "cart_peach.dat";
const char lbl_80318724[] = "cart_peach_mid.dat";
const char lbl_80318738[] = "cart_peach_low.dat";
const char lbl_8031874C[] = "cart_koopa.dat";
const char lbl_8031875C[] = "cart_koopa_mid.dat";
const char lbl_80318770[] = "cart_koopa_low.dat";
const char lbl_80318784[] = "cart_kinopio.dat";
const char lbl_80318798[] = "cart_kinopio_mid.dat";
const char lbl_803187B0[] = "cart_kinopio_low.dat";
const char lbl_803187C8[] = "cart_donkey.dat";
const char lbl_803187D8[] = "cart_donkey_mid.dat";
const char lbl_803187EC[] = "cart_donkey_low.dat";
const char lbl_80318800[] = "cart_yoshi.dat";
const char lbl_80318810[] = "cart_yoshi_mid.dat";
const char lbl_80318824[] = "cart_yoshi_low.dat";
const char lbl_80318838[] = "cart_pacman.dat";
const char lbl_80318848[] = "cart_pacman_mid.dat";
const char lbl_8031885C[] = "cart_pacman_low.dat";
const char lbl_80318870[] = "cart_mspacman.dat";
const char lbl_80318884[] = "cart_mspacman_mid.dat";
const char lbl_8031889C[] = "cart_mspacman_low.dat";
const char lbl_803188B4[] = "cart_monster.dat";
const char lbl_803188C8[] = "cart_monster_mid.dat";
const char lbl_803188E0[] = "cart_monster_low.dat";
const char lbl_803188F8[] = "cart_waluigi.dat";
const char lbl_8031890C[] = "cart_waluigi_mid.dat";
const char lbl_80318924[] = "cart_waluigi_low.dat";
const char lbl_8031893C[] = "cart_mametch.dat";
const char lbl_80318950[] = "cart_mametch_mid.dat";
const char lbl_80318968[] = "cart_mametch_low.dat";
const char lbl_80318980[] = "gold_mario.dat";
const char lbl_80318990[] = "gold_mario_mid.dat";
const char lbl_803189A4[] = "gold_mario_low.dat";
const char lbl_803189B8[] = "gold_luigi.dat";
const char lbl_803189C8[] = "gold_luigi_mid.dat";
const char lbl_803189DC[] = "gold_luigi_low.dat";
const char lbl_803189F0[] = "gold_wario.dat";
const char lbl_80318A00[] = "gold_wario_mid.dat";
const char lbl_80318A14[] = "gold_wario_low.dat";
const char lbl_80318A28[] = "gold_peach.dat";
const char lbl_80318A38[] = "gold_peach_mid.dat";
const char lbl_80318A4C[] = "gold_peach_low.dat";
const char lbl_80318A60[] = "gold_koopa.dat";
const char lbl_80318A70[] = "gold_koopa_mid.dat";
const char lbl_80318A84[] = "gold_koopa_low.dat";
const char lbl_80318A98[] = "gold_kinopio.dat";
const char lbl_80318AAC[] = "gold_kinopio_mid.dat";
const char lbl_80318AC4[] = "gold_kinopio_low.dat";
const char lbl_80318ADC[] = "gold_donkey.dat";
const char lbl_80318AEC[] = "gold_donkey_mid.dat";
const char lbl_80318B00[] = "gold_donkey_low.dat";
const char lbl_80318B14[] = "gold_yoshi.dat";
const char lbl_80318B24[] = "gold_yoshi_mid.dat";
const char lbl_80318B38[] = "gold_yoshi_low.dat";
const char lbl_80318B4C[] = "gold_pacman.dat";
const char lbl_80318B5C[] = "gold_pacman_mid.dat";
const char lbl_80318B70[] = "gold_pacman_low.dat";
const char lbl_80318B84[] = "gold_mspacman.dat";
const char lbl_80318B98[] = "gold_mspacman_mid.dat";
const char lbl_80318BB0[] = "gold_mspacman_low.dat";
const char lbl_80318BC8[] = "gold_monster.dat";
const char lbl_80318BDC[] = "gold_monster_mid.dat";
const char lbl_80318BF4[] = "gold_monster_low.dat";
const char lbl_80318C0C[] = "gold_waluigi.dat";
const char lbl_80318C20[] = "gold_waluigi_mid.dat";
const char lbl_80318C38[] = "gold_waluigi_low.dat";
const char lbl_80318C50[] = "gold_mametch.dat";
const char lbl_80318C64[] = "gold_mametch_mid.dat";
const char lbl_80318C7C[] = "gold_mametch_low.dat";
const char lbl_80318C94[] = "sp_cart_mario.dat";
const char lbl_80318CA8[] = "sp_cart_mario_mid.dat";
const char lbl_80318CC0[] = "sp_cart_mario_low.dat";
const char lbl_80318CD8[] = "sp_cart_luigi.dat";
const char lbl_80318CEC[] = "sp_cart_luigi_mid.dat";
const char lbl_80318D04[] = "sp_cart_luigi_low.dat";
const char lbl_80318D1C[] = "sp_cart_wario.dat";
const char lbl_80318D30[] = "sp_cart_wario_mid.dat";
const char lbl_80318D48[] = "sp_cart_wario_low.dat";
const char lbl_80318D60[] = "sp_cart_peach.dat";
const char lbl_80318D74[] = "sp_cart_peach_mid.dat";
const char lbl_80318D8C[] = "sp_cart_peach_low.dat";
const char lbl_80318DA4[] = "sp_cart_koopa.dat";
const char lbl_80318DB8[] = "sp_cart_koopa_mid.dat";
const char lbl_80318DD0[] = "sp_cart_koopa_low.dat";
const char lbl_80318DE8[] = "sp_cart_kinopio.dat";
const char lbl_80318DFC[] = "sp_cart_kinopio_mid.dat";
const char lbl_80318E14[] = "sp_cart_kinopio_low.dat";
const char lbl_80318E2C[] = "sp_cart_donkey.dat";
const char lbl_80318E40[] = "sp_cart_donkey_mid.dat";
const char lbl_80318E58[] = "sp_cart_donkey_low.dat";
const char lbl_80318E70[] = "sp_cart_yoshi.dat";
const char lbl_80318E84[] = "sp_cart_yoshi_mid.dat";
const char lbl_80318E9C[] = "sp_cart_yoshi_low.dat";
const char lbl_80318EB4[] = "sp_cart_pacman.dat";
const char lbl_80318EC8[] = "sp_cart_pacman_mid.dat";
const char lbl_80318EE0[] = "sp_cart_pacman_low.dat";
const char lbl_80318EF8[] = "sp_cart_mspacman.dat";
const char lbl_80318F10[] = "sp_cart_mspacman_mid.dat";
const char lbl_80318F2C[] = "sp_cart_mspacman_low.dat";
const char lbl_80318F48[] = "sp_cart_monster.dat";
const char lbl_80318F5C[] = "sp_cart_monster_mid.dat";
const char lbl_80318F74[] = "sp_cart_monster_low.dat";
const char lbl_80318F8C[] = "sp_cart_waluigi.dat";
const char lbl_80318FA0[] = "sp_cart_waluigi_mid.dat";
const char lbl_80318FB8[] = "sp_cart_waluigi_low.dat";
const char lbl_80318FD0[] = "sp_cart_mametch.dat";
const char lbl_80318FE4[] = "sp_cart_mametch_mid.dat";
const char lbl_80318FFC[] = "sp_cart_mametch_low.dat";
const char lbl_80319014[] = "mario_handle.dat";
const char lbl_80319028[] = "mario_item_handle.dat";
const char lbl_80319040[] = "mario_tamb_cen.dat";
const char lbl_80319054[] = "mario_item_pa_tamb.dat";
const char lbl_8031906C[] = "mario_item_goo_tamb.dat";
const char lbl_80319084[] = "mario_tamb_l.dat";
const char lbl_80319098[] = "mario_item_pa_tamb_l.dat";
const char lbl_803190B4[] = "mario_item_goo_tamb_l.dat";
const char lbl_803190D0[] = "mario_tamb_r.dat";
const char lbl_803190E4[] = "mario_item_pa_tamb_r.dat";
const char lbl_80319100[] = "mario_item_goo_tamb_r.dat";
const char lbl_8031911C[] = "mario_damage.dat";
const char lbl_80319130[] = "mario_hit_l.dat";
const char lbl_80319140[] = "mario_hit_r.dat";
const char lbl_80319150[] = "mario_item_attack.dat";
const char lbl_80319168[] = "mario_jump.dat";
const char lbl_80319178[] = "mario_item_jump.dat";
const char lbl_8031918C[] = "mario_item_b_attack.dat";
const char lbl_803191A4[] = "mario_turbo_lv1.dat";
const char lbl_803191B8[] = "mario_item_turbo_lv1.dat";
const char lbl_803191D4[] = "mario_brake.dat";
const char lbl_803191E4[] = "mario_item_brake.dat";
const char lbl_803191FC[] = "mario_surprise.dat";
const char lbl_80319210[] = "mario_item_surprise.dat";
const char lbl_80319228[] = "mario_joy.dat";
const char lbl_80319238[] = "mario_absorption.dat";
const char lbl_80319250[] = "mario_bazooka.dat";
const char lbl_80319264[] = "mario_hammer.dat";
const char lbl_80319278[] = "mario_take.dat";
const char lbl_80319288[] = "mario_win.dat";
const char lbl_80319298[] = "mario_loses.dat";
const char lbl_803192A8[] = "mario_hit_thunder.dat";
const char lbl_803192C0[] = "luigi_handle.dat";
const char lbl_803192D4[] = "luigi_item_handle.dat";
const char lbl_803192EC[] = "luigi_tamb_cen.dat";
const char lbl_80319300[] = "luigi_item_pa_tamb.dat";
const char lbl_80319318[] = "luigi_item_goo_tamb.dat";
const char lbl_80319330[] = "luigi_tamb_l.dat";
const char lbl_80319344[] = "luigi_item_pa_tamb_l.dat";
const char lbl_80319360[] = "luigi_item_goo_tamb_l.dat";
const char lbl_8031937C[] = "luigi_tamb_r.dat";
const char lbl_80319390[] = "luigi_item_pa_tamb_r.dat";
const char lbl_803193AC[] = "luigi_item_goo_tamb_r.dat";
const char lbl_803193C8[] = "luigi_damage.dat";
const char lbl_803193DC[] = "luigi_hit_l.dat";
const char lbl_803193EC[] = "luigi_hit_r.dat";
const char lbl_803193FC[] = "luigi_item_attack.dat";
const char lbl_80319414[] = "luigi_jump.dat";
const char lbl_80319424[] = "luigi_item_jump.dat";
const char lbl_80319438[] = "luigi_item_b_attack.dat";
const char lbl_80319450[] = "luigi_turbo_lv1.dat";
const char lbl_80319464[] = "luigi_item_turbo_lv1.dat";
const char lbl_80319480[] = "luigi_brake.dat";
const char lbl_80319490[] = "luigi_item_brake.dat";
const char lbl_803194A8[] = "luigi_surprise.dat";
const char lbl_803194BC[] = "luigi_item_surprise.dat";
const char lbl_803194D4[] = "luigi_joy.dat";
const char lbl_803194E4[] = "luigi_absorption.dat";
const char lbl_803194FC[] = "luigi_bazooka.dat";
const char lbl_80319510[] = "luigi_hammer.dat";
const char lbl_80319524[] = "luigi_take.dat";
const char lbl_80319534[] = "luigi_win.dat";
const char lbl_80319544[] = "luigi_loses.dat";
const char lbl_80319554[] = "luigi_hit_thunder.dat";
const char lbl_8031956C[] = "wario_handle.dat";
const char lbl_80319580[] = "wario_item_handle.dat";
const char lbl_80319598[] = "wario_fart_handle.dat";
const char lbl_803195B0[] = "wario_pick_handle.dat";
const char lbl_803195C8[] = "wario_tamb_cen.dat";
const char lbl_803195DC[] = "wario_item_pa_tamb.dat";
const char lbl_803195F4[] = "wario_item_goo_tamb.dat";
const char lbl_8031960C[] = "wario_fart_tamb_cen.dat";
const char lbl_80319624[] = "wario_pick_tamb_cen.dat";
const char lbl_8031963C[] = "wario_tamb_l.dat";
const char lbl_80319650[] = "wario_item_pa_tamb_l.dat";
const char lbl_8031966C[] = "wario_item_goo_tamb_l.dat";
const char lbl_80319688[] = "wario_fart_tamb_l.dat";
const char lbl_803196A0[] = "wario_pick_tamb_l.dat";
const char lbl_803196B8[] = "wario_tamb_r.dat";
const char lbl_803196CC[] = "wario_item_pa_tamb_r.dat";
const char lbl_803196E8[] = "wario_item_goo_tamb_r.dat";
const char lbl_80319704[] = "wario_fart_tamb_r.dat";
const char lbl_8031971C[] = "wario_pick_tamb_r.dat";
const char lbl_80319734[] = "wario_damage.dat";
const char lbl_80319748[] = "wario_hit_l.dat";
const char lbl_80319758[] = "wario_hit_r.dat";
const char lbl_80319768[] = "wario_item_attack.dat";
const char lbl_80319780[] = "wario_jump.dat";
const char lbl_80319790[] = "wario_item_jump.dat";
const char lbl_803197A4[] = "wario_fart_jump.dat";
const char lbl_803197B8[] = "wario_pick_jump.dat";
const char lbl_803197CC[] = "wario_item_b_attack.dat";
const char lbl_803197E4[] = "wario_turbo_lv1.dat";
const char lbl_803197F8[] = "wario_item_turbo_lv1.dat";
const char lbl_80319814[] = "wario_brake.dat";
const char lbl_80319824[] = "wario_item_brake.dat";
const char lbl_8031983C[] = "wario_surprise.dat";
const char lbl_80319850[] = "wario_item_surprise.dat";
const char lbl_80319868[] = "wario_fart_surprise.dat";
const char lbl_80319880[] = "wario_pick_surprise.dat";
const char lbl_80319898[] = "wario_joy.dat";
const char lbl_803198A8[] = "wario_absorption.dat";
const char lbl_803198C0[] = "wario_bazooka.dat";
const char lbl_803198D4[] = "wario_hammer.dat";
const char lbl_803198E8[] = "wario_take.dat";
const char lbl_803198F8[] = "wario_win.dat";
const char lbl_80319908[] = "wario_loses.dat";
const char lbl_80319918[] = "wario_hit_thunder.dat";
const char lbl_80319930[] = "wario_biyoyonpunch.dat";
const char lbl_80319948[] = "wario_item_eat.dat";
const char lbl_8031995C[] = "wario_fart_attack.dat";
const char lbl_80319974[] = "peach_handle.dat";
const char lbl_80319988[] = "peach_item_handle.dat";
const char lbl_803199A0[] = "peach_tamb_cen.dat";
const char lbl_803199B4[] = "peach_item_pa_tamb.dat";
const char lbl_803199CC[] = "peach_item_goo_tamb.dat";
const char lbl_803199E4[] = "peach_tamb_l.dat";
const char lbl_803199F8[] = "peach_item_pa_tamb_l.dat";
const char lbl_80319A14[] = "peach_item_goo_tamb_l.dat";
const char lbl_80319A30[] = "peach_tamb_r.dat";
const char lbl_80319A44[] = "peach_item_pa_tamb_r.dat";
const char lbl_80319A60[] = "peach_item_goo_tamb_r.dat";
const char lbl_80319A7C[] = "peach_damage.dat";
const char lbl_80319A90[] = "peach_hit_l.dat";
const char lbl_80319AA0[] = "peach_hit_r.dat";
const char lbl_80319AB0[] = "peach_item_attack.dat";
const char lbl_80319AC8[] = "peach_jump.dat";
const char lbl_80319AD8[] = "peach_item_jump.dat";
const char lbl_80319AEC[] = "peach_item_b_attack.dat";
const char lbl_80319B04[] = "peach_turbo_lv1.dat";
const char lbl_80319B18[] = "peach_item_turbo_lv1.dat";
const char lbl_80319B34[] = "peach_brake.dat";
const char lbl_80319B44[] = "peach_item_brake.dat";
const char lbl_80319B5C[] = "peach_surprise.dat";
const char lbl_80319B70[] = "peach_item_surprise.dat";
const char lbl_80319B88[] = "peach_joy.dat";
const char lbl_80319B98[] = "peach_absorption.dat";
const char lbl_80319BB0[] = "peach_bazooka.dat";
const char lbl_80319BC4[] = "peach_hammer.dat";
const char lbl_80319BD8[] = "peach_take.dat";
const char lbl_80319BE8[] = "peach_win.dat";
const char lbl_80319BF8[] = "peach_loses.dat";
const char lbl_80319C08[] = "peach_hit_thunder.dat";
const char lbl_80319C20[] = "peach_item_drink.dat";
const char lbl_80319C38[] = "koopa_handle.dat";
const char lbl_80319C4C[] = "koopa_item_handle.dat";
const char lbl_80319C64[] = "koopa_tamb_cen.dat";
const char lbl_80319C78[] = "koopa_item_pa_tamb.dat";
const char lbl_80319C90[] = "koopa_item_goo_tamb.dat";
const char lbl_80319CA8[] = "koopa_tamb_l.dat";
const char lbl_80319CBC[] = "koopa_item_pa_tamb_l.dat";
const char lbl_80319CD8[] = "koopa_item_goo_tamb_l.dat";
const char lbl_80319CF4[] = "koopa_tamb_r.dat";
const char lbl_80319D08[] = "koopa_item_pa_tamb_r.dat";
const char lbl_80319D24[] = "koopa_item_goo_tamb_r.dat";
const char lbl_80319D40[] = "koopa_damage.dat";
const char lbl_80319D54[] = "koopa_hit_l.dat";
const char lbl_80319D64[] = "koopa_hit_r.dat";
const char lbl_80319D74[] = "koopa_item_attack.dat";
const char lbl_80319D8C[] = "koopa_jump.dat";
const char lbl_80319D9C[] = "koopa_item_jump.dat";
const char lbl_80319DB0[] = "koopa_item_b_attack.dat";
const char lbl_80319DC8[] = "koopa_turbo_lv1.dat";
const char lbl_80319DDC[] = "koopa_item_turbo_lv1.dat";
const char lbl_80319DF8[] = "koopa_brake.dat";
const char lbl_80319E08[] = "koopa_item_brake.dat";
const char lbl_80319E20[] = "koopa_surprise.dat";
const char lbl_80319E34[] = "koopa_item_surprise.dat";
const char lbl_80319E4C[] = "koopa_joy.dat";
const char lbl_80319E5C[] = "koopa_absorption.dat";
const char lbl_80319E74[] = "koopa_bazooka.dat";
const char lbl_80319E88[] = "koopa_hammer.dat";
const char lbl_80319E9C[] = "koopa_take.dat";
const char lbl_80319EAC[] = "koopa_win.dat";
const char lbl_80319EBC[] = "koopa_loses.dat";
const char lbl_80319ECC[] = "koopa_hit_thunder.dat";
const char lbl_80319EE4[] = "koopa_item_eat.dat";
const char lbl_80319EF8[] = "koopa_b_bazooka.dat";
const char lbl_80319F0C[] = "koopa_fire_attack.dat";
const char lbl_80319F24[] = "kinopio_handle.dat";
const char lbl_80319F38[] = "kinopio_item_handle.dat";
const char lbl_80319F50[] = "kinopio_tamb_cen.dat";
const char lbl_80319F68[] = "kinopio_item_pa_tamb.dat";
const char lbl_80319F84[] = "kinopio_item_goo_tamb.dat";
const char lbl_80319FA0[] = "kinopio_tamb_l.dat";
const char lbl_80319FB4[] = "kinopio_item_pa_tamb_l.dat";
const char lbl_80319FD0[] = "kinopio_item_goo_tamb_l.dat";
const char lbl_80319FEC[] = "kinopio_tamb_r.dat";
const char lbl_8031A000[] = "kinopio_item_pa_tamb_r.dat";
const char lbl_8031A01C[] = "kinopio_item_goo_tamb_r.dat";
const char lbl_8031A038[] = "kinopio_damage.dat";
const char lbl_8031A04C[] = "kinopio_hit_l.dat";
const char lbl_8031A060[] = "kinopio_hit_r.dat";
const char lbl_8031A074[] = "kinopio_item_attack.dat";
const char lbl_8031A08C[] = "kinopio_jump.dat";
const char lbl_8031A0A0[] = "kinopio_item_jump.dat";
const char lbl_8031A0B8[] = "kinopio_item_b_attack.dat";
const char lbl_8031A0D4[] = "kinopio_turbo_lv1.dat";
const char lbl_8031A0EC[] = "kinopio_item_turbo_lv1.dat";
const char lbl_8031A108[] = "kinopio_brake.dat";
const char lbl_8031A11C[] = "kinopio_item_brake.dat";
const char lbl_8031A134[] = "kinopio_surprise.dat";
const char lbl_8031A14C[] = "kinopio_item_surprise.dat";
const char lbl_8031A168[] = "kinopio_joy.dat";
const char lbl_8031A178[] = "kinopio_absorption.dat";
const char lbl_8031A190[] = "kinopio_bazooka.dat";
const char lbl_8031A1A4[] = "kinopio_hammer.dat";
const char lbl_8031A1B8[] = "kinopio_take.dat";
const char lbl_8031A1CC[] = "kinopio_win.dat";
const char lbl_8031A1DC[] = "kinopio_loses.dat";
const char lbl_8031A1F0[] = "kinopio_hit_thunder.dat";
const char lbl_8031A208[] = "donkey_handle.dat";
const char lbl_8031A21C[] = "donkey_item_handle.dat";
const char lbl_8031A234[] = "donkey_banana_handle.dat";
const char lbl_8031A250[] = "donkey_tamb_cen.dat";
const char lbl_8031A264[] = "donkey_item_pa_tamb.dat";
const char lbl_8031A27C[] = "donkey_item_goo_tamb.dat";
const char lbl_8031A298[] = "donkey_banana_tamb_cen.dat";
const char lbl_8031A2B4[] = "donkey_tamb_l.dat";
const char lbl_8031A2C8[] = "donkey_item_pa_tamb_l.dat";
const char lbl_8031A2E4[] = "donkey_item_goo_tamb_l.dat";
const char lbl_8031A300[] = "donkey_banana_tamb_l.dat";
const char lbl_8031A31C[] = "donkey_tamb_r.dat";
const char lbl_8031A330[] = "donkey_item_pa_tamb_r.dat";
const char lbl_8031A34C[] = "donkey_item_goo_tamb_r.dat";
const char lbl_8031A368[] = "donkey_banana_tamb_r.dat";
const char lbl_8031A384[] = "donkey_damage.dat";
const char lbl_8031A398[] = "donkey_hit_l.dat";
const char lbl_8031A3AC[] = "donkey_hit_r.dat";
const char lbl_8031A3C0[] = "donkey_item_attack.dat";
const char lbl_8031A3D8[] = "donkey_jump.dat";
const char lbl_8031A3E8[] = "donkey_item_jump.dat";
const char lbl_8031A400[] = "donkey_banana_jump.dat";
const char lbl_8031A418[] = "donkey_item_b_attack.dat";
const char lbl_8031A434[] = "donkey_turbo_lv1.dat";
const char lbl_8031A44C[] = "donkey_item_turbo_lv1.dat";
const char lbl_8031A468[] = "donkey_brake.dat";
const char lbl_8031A47C[] = "donkey_item_brake.dat";
const char lbl_8031A494[] = "donkey_surprise.dat";
const char lbl_8031A4A8[] = "donkey_item_surprise.dat";
const char lbl_8031A4C4[] = "donkey_banana_surprise.dat";
const char lbl_8031A4E0[] = "donkey_joy.dat";
const char lbl_8031A4F0[] = "donkey_absorption.dat";
const char lbl_8031A508[] = "donkey_bazooka.dat";
const char lbl_8031A51C[] = "donkey_hammer.dat";
const char lbl_8031A530[] = "donkey_take.dat";
const char lbl_8031A540[] = "donkey_win.dat";
const char lbl_8031A550[] = "donkey_loses.dat";
const char lbl_8031A564[] = "donkey_hit_thunder.dat";
const char lbl_8031A57C[] = "donkey_slack_attack.dat";
const char lbl_8031A594[] = "donkey_slack_b_attack.dat";
const char lbl_8031A5B0[] = "donkey_item_eat.dat";
const char lbl_8031A5C4[] = "donkey_conga.dat";
const char lbl_8031A5D8[] = "yoshi_handle.dat";
const char lbl_8031A5EC[] = "yoshi_item_handle.dat";
const char lbl_8031A604[] = "yoshi_bero_handle.dat";
const char lbl_8031A61C[] = "yoshi_tamb_cen.dat";
const char lbl_8031A630[] = "yoshi_item_pa_tamb.dat";
const char lbl_8031A648[] = "yoshi_item_goo_tamb.dat";
const char lbl_8031A660[] = "yoshi_bero_tamb_cen.dat";
const char lbl_8031A678[] = "yoshi_tamb_l.dat";
const char lbl_8031A68C[] = "yoshi_item_pa_tamb_l.dat";
const char lbl_8031A6A8[] = "yoshi_item_goo_tamb_l.dat";
const char lbl_8031A6C4[] = "yoshi_bero_tamb_l.dat";
const char lbl_8031A6DC[] = "yoshi_tamb_r.dat";
const char lbl_8031A6F0[] = "yoshi_item_pa_tamb_r.dat";
const char lbl_8031A70C[] = "yoshi_item_goo_tamb_r.dat";
const char lbl_8031A728[] = "yoshi_bero_tamb_r.dat";
const char lbl_8031A740[] = "yoshi_damage.dat";
const char lbl_8031A754[] = "yoshi_hit_l.dat";
const char lbl_8031A764[] = "yoshi_hit_r.dat";
const char lbl_8031A774[] = "yoshi_item_attack.dat";
const char lbl_8031A78C[] = "yoshi_jump.dat";
const char lbl_8031A79C[] = "yoshi_item_jump.dat";
const char lbl_8031A7B0[] = "yoshi_bero_jump.dat";
const char lbl_8031A7C4[] = "yoshi_item_b_attack.dat";
const char lbl_8031A7DC[] = "yoshi_turbo_lv1.dat";
const char lbl_8031A7F0[] = "yoshi_item_turbo_lv1.dat";
const char lbl_8031A80C[] = "yoshi_brake.dat";
const char lbl_8031A81C[] = "yoshi_item_brake.dat";
const char lbl_8031A834[] = "yoshi_surprise.dat";
const char lbl_8031A848[] = "yoshi_item_surprise.dat";
const char lbl_8031A860[] = "yoshi_bero_surprise.dat";
const char lbl_8031A878[] = "yoshi_joy.dat";
const char lbl_8031A888[] = "yoshi_absorption.dat";
const char lbl_8031A8A0[] = "yoshi_bazooka.dat";
const char lbl_8031A8B4[] = "yoshi_hammer.dat";
const char lbl_8031A8C8[] = "yoshi_take.dat";
const char lbl_8031A8D8[] = "yoshi_win.dat";
const char lbl_8031A8E8[] = "yoshi_loses.dat";
const char lbl_8031A8F8[] = "yoshi_hit_thunder.dat";
const char lbl_8031A910[] = "yoshi_bero_attack.dat";
const char lbl_8031A928[] = "pacman_handle.dat";
const char lbl_8031A93C[] = "pacman_item_handle.dat";
const char lbl_8031A954[] = "pacman_tamb_cen.dat";
const char lbl_8031A968[] = "pacman_item_pa_tamb.dat";
const char lbl_8031A980[] = "pacman_item_goo_tamb.dat";
const char lbl_8031A99C[] = "pacman_tamb_l.dat";
const char lbl_8031A9B0[] = "pacman_item_pa_tamb_l.dat";
const char lbl_8031A9CC[] = "pacman_item_goo_tamb_l.dat";
const char lbl_8031A9E8[] = "pacman_tamb_r.dat";
const char lbl_8031A9FC[] = "pacman_item_pa_tamb_r.dat";
const char lbl_8031AA18[] = "pacman_item_goo_tamb_r.dat";
const char lbl_8031AA34[] = "pacman_damage.dat";
const char lbl_8031AA48[] = "pacman_hit_l.dat";
const char lbl_8031AA5C[] = "pacman_hit_r.dat";
const char lbl_8031AA70[] = "pacman_item_attack.dat";
const char lbl_8031AA88[] = "pacman_jump.dat";
const char lbl_8031AA98[] = "pacman_item_jump.dat";
const char lbl_8031AAB0[] = "pacman_item_b_attack.dat";
const char lbl_8031AACC[] = "pacman_turbo_lv1.dat";
const char lbl_8031AAE4[] = "pacman_item_turbo_lv1.dat";
const char lbl_8031AB00[] = "pacman_brake.dat";
const char lbl_8031AB14[] = "pacman_item_brake.dat";
const char lbl_8031AB2C[] = "pacman_surprise.dat";
const char lbl_8031AB40[] = "pacman_item_surprise.dat";
const char lbl_8031AB5C[] = "pacman_joy.dat";
const char lbl_8031AB6C[] = "pacman_absorption.dat";
const char lbl_8031AB84[] = "pacman_bazooka.dat";
const char lbl_8031AB98[] = "pacman_hammer.dat";
const char lbl_8031ABAC[] = "pacman_take.dat";
const char lbl_8031ABBC[] = "pacman_win.dat";
const char lbl_8031ABCC[] = "pacman_loses.dat";
const char lbl_8031ABE0[] = "pacman_hit_thunder.dat";
const char lbl_8031ABF8[] = "mspacman_handle.dat";
const char lbl_8031AC0C[] = "mspacman_item_handle.dat";
const char lbl_8031AC28[] = "mspacman_tamb_cen.dat";
const char lbl_8031AC40[] = "mspacman_item_pa_tamb.dat";
const char lbl_8031AC5C[] = "mspacman_item_goo_tamb.dat";
const char lbl_8031AC78[] = "mspacman_tamb_l.dat";
const char lbl_8031AC8C[] = "mspacman_item_pa_tamb_l.dat";
const char lbl_8031ACA8[] = "mspacman_item_goo_tamb_l.dat";
const char lbl_8031ACC8[] = "mspacman_tamb_r.dat";
const char lbl_8031ACDC[] = "mspacman_item_pa_tamb_r.dat";
const char lbl_8031ACF8[] = "mspacman_item_goo_tamb_r.dat";
const char lbl_8031AD18[] = "mspacman_damage.dat";
const char lbl_8031AD2C[] = "mspacman_hit_l.dat";
const char lbl_8031AD40[] = "mspacman_hit_r.dat";
const char lbl_8031AD54[] = "mspacman_item_attack.dat";
const char lbl_8031AD70[] = "mspacman_jump.dat";
const char lbl_8031AD84[] = "mspacman_item_jump.dat";
const char lbl_8031AD9C[] = "mspacman_item_b_attack.dat";
const char lbl_8031ADB8[] = "mspacman_turbo_lv1.dat";
const char lbl_8031ADD0[] = "mspacman_item_turbo_lv1.dat";
const char lbl_8031ADEC[] = "mspacman_brake.dat";
const char lbl_8031AE00[] = "mspacman_item_brake.dat";
const char lbl_8031AE18[] = "mspacman_surprise.dat";
const char lbl_8031AE30[] = "mspacman_item_surprise.dat";
const char lbl_8031AE4C[] = "mspacman_joy.dat";
const char lbl_8031AE60[] = "mspacman_absorption.dat";
const char lbl_8031AE78[] = "mspacman_bazooka.dat";
const char lbl_8031AE90[] = "mspacman_hammer.dat";
const char lbl_8031AEA4[] = "mspacman_take.dat";
const char lbl_8031AEB8[] = "mspacman_win.dat";
const char lbl_8031AECC[] = "mspacman_loses.dat";
const char lbl_8031AEE0[] = "mspacman_hit_thunder.dat";
const char lbl_8031AEFC[] = "monster_handle.dat";
const char lbl_8031AF10[] = "monster_item_handle.dat";
const char lbl_8031AF28[] = "monster_tamb_cen.dat";
const char lbl_8031AF40[] = "monster_item_pa_tamb.dat";
const char lbl_8031AF5C[] = "monster_item_goo_tamb.dat";
const char lbl_8031AF78[] = "monster_tamb_l.dat";
const char lbl_8031AF8C[] = "monster_item_pa_tamb_l.dat";
const char lbl_8031AFA8[] = "monster_item_goo_tamb_l.dat";
const char lbl_8031AFC4[] = "monster_tamb_r.dat";
const char lbl_8031AFD8[] = "monster_item_pa_tamb_r.dat";
const char lbl_8031AFF4[] = "monster_item_goo_tamb_r.dat";
const char lbl_8031B010[] = "monster_damage.dat";
const char lbl_8031B024[] = "monster_hit_l.dat";
const char lbl_8031B038[] = "monster_hit_r.dat";
const char lbl_8031B04C[] = "monster_item_attack.dat";
const char lbl_8031B064[] = "monster_jump.dat";
const char lbl_8031B078[] = "monster_item_jump.dat";
const char lbl_8031B090[] = "monster_item_b_attack.dat";
const char lbl_8031B0AC[] = "monster_turbo_lv1.dat";
const char lbl_8031B0C4[] = "monster_item_turbo_lv1.dat";
const char lbl_8031B0E0[] = "monster_brake.dat";
const char lbl_8031B0F4[] = "monster_item_brake.dat";
const char lbl_8031B10C[] = "monster_surprise.dat";
const char lbl_8031B124[] = "monster_item_surprise.dat";
const char lbl_8031B140[] = "monster_joy.dat";
const char lbl_8031B150[] = "monster_absorption.dat";
const char lbl_8031B168[] = "monster_bazooka.dat";
const char lbl_8031B17C[] = "monster_hammer.dat";
const char lbl_8031B190[] = "monster_take.dat";
const char lbl_8031B1A4[] = "monster_win.dat";
const char lbl_8031B1B4[] = "monster_loses.dat";
const char lbl_8031B1C8[] = "monster_hit_thunder.dat";
const char lbl_8031B1E0[] = "monster_item_eat.dat";
const char lbl_8031B1F8[] = "waluigi_handle.dat";
const char lbl_8031B20C[] = "waluigi_item_handle.dat";
const char lbl_8031B224[] = "waluigi_tamb_cen.dat";
const char lbl_8031B23C[] = "waluigi_item_pa_tamb.dat";
const char lbl_8031B258[] = "waluigi_item_goo_tamb.dat";
const char lbl_8031B274[] = "waluigi_tamb_l.dat";
const char lbl_8031B288[] = "waluigi_item_pa_tamb_l.dat";
const char lbl_8031B2A4[] = "waluigi_item_goo_tamb_l.dat";
const char lbl_8031B2C0[] = "waluigi_tamb_r.dat";
const char lbl_8031B2D4[] = "waluigi_item_pa_tamb_r.dat";
const char lbl_8031B2F0[] = "waluigi_item_goo_tamb_r.dat";
const char lbl_8031B30C[] = "waluigi_damage.dat";
const char lbl_8031B320[] = "waluigi_hit_l.dat";
const char lbl_8031B334[] = "waluigi_hit_r.dat";
const char lbl_8031B348[] = "waluigi_item_attack.dat";
const char lbl_8031B360[] = "waluigi_jump.dat";
const char lbl_8031B374[] = "waluigi_item_jump.dat";
const char lbl_8031B38C[] = "waluigi_item_b_attack.dat";
const char lbl_8031B3A8[] = "waluigi_turbo_lv1.dat";
const char lbl_8031B3C0[] = "waluigi_item_turbo_lv1.dat";
const char lbl_8031B3DC[] = "waluigi_brake.dat";
const char lbl_8031B3F0[] = "waluigi_item_brake.dat";
const char lbl_8031B408[] = "waluigi_surprise.dat";
const char lbl_8031B420[] = "waluigi_item_surprise.dat";
const char lbl_8031B43C[] = "waluigi_joy.dat";
const char lbl_8031B44C[] = "waluigi_absorption.dat";
const char lbl_8031B464[] = "waluigi_bazooka.dat";
const char lbl_8031B478[] = "waluigi_hammer.dat";
const char lbl_8031B48C[] = "waluigi_take.dat";
const char lbl_8031B4A0[] = "waluigi_win.dat";
const char lbl_8031B4B0[] = "waluigi_loses.dat";
const char lbl_8031B4C4[] = "waluigi_hit_thunder.dat";
const char lbl_8031B4DC[] = "mametch_handle.dat";
const char lbl_8031B4F0[] = "mametch_item_handle.dat";
const char lbl_8031B508[] = "mametch_tamb_cen.dat";
const char lbl_8031B520[] = "mametch_item_pa_tamb.dat";
const char lbl_8031B53C[] = "mametch_item_goo_tamb.dat";
const char lbl_8031B558[] = "mametch_tamb_l.dat";
const char lbl_8031B56C[] = "mametch_item_pa_tamb_l.dat";
const char lbl_8031B588[] = "mametch_item_goo_tamb_l.dat";
const char lbl_8031B5A4[] = "mametch_tamb_r.dat";
const char lbl_8031B5B8[] = "mametch_item_pa_tamb_r.dat";
const char lbl_8031B5D4[] = "mametch_item_goo_tamb_r.dat";
const char lbl_8031B5F0[] = "mametch_damage.dat";
const char lbl_8031B604[] = "mametch_hit_l.dat";
const char lbl_8031B618[] = "mametch_hit_r.dat";
const char lbl_8031B62C[] = "mametch_item_attack.dat";
const char lbl_8031B644[] = "mametch_jump.dat";
const char lbl_8031B658[] = "mametch_item_jump.dat";
const char lbl_8031B670[] = "mametch_item_b_attack.dat";
const char lbl_8031B68C[] = "mametch_turbo_lv1.dat";
const char lbl_8031B6A4[] = "mametch_item_turbo_lv1.dat";
const char lbl_8031B6C0[] = "mametch_brake.dat";
const char lbl_8031B6D4[] = "mametch_item_brake.dat";
const char lbl_8031B6EC[] = "mametch_surprise.dat";
const char lbl_8031B704[] = "mametch_item_surprise.dat";
const char lbl_8031B720[] = "mametch_joy.dat";
const char lbl_8031B730[] = "mametch_absorption.dat";
const char lbl_8031B748[] = "mametch_bazooka.dat";
const char lbl_8031B75C[] = "mametch_hammer.dat";
const char lbl_8031B770[] = "mametch_take.dat";
const char lbl_8031B784[] = "mametch_win.dat";
const char lbl_8031B794[] = "mametch_loses.dat";
const char lbl_8031B7A8[] = "mametch_hit_thunder.dat";
#pragma force_active reset
/* --- .rodata 0x8031B7C0..0x8032061C (moved from RaceData_8009BEF4) --- */
extern const unsigned short lbl_806D3624[];
extern const unsigned short lbl_806D362C[];
extern const unsigned short lbl_806D3634[];
extern const unsigned short lbl_806D363C[];
extern const unsigned short lbl_806D3644[];
extern const unsigned short lbl_806D364C[];
extern const unsigned short lbl_806D3654[];
extern const unsigned short lbl_806D365C[];
extern const unsigned short lbl_806D3664[];
extern const unsigned short lbl_806D366C[];
extern const unsigned short lbl_806D3674[];
extern const unsigned short lbl_806D367C[];
extern const unsigned short lbl_806D3684[];
extern const unsigned short lbl_806D368C[];
extern const unsigned short lbl_806D3694[];
extern const unsigned short lbl_806D369C[];
extern const unsigned short lbl_806D36A4[];
extern const unsigned short lbl_806D36AC[];
extern const unsigned short lbl_806D36B4[];
extern const unsigned short lbl_806D36BC[];
extern const unsigned short lbl_806D36C4[];
extern const unsigned short lbl_806D36CC[];
extern const unsigned short lbl_806D36D4[];
extern const unsigned short lbl_806D36DC[];
extern const unsigned short lbl_806D36E4[];
extern const unsigned short lbl_806D36EC[];
extern const unsigned short lbl_806D36F4[];
extern const unsigned short lbl_806D36FC[];
extern const unsigned short lbl_806D3704[];
extern const unsigned short lbl_806D370C[];
extern const unsigned short lbl_806D3714[];
extern const unsigned short lbl_806D371C[];
extern const unsigned short lbl_806D3724[];
extern const unsigned short lbl_806D372C[];
extern const unsigned short lbl_806D3734[];
extern const unsigned short lbl_806D373C[];
extern const unsigned short lbl_806D3744[];
extern const unsigned short lbl_806D374C[];
extern const unsigned short lbl_806D3754[];
extern const unsigned short lbl_806D375C[];
extern const unsigned short lbl_806D3764[];
extern const unsigned short lbl_806D376C[];
extern const unsigned short lbl_806D3774[];
extern const unsigned short lbl_806D377C[];
extern const unsigned short lbl_806D3784[];
extern const unsigned short lbl_806D378C[];
extern const unsigned short lbl_806D3794[];
extern const unsigned short lbl_806D379C[];
extern const unsigned short lbl_806D37A4[];
extern const unsigned short lbl_806D37AC[];
extern const unsigned short lbl_806D37B4[];
extern const unsigned short lbl_806D37BC[];
extern const unsigned short lbl_806D37C4[];
extern const unsigned short lbl_806D37CC[];
extern const unsigned short lbl_806D37D4[];
extern const unsigned short lbl_806D37DC[];
extern const unsigned short lbl_806D37E4[];
extern const unsigned short lbl_806D37EC[];
extern const unsigned short lbl_806D37F4[];
extern const unsigned short lbl_806D37FC[];
extern const unsigned short lbl_806D3804[];
extern const unsigned short lbl_806D380C[];
extern const unsigned short lbl_806D3814[];
extern const unsigned short lbl_806D381C[];
extern const unsigned short lbl_806D3824[];
extern const unsigned short lbl_806D382C[];
extern const unsigned short lbl_806D3834[];
extern const unsigned short lbl_806D383C[];
extern const unsigned short lbl_806D3844[];
extern const unsigned short lbl_806D384C[];
extern const unsigned short lbl_806D3854[];
extern const unsigned short lbl_806D385C[];
extern const unsigned short lbl_806D3864[];
extern const unsigned short lbl_806D386C[];
extern const unsigned short lbl_806D3874[];
extern const unsigned short lbl_806D387C[];
extern const unsigned short lbl_806D3884[];
extern const unsigned short lbl_806D388C[];
extern const unsigned short lbl_806D3894[];
extern const unsigned short lbl_806D389C[];
extern const unsigned short lbl_806D38A4[];
extern const unsigned short lbl_806D38AC[];
extern const unsigned short lbl_806D38B4[];
extern const unsigned short lbl_806D38BC[];
extern const unsigned short lbl_806D38C4[];
extern const unsigned short lbl_806D38CC[];
extern const unsigned short lbl_806D38D4[];
extern const unsigned short lbl_806D38DC[];
extern const unsigned short lbl_806D38E4[];
extern const unsigned short lbl_806D38EC[];
extern const unsigned short lbl_806D38F4[];
extern const unsigned short lbl_806D38FC[];
extern const unsigned short lbl_806D3904[];
extern const unsigned short lbl_806D390C[];
extern const unsigned short lbl_806D3914[];
extern const unsigned short lbl_806D391C[];
extern const unsigned short lbl_806D3924[];
extern const unsigned short lbl_806D392C[];
extern const unsigned short lbl_806D3934[];
extern const unsigned short lbl_806D393C[];
extern const unsigned short lbl_806D3944[];
extern const unsigned short lbl_806D394C[];
extern const unsigned short lbl_806D3954[];
extern const unsigned short lbl_806D395C[];
extern const unsigned short lbl_806D3964[];
extern const unsigned short lbl_806D396C[];
extern const unsigned short lbl_806D3974[];
extern const unsigned short lbl_806D397C[];
extern const unsigned short lbl_806D3984[];
extern const unsigned short lbl_806D398C[];
extern const unsigned short lbl_806D3994[];
extern const unsigned short lbl_806D399C[];
extern const unsigned short lbl_806D39A4[];
extern const unsigned short lbl_806D39AC[];
extern const unsigned short lbl_806D39B4[];
extern const unsigned short lbl_806D39BC[];
extern const unsigned short lbl_806D39C4[];
extern const unsigned short lbl_806D39CC[];
extern const unsigned short lbl_806D39D4[];
extern const unsigned short lbl_806D39DC[];
extern const unsigned short lbl_806D39E4[];
extern const unsigned short lbl_806D39EC[];
extern const unsigned short lbl_806D39F4[];
extern const unsigned short lbl_806D39FC[];
extern const unsigned short lbl_806D3A04[];
extern const unsigned short lbl_806D3A0C[];
extern const unsigned short lbl_806D3A14[];
extern const unsigned short lbl_806D3A1C[];
extern const unsigned short lbl_806D3A24[];
extern const unsigned short lbl_806D3A2C[];
extern const unsigned short lbl_806D3A34[];
extern const unsigned short lbl_806D3A3C[];
extern const unsigned short lbl_806D3A44[];
extern const unsigned short lbl_806D3A4C[];
extern const unsigned short lbl_806D3A54[];
extern const unsigned short lbl_806D3A5C[];
extern const unsigned short lbl_806D3A64[];
extern const unsigned short lbl_806D3A6C[];
extern const unsigned short lbl_806D3A74[];
extern const unsigned short lbl_806D3A7C[];
extern const unsigned short lbl_806D3A84[];
extern const unsigned short lbl_806D3A8C[];
extern const unsigned short lbl_806D3A94[];
extern const unsigned short lbl_806D3A9C[];
extern const unsigned short lbl_806D3AA4[];
extern const unsigned short lbl_806D3AAC[];
extern const unsigned short lbl_806D3AB4[];
extern const unsigned short lbl_806D3ABC[];
extern const unsigned short lbl_806D3AC4[];
extern const unsigned short lbl_806D3ACC[];
extern const unsigned short lbl_806D3AD4[];
extern const unsigned short lbl_806D3ADC[];
extern const unsigned short lbl_806D3AE4[];
extern const unsigned short lbl_806D3AEC[];
extern const unsigned short lbl_806D3AF4[];
extern const unsigned short lbl_806D3AFC[];
extern const unsigned short lbl_806D3B04[];
extern const unsigned short lbl_806D3B0C[];
extern const unsigned short lbl_806D3B14[];
extern const unsigned short lbl_806D3B1C[];
extern const unsigned short lbl_806D3B24[];
extern const unsigned short lbl_806D3B2C[];
extern const unsigned short lbl_806D3B34[];
extern const unsigned short lbl_806D3B3C[];
extern const unsigned short lbl_806D3B44[];
extern const unsigned short lbl_806D3B4C[];
extern const unsigned short lbl_806D3B54[];
extern const unsigned short lbl_806D3B5C[];
extern const unsigned short lbl_806D3B64[];
extern const unsigned short lbl_806D3B6C[];
extern const unsigned short lbl_806D3B74[];
extern const unsigned short lbl_806D3B7C[];
extern const unsigned short lbl_806D3B84[];
extern const unsigned short lbl_806D3B8C[];
extern const unsigned short lbl_806D3B94[];
extern const unsigned short lbl_806D3B9C[];
extern const unsigned short lbl_806D3BA4[];
extern const unsigned short lbl_806D3BAC[];
extern const unsigned short lbl_806D3BB4[];
extern const unsigned short lbl_806D3BBC[];
extern const unsigned short lbl_806D3BC4[];
extern const unsigned short lbl_806D3BCC[];
extern const unsigned short lbl_806D3BD4[];
extern const unsigned short lbl_806D3BDC[];
extern const unsigned short lbl_806D3BE4[];
extern const unsigned short lbl_806D3BEC[];
extern const unsigned short lbl_806D3BF4[];
extern const unsigned short lbl_806D3BFC[];
extern const unsigned short lbl_806D3C04[];
extern const unsigned short lbl_806D3C0C[];
extern const unsigned short lbl_806D3C14[];
extern const unsigned short lbl_806D3C1C[];
extern const unsigned short lbl_806D3C24[];
extern const unsigned short lbl_806D3C2C[];
extern const unsigned short lbl_806D3C34[];
extern const unsigned short lbl_806D3C3C[];
extern const unsigned short lbl_806D3C44[];
extern const unsigned short lbl_806D3C4C[];
extern const unsigned short lbl_806D3C54[];
extern const unsigned short lbl_806D3C5C[];
extern const unsigned short lbl_806D3C64[];
extern const unsigned short lbl_806D3C6C[];
extern const unsigned short lbl_806D3C74[];
extern const unsigned short lbl_806D3C7C[];
extern const unsigned short lbl_806D3C84[];
extern const unsigned short lbl_806D3C8C[];
extern const unsigned short lbl_806D3C94[];
extern const unsigned short lbl_806D3C9C[];
extern const unsigned short lbl_806D3CA4[];
extern const unsigned short lbl_806D3CAC[];
extern const unsigned short lbl_806D3CB4[];
extern const unsigned short lbl_806D3CBC[];
extern const unsigned short lbl_806D3CC4[];
extern const unsigned short lbl_806D3CCC[];
extern const unsigned short lbl_806D3CD4[];
extern const unsigned short lbl_806D3CDC[];
extern const unsigned short lbl_806D3CE4[];
extern const unsigned short lbl_806D3CEC[];
extern const unsigned short lbl_806D3CF4[];
extern const unsigned short lbl_806D3CFC[];
extern const unsigned short lbl_806D3D04[];
extern const unsigned short lbl_806D3D0C[];
extern const unsigned short lbl_806D3D14[];
extern const unsigned short lbl_806D3D1C[];
extern const unsigned short lbl_806D3D24[];
extern const unsigned short lbl_806D3D2C[];
extern const unsigned short lbl_806D3D34[];
extern const unsigned short lbl_806D3D3C[];
extern const unsigned short lbl_806D3D44[];
extern const unsigned short lbl_806D3D4C[];
extern const unsigned short lbl_806D3D54[];
extern const unsigned short lbl_806D3D5C[];
extern const unsigned short lbl_806D3D64[];
extern const unsigned short lbl_806D3D6C[];
extern const unsigned short lbl_806D3D74[];
extern const unsigned short lbl_806D3D7C[];
extern const unsigned short lbl_806D3D84[];
extern const unsigned short lbl_806D3D8C[];
extern const unsigned short lbl_806D3D94[];
extern const unsigned short lbl_806D3D9C[];
extern const unsigned short lbl_806D3DA4[];
extern const unsigned short lbl_806D3DAC[];
extern const unsigned short lbl_806D3DB4[];
extern const unsigned short lbl_806D3DBC[];
extern const unsigned short lbl_806D3DC4[];
extern const unsigned short lbl_806D3DCC[];
extern const unsigned short lbl_806D3DD4[];
extern const unsigned short lbl_806D3DDC[];
extern const unsigned short lbl_806D3DE4[];
extern const unsigned short lbl_806D3DEC[];
extern const unsigned short lbl_806D3DF4[];
extern const unsigned short lbl_806D3DFC[];
extern const unsigned short lbl_806D3E04[];
extern const unsigned short lbl_806D3E0C[];
extern const unsigned short lbl_806D3E14[];
extern const unsigned short lbl_806D3E1C[];
extern const unsigned short lbl_806D3E24[];
extern const unsigned short lbl_806D3E2C[];
extern const unsigned short lbl_806D3E34[];
extern const unsigned short lbl_806D3E3C[];
extern const unsigned short lbl_806D3E44[];
extern const unsigned short lbl_806D3E4C[];
extern const unsigned short lbl_806D3E54[];
extern const unsigned short lbl_806D3E5C[];
extern const unsigned short lbl_806D3E64[];
extern const unsigned short lbl_806D3E6C[];
extern const unsigned short lbl_806D3E74[];
extern const unsigned short lbl_806D3E7C[];
extern const unsigned short lbl_806D3E84[];
extern const unsigned short lbl_806D3E8C[];
extern const unsigned short lbl_806D3E94[];
extern const unsigned short lbl_806D3E9C[];
extern const unsigned short lbl_806D3EA4[];
extern const unsigned short lbl_806D3EAC[];
extern const unsigned short lbl_806D3EB4[];
extern const unsigned short lbl_806D3EBC[];
extern const unsigned short lbl_806D3EC4[];
extern const unsigned short lbl_806D3ECC[];
extern const unsigned short lbl_806D3ED4[];
extern const unsigned short lbl_806D3EDC[];
extern const unsigned short lbl_806D3EE4[];
extern const unsigned short lbl_806D3EEC[];
extern const unsigned short lbl_806D3EF4[];
extern const unsigned short lbl_806D3EFC[];
extern const unsigned short lbl_806D3F04[];
extern const unsigned short lbl_806D3F0C[];
extern const unsigned short lbl_806D3F14[];
extern const unsigned short lbl_806D3F1C[];
extern const unsigned short lbl_806D3F24[];
extern const unsigned short lbl_806D3F2C[];
extern const unsigned short lbl_806D3F34[];
extern const unsigned short lbl_806D3F3C[];
extern const unsigned short lbl_806D3F44[];
extern const unsigned short lbl_806D3F4C[];
extern const unsigned short lbl_806D3F54[];
extern const unsigned short lbl_806D3F5C[];
extern const unsigned short lbl_806D3F64[];
extern const unsigned short lbl_806D3F6C[];
extern const unsigned short lbl_806D3F74[];
extern const unsigned short lbl_806D3F7C[];
extern const unsigned short lbl_806D3F84[];
extern const unsigned short lbl_806D3F8C[];
extern const unsigned short lbl_806D3F94[];
extern const unsigned short lbl_806D3F9C[];
extern const unsigned short lbl_806D3FA4[];
extern const unsigned short lbl_806D3FAC[];
extern const unsigned short lbl_806D3FB4[];
extern const unsigned short lbl_806D3FBC[];
extern const unsigned short lbl_806D3FC4[];
extern const unsigned short lbl_806D3FCC[];
extern const unsigned short lbl_806D3FD4[];
extern const unsigned short lbl_806D3FDC[];
extern const unsigned short lbl_806D3FE4[];
extern const unsigned short lbl_806D3FEC[];
extern const unsigned short lbl_806D3FF4[];
extern const unsigned short lbl_806D3FFC[];
extern const unsigned short lbl_806D4004[];
extern const unsigned short lbl_806D400C[];
extern const unsigned short lbl_806D4014[];
extern const unsigned short lbl_806D401C[];
extern const unsigned short lbl_806D4024[];
extern const unsigned short lbl_806D402C[];
extern const unsigned short lbl_806D4034[];
extern const unsigned short lbl_806D403C[];
extern const unsigned short lbl_806D4044[];
extern const unsigned short lbl_806D404C[];
extern const unsigned short lbl_806D4054[];
extern const unsigned short lbl_806D405C[];
extern const unsigned short lbl_806D4064[];
extern const unsigned short lbl_806D406C[];
extern const unsigned short lbl_806D4074[];
extern const unsigned short lbl_806D407C[];
extern const unsigned short lbl_806D4084[];
extern const unsigned short lbl_806D408C[];
extern const unsigned short lbl_806D4094[];
extern const unsigned short lbl_806D409C[];
extern const unsigned short lbl_806D40A4[];
extern const unsigned short lbl_806D40AC[];
extern const unsigned short lbl_806D40B4[];
extern const unsigned short lbl_806D40BC[];
extern const unsigned short lbl_806D40C4[];
extern const unsigned short lbl_806D40CC[];
extern const unsigned short lbl_806D40D4[];
extern const unsigned short lbl_806D40DC[];
extern const unsigned short lbl_806D40E4[];
extern const unsigned short lbl_806D40EC[];
extern const unsigned short lbl_806D40F4[];
extern const unsigned short lbl_806D40FC[];
extern const unsigned short lbl_806D4104[];
extern const unsigned short lbl_806D410C[];
extern const unsigned short lbl_806D4114[];
extern const unsigned short lbl_806D411C[];
extern const unsigned short lbl_806D4124[];
extern const unsigned short lbl_806D412C[];
extern const unsigned short lbl_806D4134[];
extern const unsigned short lbl_806D413C[];
extern const unsigned short lbl_806D4144[];
extern const unsigned short lbl_806D414C[];
extern const unsigned short lbl_806D4154[];
extern const unsigned short lbl_806D415C[];
extern const unsigned short lbl_806D4164[];
extern const unsigned short lbl_806D416C[];
extern const unsigned short lbl_806D4174[];
extern const unsigned short lbl_806D417C[];
extern const unsigned short lbl_806D4184[];
extern const unsigned short lbl_806D418C[];
extern const unsigned short lbl_806D4194[];
extern const unsigned short lbl_806D419C[];
extern const unsigned short lbl_806D41A4[];
extern const unsigned short lbl_806D41AC[];
extern const unsigned short lbl_806D41B4[];
extern const unsigned short lbl_806D41BC[];
extern const unsigned short lbl_806D41C4[];
extern const unsigned short lbl_806D41CC[];
extern const unsigned short lbl_806D41D4[];
extern const unsigned short lbl_806D41DC[];
extern const unsigned short lbl_806D41E4[];
extern const unsigned short lbl_806D41EC[];
extern const unsigned short lbl_806D41F4[];
extern const unsigned short lbl_806D41FC[];
extern const unsigned short lbl_806D4204[];
extern const unsigned short lbl_806D420C[];
extern const unsigned short lbl_806D4214[];
extern const unsigned short lbl_806D421C[];
extern const unsigned short lbl_806D4224[];
extern const unsigned short lbl_806D422C[];
extern const unsigned short lbl_806D4234[];
extern const unsigned short lbl_806D423C[];
extern const unsigned short lbl_806D4244[];
extern const unsigned short lbl_806D424C[];
extern const unsigned short lbl_806D4254[];
extern const unsigned short lbl_806D425C[];
extern const unsigned short lbl_806D4264[];
extern const unsigned short lbl_806D426C[];
extern const unsigned short lbl_806D4274[];
extern const unsigned short lbl_806D427C[];
extern const unsigned short lbl_806D4284[];
extern const unsigned short lbl_806D428C[];
extern const unsigned short lbl_806D4294[];
extern const unsigned short lbl_806D429C[];
extern const unsigned short lbl_806D42A4[];
extern const unsigned short lbl_806D42AC[];
extern const unsigned short lbl_806D42B4[];
extern const unsigned short lbl_806D42BC[];
extern const unsigned short lbl_806D42C4[];
extern const unsigned short lbl_806D42CC[];
extern const unsigned short lbl_806D42D4[];
extern const unsigned short lbl_806D42DC[];
extern const unsigned short lbl_806D42E4[];
extern const unsigned short lbl_806D42EC[];
extern const unsigned short lbl_806D42F4[];
extern const unsigned short lbl_806D42FC[];
extern const unsigned short lbl_806D4304[];
extern const unsigned short lbl_806D430C[];
extern const unsigned short lbl_806D4314[];
extern const unsigned short lbl_806D431C[];
extern const unsigned short lbl_806D4324[];
extern const unsigned short lbl_806D432C[];
extern const unsigned short lbl_806D4334[];
extern const unsigned short lbl_806D433C[];
extern const unsigned short lbl_806D4344[];
extern const unsigned short lbl_806D434C[];
extern const unsigned short lbl_806D4354[];
extern const unsigned short lbl_806D435C[];
extern const unsigned short lbl_806D4364[];
extern const unsigned short lbl_806D436C[];
extern const unsigned short lbl_806D4374[];
extern const unsigned short lbl_806D437C[];
extern const unsigned short lbl_806D4384[];
extern const unsigned short lbl_806D438C[];
extern const unsigned short lbl_806D4394[];
extern const unsigned short lbl_806D439C[];
extern const unsigned short lbl_806D43A4[];
extern const unsigned short lbl_806D43AC[];
extern const unsigned short lbl_806D43B4[];
extern const unsigned short lbl_806D43BC[];
extern const unsigned short lbl_806D43C4[];
extern const unsigned short lbl_806D43CC[];
extern const unsigned short lbl_806D43D4[];
extern const unsigned short lbl_806D43DC[];
extern const unsigned short lbl_806D43E4[];
extern const unsigned short lbl_806D43EC[];
extern const unsigned short lbl_806D43F4[];
extern const unsigned short lbl_806D43FC[];
extern const unsigned short lbl_806D4404[];
extern const unsigned short lbl_806D440C[];
extern const unsigned short lbl_806D4414[];
extern const unsigned short lbl_806D441C[];
extern const unsigned short lbl_806D4424[];
extern const unsigned short lbl_806D442C[];
extern const unsigned short lbl_806D4434[];
extern const unsigned short lbl_806D443C[];
extern const unsigned short lbl_806D4444[];
extern const unsigned short lbl_806D444C[];
extern const unsigned short lbl_806D4454[];
extern const unsigned short lbl_806D445C[];
extern const unsigned short lbl_806D4464[];
extern const unsigned short lbl_806D446C[];
extern const unsigned short lbl_806D4474[];
extern const unsigned short lbl_806D447C[];
extern const unsigned short lbl_806D4484[];
extern const unsigned short lbl_806D448C[];
extern const unsigned short lbl_806D4494[];
extern const unsigned short lbl_806D449C[];
extern const unsigned short lbl_806D44A4[];
extern const unsigned short lbl_806D44AC[];
extern const unsigned short lbl_806D44B4[];
extern const unsigned short lbl_806D44BC[];
extern const unsigned short lbl_806D44C4[];
extern const unsigned short lbl_806D44CC[];
extern const unsigned short lbl_806D44D4[];
extern const unsigned short lbl_806D44DC[];
extern const unsigned short lbl_806D44E4[];
extern const unsigned short lbl_806D44EC[];
extern const unsigned short lbl_806D44F4[];
extern const unsigned short lbl_806D44FC[];
extern const unsigned short lbl_806D4504[];
extern const unsigned short lbl_806D450C[];
extern const unsigned short lbl_806D4514[];
extern const unsigned short lbl_806D451C[];
extern const unsigned short lbl_806D4524[];
extern const unsigned short lbl_806D452C[];
extern const unsigned short lbl_806D4534[];
extern const unsigned short lbl_806D453C[];
extern const unsigned short lbl_806D4544[];
extern const unsigned short lbl_806D454C[];
extern const unsigned short lbl_806D4554[];
extern const unsigned short lbl_806D455C[];
extern const unsigned short lbl_806D4564[];
extern const unsigned short lbl_806D456C[];
extern const unsigned short lbl_806D4574[];
extern const unsigned short lbl_806D457C[];
extern const unsigned short lbl_806D4584[];
extern const unsigned short lbl_806D458C[];
extern const unsigned short lbl_806D4594[];
extern const unsigned short lbl_806D459C[];
extern const unsigned short lbl_806D45A4[];
extern const unsigned short lbl_806D45AC[];
extern const unsigned short lbl_806D45B4[];
extern const unsigned short lbl_806D45BC[];
extern const unsigned short lbl_806D45C4[];
extern const unsigned short lbl_806D45CC[];
extern const unsigned short lbl_806D45D4[];
extern const unsigned short lbl_806D45DC[];
extern const unsigned short lbl_806D45E4[];
extern const unsigned short lbl_806D45EC[];
extern const unsigned short lbl_806D45F4[];
extern const unsigned short lbl_806D45FC[];
extern const unsigned short lbl_806D4604[];
extern const unsigned short lbl_806D460C[];
extern const unsigned short lbl_806D4614[];
extern const unsigned short lbl_806D461C[];
extern const unsigned short lbl_806D4624[];
extern const unsigned short lbl_806D462C[];
extern const unsigned short lbl_806D4634[];
extern const unsigned short lbl_806D463C[];
extern const unsigned short lbl_806D4644[];
extern const unsigned short lbl_806D464C[];
extern const unsigned short lbl_806D4654[];
extern const unsigned short lbl_806D465C[];
extern const unsigned short lbl_806D4664[];
extern const unsigned short lbl_806D466C[];
extern const unsigned short lbl_806D4674[];
extern const unsigned short lbl_806D467C[];
extern const unsigned short lbl_806D4684[];
extern const unsigned short lbl_806D468C[];
extern const unsigned short lbl_806D4694[];
extern const unsigned short lbl_806D469C[];
extern const unsigned short lbl_806D46A4[];
extern const unsigned short lbl_806D46AC[];
extern const unsigned short lbl_806D46B4[];
#pragma force_active on
const char lbl_8031B7C0[] = "MARIO    ";
const char lbl_8031B7CC[] = "mario_hyouji.dat";
const char lbl_8031B7E0[] = "mario_bone_a.dat";
const char lbl_8031B7F4[] = "mario_bone_b.dat";
const char lbl_8031B808[] = "lod_mario.dat";
const char lbl_8031B818[] = "mirror_mario.dat";
const char lbl_8031B82C[] = "LUIGI    ";
const char lbl_8031B838[] = "luigi_hyouji.dat";
const char lbl_8031B84C[] = "luigi_bone_a.dat";
const char lbl_8031B860[] = "luigi_bone_b.dat";
const char lbl_8031B874[] = "lod_luigi.dat";
const char lbl_8031B884[] = "mirror_luigi.dat";
const char lbl_8031B898[] = "WARIO    ";
const char lbl_8031B8A4[] = "wario_hyouji.dat";
const char lbl_8031B8B8[] = "wario_bone_a.dat";
const char lbl_8031B8CC[] = "wario_bone_b.dat";
const char lbl_8031B8E0[] = "lod_wario.dat";
const char lbl_8031B8F0[] = "mirror_wario.dat";
const char lbl_8031B904[] = "PEACH    ";
const char lbl_8031B910[] = "peach_hyouji.dat";
const char lbl_8031B924[] = "peach_bone_a.dat";
const char lbl_8031B938[] = "peach_bone_b.dat";
const char lbl_8031B94C[] = "lod_peach.dat";
const char lbl_8031B95C[] = "mirror_peach.dat";
const char lbl_8031B970[] = "KOOPA    ";
const char lbl_8031B97C[] = "koopa_hyouji.dat";
const char lbl_8031B990[] = "koopa_bone_a.dat";
const char lbl_8031B9A4[] = "koopa_bone_b.dat";
const char lbl_8031B9B8[] = "lod_koopa.dat";
const char lbl_8031B9C8[] = "mirror_koopa.dat";
const char lbl_8031B9DC[] = "KINOPIO  ";
const char lbl_8031B9E8[] = "kinopio_hyouji.dat";
const char lbl_8031B9FC[] = "kinopio_bone_a.dat";
const char lbl_8031BA10[] = "kinopio_bone_b.dat";
const char lbl_8031BA24[] = "lod_kinopio.dat";
const char lbl_8031BA34[] = "mirror_kinopio.dat";
const char lbl_8031BA48[] = "DONKEY   ";
const char lbl_8031BA54[] = "donkey_hyouji.dat";
const char lbl_8031BA68[] = "donkey_bone_a.dat";
const char lbl_8031BA7C[] = "donkey_bone_b.dat";
const char lbl_8031BA90[] = "lod_donkey.dat";
const char lbl_8031BAA0[] = "mirror_donkey.dat";
const char lbl_8031BAB4[] = "YOSHI    ";
const char lbl_8031BAC0[] = "yoshi_hyouji.dat";
const char lbl_8031BAD4[] = "yoshi_bone_a.dat";
const char lbl_8031BAE8[] = "yoshi_bone_b.dat";
const char lbl_8031BAFC[] = "lod_yoshi.dat";
const char lbl_8031BB0C[] = "mirror_yoshi.dat";
const char lbl_8031BB20[] = "PACMAN   ";
const char lbl_8031BB2C[] = "pacman_hyouji.dat";
const char lbl_8031BB40[] = "pacman_bone_a.dat";
const char lbl_8031BB54[] = "pacman_bone_b.dat";
const char lbl_8031BB68[] = "lod_pacman.dat";
const char lbl_8031BB78[] = "mirror_pacman.dat";
const char lbl_8031BB8C[] = "MS PACMAN";
const char lbl_8031BB98[] = "mspacman_hyouji.dat";
const char lbl_8031BBAC[] = "mspacman_bone_a.dat";
const char lbl_8031BBC0[] = "mspacman_bone_b.dat";
const char lbl_8031BBD4[] = "lod_mspacman.dat";
const char lbl_8031BBE8[] = "mirror_mspacman.dat";
const char lbl_8031BBFC[] = "MONSTER  ";
const char lbl_8031BC08[] = "monster_hyouji.dat";
const char lbl_8031BC1C[] = "monster_bone_a.dat";
const char lbl_8031BC30[] = "monster_bone_b.dat";
const char lbl_8031BC44[] = "lod_monster.dat";
const char lbl_8031BC54[] = "mirror_monster.dat";
const char lbl_8031BC68[] = "WALUIGI  ";
const char lbl_8031BC74[] = "waluigi_hyouji.dat";
const char lbl_8031BC88[] = "waluigi_bone_a.dat";
const char lbl_8031BC9C[] = "waluigi_bone_b.dat";
const char lbl_8031BCB0[] = "lod_waluigi.dat";
const char lbl_8031BCC0[] = "mirror_waluigi.dat";
const char lbl_8031BCD4[] = "MAMETH   ";
const char lbl_8031BCE0[] = "mametch_hyouji.dat";
const char lbl_8031BCF4[] = "mametch_bone_a.dat";
const char lbl_8031BD08[] = "mametch_bone_b.dat";
const char lbl_8031BD1C[] = "lod_mametch.dat";
const char lbl_8031BD2C[] = "mirror_mametch.dat";
const char lbl_8031BD40[] = "NO CHARA ";
const char lbl_8031BD4C[] = "PCA_challenge.dat";
const char lbl_8031BD60[] = "PC_land_PCA_challenge_joint";
const char lbl_8031BD7C[] = "DNA_waluigi_tv.dat";
const char lbl_8031BD90[] = "DN_stadium_DNA_all_joint";
const char lbl_8031BDAC[] = "DNA_audience_all.dat";
const char lbl_8031BDC4[] = "DNA_dino_f.dat";
const char lbl_8031BDD4[] = "DNA_dino_as.dat";
const char lbl_8031BDE4[] = "DNA_dino_a_walk.dat";
const char lbl_8031BDF8[] = "DNA_spotlight_a.dat";
const char lbl_8031BE0C[] = "DNA_dino_b.dat";
const char lbl_8031BE1C[] = "DNA_airship_as.dat";
const char lbl_8031BE30[] = "MR highway";
const char lbl_8031BE3C[] = "DK jungle";
const char lbl_8031BE48[] = "WC dcity";
const char lbl_8031BE54[] = "KP castle";
const char lbl_8031BE60[] = "DN stadium";
const char lbl_8031BE6C[] = "MR highway Challenge";
const char lbl_8031BE84[] = "DK jungle Challenge";
const char lbl_8031BE98[] = "WC dcity Challenge";
const char lbl_8031BEAC[] = "PC land Challenge";
const char lbl_8031BEC0[] = "KP castle Challenge";
const char lbl_8031BED4[] = "RB road Challenge";
const char lbl_8031BEE8[] = "YI land Challenge";
const char lbl_8031BEFC[] = "DN stadium Challenge";
const char lbl_8031BF14[] = "MR_highway_share_road_joint";
const char lbl_8031BF30[] = "MR_highway_short_road_joint";
const char lbl_8031BF4C[] = "MR_highway_long_road_joint";
const char lbl_8031BF68[] = "MR_highway_short_branch_joint";
const char lbl_8031BF88[] = "MR_highway_long_branch_joint";
const char lbl_8031BFA8[] = "MR_highway_short_occlusion_joint";
const char lbl_8031BFCC[] = "MR_highway_long_occlusion_joint";
const char lbl_8031BFEC[] = "MR_highway_opac_joint";
const char lbl_8031C004[] = "MR_highway_alpha_joint";
const char lbl_8031C01C[] = "MR_highway_short_alpha_joint";
const char lbl_8031C03C[] = "MR_highway_long_alpha_joint";
const char lbl_8031C058[] = "MR_highway_short_normal_joint";
const char lbl_8031C078[] = "MR_highway_long_normal_joint";
const char lbl_8031C098[] = "MR_highway_short_reverse_joint";
const char lbl_8031C0B8[] = "MR_highway_long_reverse_joint";
const char lbl_8031C0D8[] = "DK_jungle_share_road_joint";
const char lbl_8031C0F4[] = "DK_jungle_short_road_joint";
const char lbl_8031C110[] = "DK_jungle_long_road_joint";
const char lbl_8031C12C[] = "DK_jungle_short_branch_joint";
const char lbl_8031C14C[] = "DK_jungle_long_branch_joint";
const char lbl_8031C168[] = "DK_jungle_short_occlusion_joint";
const char lbl_8031C188[] = "DK_jungle_long_occlusion_joint";
const char lbl_8031C1A8[] = "DK_jungle_opac_joint";
const char lbl_8031C1C0[] = "DK_jungle_alpha_joint";
const char lbl_8031C1D8[] = "DK_jungle_short_alpha_joint";
const char lbl_8031C1F4[] = "DK_jungle_long_alpha_joint";
const char lbl_8031C210[] = "DK_jungle_short_normal_joint";
const char lbl_8031C230[] = "DK_jungle_long_normal_joint";
const char lbl_8031C24C[] = "DK_jungle_short_reverse_joint";
const char lbl_8031C26C[] = "DK_jungle_long_reverse_joint";
const char lbl_8031C28C[] = "WC_dcity_share_road_joint";
const char lbl_8031C2A8[] = "WC_dcity_short_road_joint";
const char lbl_8031C2C4[] = "WC_dcity_long_road_joint";
const char lbl_8031C2E0[] = "WC_dcity_short_branch_joint";
const char lbl_8031C2FC[] = "WC_dcity_long_branch_joint";
const char lbl_8031C318[] = "WC_dcity_short_occlusion_joint";
const char lbl_8031C338[] = "WC_dcity_long_occlusion_joint";
const char lbl_8031C358[] = "WC_dcity_opac_joint";
const char lbl_8031C36C[] = "WC_dcity_alpha_joint";
const char lbl_8031C384[] = "WC_dcity_short_alpha_joint";
const char lbl_8031C3A0[] = "WC_dcity_long_alpha_joint";
const char lbl_8031C3BC[] = "WC_dcity_short_normal_joint";
const char lbl_8031C3D8[] = "WC_dcity_long_normal_joint";
const char lbl_8031C3F4[] = "WC_dcity_short_reverse_joint";
const char lbl_8031C414[] = "WC_dcity_long_reverse_joint";
const char lbl_8031C430[] = "PC_land_share_road_joint";
const char lbl_8031C44C[] = "PC_land_short_road_joint";
const char lbl_8031C468[] = "PC_land_long_road_joint";
const char lbl_8031C480[] = "PC_land_short_branch_joint";
const char lbl_8031C49C[] = "PC_land_long_branch_joint";
const char lbl_8031C4B8[] = "PC_land_short_occlusion_joint";
const char lbl_8031C4D8[] = "PC_land_long_occlusion_joint";
const char lbl_8031C4F8[] = "PC_land_opac_joint";
const char lbl_8031C50C[] = "PC_land_alpha_joint";
const char lbl_8031C520[] = "PC_land_short_alpha_joint";
const char lbl_8031C53C[] = "PC_land_long_alpha_joint";
const char lbl_8031C558[] = "PC_land_short_normal_joint";
const char lbl_8031C574[] = "PC_land_long_normal_joint";
const char lbl_8031C590[] = "PC_land_short_reverse_joint";
const char lbl_8031C5AC[] = "PC_land_long_reverse_joint";
const char lbl_8031C5C8[] = "KP_castle_share_road_joint";
const char lbl_8031C5E4[] = "KP_castle_short_road_joint";
const char lbl_8031C600[] = "KP_castle_long_road_joint";
const char lbl_8031C61C[] = "KP_castle_short_branch_joint";
const char lbl_8031C63C[] = "KP_castle_long_branch_joint";
const char lbl_8031C658[] = "KP_castle_short_occlusion_joint";
const char lbl_8031C678[] = "KP_castle_long_occlusion_joint";
const char lbl_8031C698[] = "KP_castle_opac_joint";
const char lbl_8031C6B0[] = "KP_castle_alpha_joint";
const char lbl_8031C6C8[] = "KP_castle_short_alpha_joint";
const char lbl_8031C6E4[] = "KP_castle_long_alpha_joint";
const char lbl_8031C700[] = "KP_castle_nofog_joint";
const char lbl_8031C718[] = "KP_castle_short_normal_joint";
const char lbl_8031C738[] = "KP_castle_long_normal_joint";
const char lbl_8031C754[] = "KP_castle_short_reverse_joint";
const char lbl_8031C774[] = "KP_castle_long_reverse_joint";
const char lbl_8031C794[] = "RB_road_share_road_joint";
const char lbl_8031C7B0[] = "RB_road_short_road_joint";
const char lbl_8031C7CC[] = "RB_road_long_road_joint";
const char lbl_8031C7E4[] = "RB_road_short_branch_joint";
const char lbl_8031C800[] = "RB_road_long_branch_joint";
const char lbl_8031C81C[] = "RB_road_short_occlusion_joint";
const char lbl_8031C83C[] = "RB_road_long_occlusion_joint";
const char lbl_8031C85C[] = "RB_road_opac_joint";
const char lbl_8031C870[] = "RB_road_alpha_joint";
const char lbl_8031C884[] = "RB_road_short_alpha_joint";
const char lbl_8031C8A0[] = "RB_road_long_alpha_joint";
const char lbl_8031C8BC[] = "RB_road_short_normal_joint";
const char lbl_8031C8D8[] = "RB_road_long_normal_joint";
const char lbl_8031C8F4[] = "RB_road_short_reverse_joint";
const char lbl_8031C910[] = "RB_road_long_reverse_joint";
const char lbl_8031C92C[] = "YI_land_share_road_joint";
const char lbl_8031C948[] = "YI_land_short_road_joint";
const char lbl_8031C964[] = "YI_land_long_road_joint";
const char lbl_8031C97C[] = "YI_land_short_branch_joint";
const char lbl_8031C998[] = "YI_land_long_branch_joint";
const char lbl_8031C9B4[] = "YI_land_short_occlusion_joint";
const char lbl_8031C9D4[] = "YI_land_long_occlusion_joint";
const char lbl_8031C9F4[] = "YI_land_opac_joint";
const char lbl_8031CA08[] = "YI_land_alpha_joint";
const char lbl_8031CA1C[] = "YI_land_short_alpha_joint";
const char lbl_8031CA38[] = "YI_land_long_alpha_joint";
const char lbl_8031CA54[] = "YI_land_short_normal_joint";
const char lbl_8031CA70[] = "YI_land_long_normal_joint";
const char lbl_8031CA8C[] = "YI_land_short_reverse_joint";
const char lbl_8031CAA8[] = "YI_land_long_reverse_joint";
const char lbl_8031CAC4[] = "DN_stadium_share_road_joint";
const char lbl_8031CAE0[] = "DN_stadium_short_road_joint";
const char lbl_8031CAFC[] = "DN_stadium_long_road_joint";
const char lbl_8031CB18[] = "DN_stadium_short_branch_joint";
const char lbl_8031CB38[] = "DN_stadium_long_branch_joint";
const char lbl_8031CB58[] = "DN_stadium_short_occlusion_joint";
const char lbl_8031CB7C[] = "DN_stadium_long_occlusion_joint";
const char lbl_8031CB9C[] = "DN_stadium_opac_joint";
const char lbl_8031CBB4[] = "DN_stadium_alpha_joint";
const char lbl_8031CBCC[] = "DN_stadium_short_alpha_joint";
const char lbl_8031CBEC[] = "DN_stadium_long_alpha_joint";
const char lbl_8031CC08[] = "DN_stadium_short_normal_joint";
const char lbl_8031CC28[] = "DN_stadium_long_normal_joint";
const char lbl_8031CC48[] = "DN_stadium_short_reverse_joint";
const char lbl_8031CC68[] = "DN_stadium_long_reverse_joint";
const char lbl_8031CC88[] = "poihana_b.dat";
const char lbl_8031CC98[] = "test_course_poihana_b_joint";
const char lbl_8031CCB4[] = "poihana_r.dat";
const char lbl_8031CCC4[] = "test_course_poihana_r_joint";
const char lbl_8031CCE0[] = "p_flower.dat";
const char lbl_8031CCF0[] = "test_course_p_flower_joint";
const char lbl_8031CD0C[] = "kinopio_byebye.dat";
const char lbl_8031CD20[] = "test_course_kinopio_byebye_joint";
const char lbl_8031CD44[] = "test_course_kinopio_jump_joint";
const char lbl_8031CD64[] = "kinopio_sit.dat";
const char lbl_8031CD74[] = "test_course_kinopio_sit_joint";
const char lbl_8031CD94[] = "test_course_f_ship.dat";
const char lbl_8031CDAC[] = "test_course_f_ship_joint";
const char lbl_8031CDC8[] = "test_course_start_gate.dat";
const char lbl_8031CDE4[] = "test_course_start_gate_joint";
const char lbl_8031CE04[] = "test_course_coconut.dat";
const char lbl_8031CE1C[] = "test_course_coconut_joint";
const char lbl_8031CE38[] = "test : short";
const char lbl_8031CE48[] = "test_course_road.dat";
const char lbl_8031CE60[] = "test : long ";
const char lbl_8031CE70[] = "mr_highway_long_Auto.bin";
const char lbl_8031CE8C[] = "mr_highway_long_Auto_R.bin";
const char lbl_8031CEA8[] = "MR_highway : short";
const char lbl_8031CEBC[] = "MRA_s_day.dat";
const char lbl_8031CECC[] = "MRA_s_eve.dat";
const char lbl_8031CEDC[] = "MRA_s_night.dat";
const char lbl_8031CEEC[] = "mr_highway_short_Auto.bin";
const char lbl_8031CF08[] = "MR_highway_short_A.dat";
const char lbl_8031CF20[] = "MR_highway_short_B.dat";
const char lbl_8031CF38[] = "MR_highway_short_C.dat";
const char lbl_8031CF50[] = "mr_highway_short.bin";
const char lbl_8031CF68[] = "mr_highway_short_Auto_R.bin";
const char lbl_8031CF84[] = "MR_highway_shade_s.dat";
const char lbl_8031CF9C[] = "MR_highway_shade_bs.dat";
const char lbl_8031CFB4[] = "MR_highway_shade_cs.dat";
const char lbl_8031CFCC[] = "MR_highway : long ";
const char lbl_8031CFE0[] = "MRA_l_day.dat";
const char lbl_8031CFF0[] = "MRA_l_eve.dat";
const char lbl_8031D000[] = "MRA_l_night.dat";
const char lbl_8031D010[] = "MR_highway_ground_C.dat";
const char lbl_8031D028[] = "MR_highway_long_A.dat";
const char lbl_8031D040[] = "MR_highway_long_B.dat";
const char lbl_8031D058[] = "MR_highway_long_C.dat";
const char lbl_8031D070[] = "mr_highway_long.bin";
const char lbl_8031D084[] = "MR_highway_shade_l.dat";
const char lbl_8031D09C[] = "MR_highway_shade_bl.dat";
const char lbl_8031D0B4[] = "MR_highway_shade_cl.dat";
const char lbl_8031D0CC[] = "DK_jungle : short";
const char lbl_8031D0E0[] = "DKA_s_day.dat";
const char lbl_8031D0F0[] = "DKA_s_eve.dat";
const char lbl_8031D100[] = "DKA_s_night.dat";
const char lbl_8031D110[] = "DK_jungle_short_C.dat";
const char lbl_8031D128[] = "dk_jungle_short_Auto.bin";
const char lbl_8031D144[] = "DK_jungle_short_A.dat";
const char lbl_8031D15C[] = "DK_jungle_short_B.dat";
const char lbl_8031D174[] = "dk_jungle_short.bin";
const char lbl_8031D188[] = "dk_jungle_short_Auto_R.bin";
const char lbl_8031D1A4[] = "DK_jungle : long ";
const char lbl_8031D1B8[] = "DKA_l_day.dat";
const char lbl_8031D1C8[] = "DKA_l_eve.dat";
const char lbl_8031D1D8[] = "DKA_l_night.dat";
const char lbl_8031D1E8[] = "DK_jungle_long_C.dat";
const char lbl_8031D200[] = "dk_jungle_long_Auto.bin";
const char lbl_8031D218[] = "DK_jungle_long_A.dat";
const char lbl_8031D230[] = "DK_jungle_long_B.dat";
const char lbl_8031D248[] = "dk_jungle_long.bin";
const char lbl_8031D25C[] = "dk_jungle_long_Auto_R.bin";
const char lbl_8031D278[] = "WC_dcity : short";
const char lbl_8031D28C[] = "WA_AS.dat";
const char lbl_8031D298[] = "WA_BS.dat";
const char lbl_8031D2A4[] = "WA_CS.dat";
const char lbl_8031D2B0[] = "wc_dcity_short_Auto.bin";
const char lbl_8031D2C8[] = "WC_dcity_short_A.dat";
const char lbl_8031D2E0[] = "WC_dcity_short_B.dat";
const char lbl_8031D2F8[] = "WC_dcity_short_C.dat";
const char lbl_8031D310[] = "wc_dcity_short.bin";
const char lbl_8031D324[] = "wc_dcity_short_Auto_R.bin";
const char lbl_8031D340[] = "WC_dcity_shade_s.dat";
const char lbl_8031D358[] = "WC_dcity : long ";
const char lbl_8031D36C[] = "wc_dcity_long_Auto.bin";
const char lbl_8031D384[] = "WC_dcity_long_A.dat";
const char lbl_8031D398[] = "WC_dcity_long_B.dat";
const char lbl_8031D3AC[] = "WC_dcity_long_C.dat";
const char lbl_8031D3C0[] = "wc_dcity_long.bin";
const char lbl_8031D3D4[] = "wc_dcity_long_Auto_R.bin";
const char lbl_8031D3F0[] = "WC_dcity_shade_l.dat";
const char lbl_8031D408[] = "PC_land : short";
const char lbl_8031D418[] = "PCL_s_day.dat";
const char lbl_8031D428[] = "pc_land_short_Auto.bin";
const char lbl_8031D440[] = "PC_land_short_a.dat";
const char lbl_8031D454[] = "pc_land_short.bin";
const char lbl_8031D468[] = "pc_land_short_a.bin";
const char lbl_8031D47C[] = "pc_land_short_b.bin";
const char lbl_8031D490[] = "pc_land_short_c.bin";
const char lbl_8031D4A4[] = "pc_land_short_Auto_R.bin";
const char lbl_8031D4C0[] = "PC_land : long ";
const char lbl_8031D4D0[] = "PCL_l_day.dat";
const char lbl_8031D4E0[] = "pc_land_long_Auto.bin";
const char lbl_8031D4F8[] = "PC_land_long_a.dat";
const char lbl_8031D50C[] = "pc_land_long.bin";
const char lbl_8031D520[] = "pc_land_long_a.bin";
const char lbl_8031D534[] = "pc_land_long_b.bin";
const char lbl_8031D548[] = "pc_land_long_c.bin";
const char lbl_8031D55C[] = "pc_land_long_Auto_R.bin";
const char lbl_8031D574[] = "KP_castle : short";
const char lbl_8031D588[] = "KPC_s_day.dat";
const char lbl_8031D598[] = "KP_castle_ground_A.dat";
const char lbl_8031D5B0[] = "kp_castle_short_Auto.bin";
const char lbl_8031D5CC[] = "kp_castle_short.bin";
const char lbl_8031D5E0[] = "kp_castle_short_Auto_R.bin";
const char lbl_8031D5FC[] = "KP_castle : long ";
const char lbl_8031D610[] = "KPC_l_day.dat";
const char lbl_8031D620[] = "KP_castle_ground_B.dat";
const char lbl_8031D638[] = "kp_castle_long_Auto.bin";
const char lbl_8031D650[] = "kp_castle_long.bin";
const char lbl_8031D664[] = "kp_castle_long_Auto_R.bin";
const char lbl_8031D680[] = "RB_road : short";
const char lbl_8031D690[] = "rb_light_A.dat";
const char lbl_8031D6A0[] = "rb_light_B.dat";
const char lbl_8031D6B0[] = "rb_light_C.dat";
const char lbl_8031D6C0[] = "rb_light_D.dat";
const char lbl_8031D6D0[] = "rb_road_short_Auto.bin";
const char lbl_8031D6E8[] = "RB_road_short_a.dat";
const char lbl_8031D6FC[] = "RB_road_short_b.dat";
const char lbl_8031D710[] = "RB_road_short_c.dat";
const char lbl_8031D724[] = "RB_road_short_d.dat";
const char lbl_8031D738[] = "rb_road_short.bin";
const char lbl_8031D74C[] = "rb_road_short_Auto_R.bin";
const char lbl_8031D768[] = "RB_road : long ";
const char lbl_8031D778[] = "rb_road_long_Auto.bin";
const char lbl_8031D790[] = "RB_road_long_a.dat";
const char lbl_8031D7A4[] = "RB_road_long_b.dat";
const char lbl_8031D7B8[] = "RB_road_long_c.dat";
const char lbl_8031D7CC[] = "RB_road_long_d.dat";
const char lbl_8031D7E0[] = "rb_road_long.bin";
const char lbl_8031D7F4[] = "rb_road_long_Auto_R.bin";
const char lbl_8031D80C[] = "RB_road_long_a_r.dat";
const char lbl_8031D824[] = "RB_road_long_b_r.dat";
const char lbl_8031D83C[] = "RB_road_long_c_r.dat";
const char lbl_8031D854[] = "RB_road_long_d_r.dat";
const char lbl_8031D86C[] = "rb_road_long_r.bin";
const char lbl_8031D880[] = "YI_LAND : short";
const char lbl_8031D890[] = "YI_land_short_a.dat";
const char lbl_8031D8A4[] = "yi_land_short_Auto.bin";
const char lbl_8031D8BC[] = "yi_land_short.bin";
const char lbl_8031D8D0[] = "yi_land_short_Auto_R.bin";
const char lbl_8031D8EC[] = "YI_LAND : long ";
const char lbl_8031D8FC[] = "YI_land_long_a.dat";
const char lbl_8031D910[] = "yi_land_long_Auto.bin";
const char lbl_8031D928[] = "yi_land_long.bin";
const char lbl_8031D93C[] = "yi_land_long_Auto_R.bin";
const char lbl_8031D954[] = "DN_stadium : short";
const char lbl_8031D968[] = "dn_stadium_short_a.dat";
const char lbl_8031D980[] = "dn_stadium_short_Auto.bin";
const char lbl_8031D99C[] = "dn_stadium_short.bin";
const char lbl_8031D9B4[] = "dn_stadium_short_Auto_R.bin";
const char lbl_8031D9D0[] = "dn_stadium_shade_as.dat";
const char lbl_8031D9E8[] = "DN_stadium : long ";
const char lbl_8031D9FC[] = "dn_stadium_long_a.dat";
const char lbl_8031DA14[] = "dn_stadium_long_Auto.bin";
const char lbl_8031DA30[] = "dn_stadium_long.bin";
const char lbl_8031DA44[] = "dn_stadium__long.bin";
const char lbl_8031DA5C[] = "dn_stadium_long_Auto_R.bin";
const char lbl_8031DA78[] = "dn_stadium_shade_al.dat";
const char lbl_8031DA90[] = "MR_highway challenge";
const char lbl_8031DAA8[] = "MR_highway_challenge.dat";
const char lbl_8031DAC4[] = "mr_highway_challenge.bin";
const char lbl_8031DAE0[] = "DK_jungle challenge";
const char lbl_8031DAF4[] = "DK_jungle_challenge.dat";
const char lbl_8031DB0C[] = "WC_dcity challenge";
const char lbl_8031DB20[] = "WC_dcity_challenge.dat";
const char lbl_8031DB38[] = "wc_dcity_challenge.bin";
const char lbl_8031DB50[] = "PC_land challenge";
const char lbl_8031DB64[] = "PC_land_challenge.dat";
const char lbl_8031DB7C[] = "pc_land_challenge.bin";
const char lbl_8031DB94[] = "KP_castle challenge";
const char lbl_8031DBA8[] = "KP_castle_challenge.dat";
const char lbl_8031DBC0[] = "kp_castle_challenge.bin";
const char lbl_8031DBD8[] = "RB_road challenge";
const char lbl_8031DBEC[] = "rb_road_challenge.bin";
const char lbl_8031DC04[] = "YI_LAND challenge";
const char lbl_8031DC18[] = "DN_stadium challenge";
const char lbl_8031DC30[] = "dn_stadium_challenge.dat";
const char lbl_8031DC4C[] = "dn_stadium_challenge.bin";
const unsigned short NameCheck_CardName_rodata_8031DC68[6] = { 0x82A0, 0x82A2, 0x82A6, 0x82AB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DC74[6] = { 0x82A0, 0x82A2, 0x82CC, 0x82B1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DC80[6] = { 0x82A0, 0x82AB, 0x82E0, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DC8C[6] = { 0x82A0, 0x82B3, 0x82B1, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DC98[6] = { 0x82A0, 0x82B5, 0x82AB, 0x82E8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DCA4[6] = { 0x82A0, 0x82DF, 0x82B1, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DCB0[6] = { 0x82A2, 0x82BD, 0x82B1, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DCBC[6] = { 0x82A2, 0x82DF, 0x82AD, 0x82E7, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DCC8[6] = { 0x82A2, 0x82F1, 0x82A9, 0x82AD, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DCD4[6] = { 0x82A2, 0x82F1, 0x82AF, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DCE0[6] = { 0x82A2, 0x82F1, 0x82CC, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DCEC[6] = { 0x82A2, 0x82F1, 0x82CE, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DCF8[6] = { 0x82A2, 0x82F1, 0x82E0, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD04[6] = { 0x82A4, 0x82B7, 0x82CC, 0x82EB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD10[6] = { 0x82A4, 0x82DC, 0x82B8, 0x82DF, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD1C[6] = { 0x82A6, 0x82B7, 0x82A6, 0x82DE, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD28[6] = { 0x82A6, 0x82BD, 0x82F1, 0x82DA, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD34[6] = { 0x82A8, 0x82C1, 0x82CF, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD40[6] = { 0x82A8, 0x82C8, 0x82C9, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD4C[6] = { 0x82A8, 0x82C8, 0x82C9, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD58[6] = { 0x82A8, 0x82DC, 0x82ED, 0x82E8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD64[6] = { 0x82A8, 0x82ED, 0x82A2, 0x82E2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD70[6] = { 0x82A8, 0x82F1, 0x82DA, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD7C[6] = { 0x82AA, 0x82A2, 0x82AB, 0x82BF, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD88[6] = { 0x82AA, 0x82A2, 0x82B6, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DD94[6] = { 0x82AA, 0x82BF, 0x82E1, 0x82DF, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DDA0[6] = { 0x82A9, 0x82ED, 0x82DA, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DDAC[6] = { 0x82AA, 0x82F1, 0x82B5, 0x82E1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DDB8[6] = { 0x82AB, 0x815B, 0x82B9, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DDC4[6] = { 0x82AB, 0x82A9, 0x82B6, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DDD0[6] = { 0x82AB, 0x82AE, 0x82E9, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DDDC[6] = { 0x82AB, 0x82AF, 0x82A2, 0x82B6, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DDE8[6] = { 0x82AB, 0x82B6, 0x82E9, 0x82B5, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DDF4[6] = { 0x82AB, 0x82BF, 0x82AA, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE00[6] = { 0x82AB, 0x82E3, 0x82A4, 0x82B6, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE0C[6] = { 0x82AB, 0x82F1, 0x82BD, 0x82DC, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE18[6] = { 0x82AD, 0x815B, 0x82E8, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE24[6] = { 0x82AD, 0x82EB, 0x82F1, 0x82DA, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE30[6] = { 0x82B1, 0x82A4, 0x82DC, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE3C[6] = { 0x82B1, 0x815B, 0x82DC, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE48[6] = { 0x82B1, 0x82A9, 0x82A2, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE54[6] = { 0x82B1, 0x82C3, 0x82A9, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE60[6] = { 0x82B4, 0x815B, 0x82DF, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE6C[6] = { 0x82B3, 0x82A2, 0x82CD, 0x82C4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE78[6] = { 0x82B3, 0x82F1, 0x82B7, 0x82AF, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE84[6] = { 0x82B5, 0x82C8, 0x82B6, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE90[6] = { 0x82B6, 0x82D5, 0x82B5, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DE9C[6] = { 0x82B5, 0x82E1, 0x82B9, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DEA8[6] = { 0x82B6, 0x82E5, 0x82A4, 0x82D3, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DEB4[6] = { 0x82B6, 0x82E5, 0x82AF, 0x82C2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DEC0[6] = { 0x82B6, 0x82E5, 0x82B1, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DECC[6] = { 0x82B5, 0x82E5, 0x82B6, 0x82E5, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DED8[6] = { 0x82B7, 0x82A9, 0x82C6, 0x82EB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DEE4[6] = { 0x82B7, 0x82D8, 0x82E9, 0x82DC, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DEF0[6] = { 0x82B8, 0x82E8, 0x82B9, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DEFC[6] = { 0x82B9, 0x82A2, 0x82A6, 0x82AB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF08[6] = { 0x82B9, 0x82A2, 0x82B1, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF14[6] = { 0x82B9, 0x82A2, 0x82CD, 0x82AD, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF20[6] = { 0x82B9, 0x82C1, 0x82AD, 0x82B7, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF2C[6] = { 0x82B9, 0x82F1, 0x82B6, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF38[6] = { 0x82B9, 0x82F1, 0x82B8, 0x82E8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF44[6] = { 0x82BB, 0x82A4, 0x82B6, 0x82D3, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF50[6] = { 0x82BD, 0x82B2, 0x82B3, 0x82AD, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF5C[6] = { 0x82BD, 0x82DC, 0x82AB, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF68[6] = { 0x82BD, 0x82E8, 0x82CE, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF74[6] = { 0x82BE, 0x82F1, 0x82B1, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF80[6] = { 0x82BD, 0x82F1, 0x82DB, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF8C[6] = { 0x82BF, 0x82E5, 0x82A4, 0x82E8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DF98[6] = { 0x82BF, 0x82F1, 0x82A9, 0x82B7, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DFA4[6] = { 0x82BF, 0x82F1, 0x82BF, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DFB0[6] = { 0x82C5, 0x82A9, 0x82BF, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DFBC[6] = { 0x82C4, 0x82F1, 0x82DA, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DFC8[6] = { 0x82C7, 0x82A4, 0x82C4, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DFD4[6] = { 0x82C6, 0x82A4, 0x82C8, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DFE0[6] = { 0x82C7, 0x82AB, 0x82E3, 0x82BB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DFEC[6] = { 0x82C7, 0x82AB, 0x82E3, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031DFF8[6] = { 0x82C7, 0x82DF, 0x82AD, 0x82E7, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E004[6] = { 0x82C7, 0x82E0, 0x82C1, 0x82BD, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E010[6] = { 0x82C7, 0x82E0, 0x82C1, 0x82C4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E01C[6] = { 0x82C7, 0x82E0, 0x82C1, 0x82C6, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E028[6] = { 0x82C6, 0x82E9, 0x82A6, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E034[6] = { 0x82C8, 0x82A9, 0x82BE, 0x82B5, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E040[6] = { 0x82C8, 0x82F1, 0x82B9, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E04C[6] = { 0x82C9, 0x82B1, 0x82E6, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E058[6] = { 0x82CA, 0x82DC, 0x82C1, 0x82AB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E064[6] = { 0x82CA, 0x82EA, 0x82CA, 0x82EA, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E070[6] = { 0x82CE, 0x829F, 0x82AC, 0x82C8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E07C[6] = { 0x82CE, 0x815B, 0x82B6, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E088[6] = { 0x82CF, 0x82A2, 0x8359, 0x838A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E094[6] = { 0x82CF, 0x82A2, 0x82B8, 0x82E8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E0A0[6] = { 0x82CE, 0x82A2, 0x82C7, 0x82AD, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E0AC[6] = { 0x82CD, 0x82A2, 0x82DD, 0x82B7, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E0B8[6] = { 0x82CE, 0x82BF, 0x82E5, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E0C4[6] = { 0x82CF, 0x82F1, 0x82CF, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E0D0[6] = { 0x82D1, 0x815B, 0x82BF, 0x82AD, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E0DC[6] = { 0x82D0, 0x82C1, 0x82AB, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E0E8[6] = { 0x82D2, 0x82F1, 0x82B3, 0x82EB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E0F4[6] = { 0x82D3, 0x829F, 0x82C1, 0x82AD, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E100[6] = { 0x82D3, 0x82AE, 0x82B5, 0x82E1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E10C[6] = { 0x82D4, 0x82B3, 0x82A2, 0x82AD, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E118[6] = { 0x82D4, 0x82BD, 0x82CE, 0x82B1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E124[6] = { 0x82D3, 0x82EB, 0x82A4, 0x82B6, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E130[6] = { 0x82D6, 0x82E9, 0x82D8, 0x82B7, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E13C[6] = { 0x82D6, 0x82EB, 0x82A2, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E148[6] = { 0x82D9, 0x82A4, 0x82AF, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E154[6] = { 0x82D9, 0x815B, 0x82AF, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E160[6] = { 0x82D9, 0x82AD, 0x82B9, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E16C[6] = { 0x82DB, 0x82B1, 0x82BF, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E178[6] = { 0x82DB, 0x82B1, 0x82D8, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E184[6] = { 0x82DB, 0x82E8, 0x82B1, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E190[6] = { 0x82DC, 0x82F1, 0x82B6, 0x82E9, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E19C[6] = { 0x82DD, 0x82C2, 0x82AD, 0x82BF, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E1A8[6] = { 0x82DD, 0x82C2, 0x82B1, 0x82B5, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E1B4[6] = { 0x82DF, 0x82C1, 0x82A9, 0x82BF, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E1C0[6] = { 0x82E0, 0x82A4, 0x82B6, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E1CC[6] = { 0x82E0, 0x82F1, 0x82E0, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E1D8[6] = { 0x82E2, 0x82E7, 0x82B9, 0x82EB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E1E4[6] = { 0x82E2, 0x82E8, 0x82B1, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E1F0[6] = { 0x82E2, 0x82E8, 0x82B3, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E1FC[6] = { 0x82E2, 0x82E8, 0x82BF, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E208[6] = { 0x82E2, 0x82E8, 0x82DC, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E214[6] = { 0x82E2, 0x82F1, 0x82AB, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E220[6] = { 0x82E6, 0x82A2, 0x82E6, 0x82A2, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E22C[6] = { 0x82E6, 0x82C2, 0x82A0, 0x82B5, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E238[6] = { 0x82E7, 0x82C5, 0x82A1, 0x82F1, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E244[6] = { 0x82E7, 0x82F1, 0x82B1, 0x82A4, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E250[6] = { 0x82EB, 0x82F1, 0x82CF, 0x82E8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E25C[6] = { 0x82A0, 0x82A2, 0x82CA, 0x82B6, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E268[6] = { 0x82A0, 0x82AB, 0x82DF, 0x82AD, 0x82E7, 0 };
const unsigned short NameCheck_CardName_rodata_8031E274[6] = { 0x82A0, 0x82E9, 0x82A9, 0x82A2, 0x82BE, 0 };
const unsigned short NameCheck_CardName_rodata_8031E280[6] = { 0x82A2, 0x82AB, 0x82E6, 0x82CE, 0x82A2, 0 };
const unsigned short NameCheck_CardName_rodata_8031E28C[6] = { 0x82A2, 0x82B9, 0x82B1, 0x82B6, 0x82AB, 0 };
const unsigned short NameCheck_CardName_rodata_8031E298[6] = { 0x82A2, 0x82CA, 0x82B1, 0x82EB, 0x82B5, 0 };
const unsigned short NameCheck_CardName_rodata_8031E2A4[6] = { 0x82A2, 0x82CA, 0x82B2, 0x82EB, 0x82B5, 0 };
const unsigned short NameCheck_CardName_rodata_8031E2B0[6] = { 0x82A2, 0x82CA, 0x82B6, 0x82C9, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E2BC[6] = { 0x82A4, 0x82DC, 0x82CC, 0x82D9, 0x82CB, 0 };
const unsigned short NameCheck_CardName_rodata_8031E2C8[6] = { 0x82A6, 0x82B7, 0x82AB, 0x82E0, 0x815B, 0 };
const unsigned short NameCheck_CardName_rodata_8031E2D4[6] = { 0x82A6, 0x82D0, 0x82DF, 0x82DC, 0x82E9, 0 };
const unsigned short NameCheck_CardName_rodata_8031E2E0[6] = { 0x82A8, 0x82B5, 0x82E0, 0x82C7, 0x82E8, 0 };
const unsigned short NameCheck_CardName_rodata_8031E2EC[6] = { 0x82A8, 0x82BF, 0x82E1, 0x82AD, 0x82DD, 0 };
const unsigned short NameCheck_CardName_rodata_8031E2F8[6] = { 0x82A8, 0x82C8, 0x82D8, 0x82C1, 0x82C6, 0 };
const unsigned short NameCheck_CardName_rodata_8031E304[6] = { 0x82A9, 0x82B3, 0x82C1, 0x82A9, 0x82AB, 0 };
const unsigned short NameCheck_CardName_rodata_8031E310[6] = { 0x82A9, 0x82BD, 0x82C4, 0x82A8, 0x82BF, 0 };
const unsigned short NameCheck_CardName_rodata_8031E31C[6] = { 0x82A9, 0x82C8, 0x82C2, 0x82F1, 0x82DA, 0 };
const unsigned short NameCheck_CardName_rodata_8031E328[6] = { 0x82A9, 0x82ED, 0x82BE, 0x82DA, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E334[6] = { 0x82A9, 0x82ED, 0x82DE, 0x82B1, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E340[6] = { 0x82AB, 0x82B6, 0x82E5, 0x82A4, 0x82A2, 0 };
const unsigned short NameCheck_CardName_rodata_8031E34C[6] = { 0x82AB, 0x82C4, 0x82A1, 0x82AA, 0x82A2, 0 };
const unsigned short NameCheck_CardName_rodata_8031E358[6] = { 0x82AB, 0x82E5, 0x82A4, 0x82B6, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E364[6] = { 0x82AB, 0x82F1, 0x82B2, 0x82EB, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E370[6] = { 0x82AD, 0x82DD, 0x82C6, 0x82E8, 0x82E2, 0 };
const unsigned short NameCheck_CardName_rodata_8031E37C[6] = { 0x82AD, 0x82E7, 0x82DD, 0x82B6, 0x82A0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E388[6] = { 0x82AD, 0x82E8, 0x82C6, 0x82E8, 0x82B7, 0 };
const unsigned short NameCheck_CardName_rodata_8031E394[6] = { 0x82AF, 0x82C6, 0x82A4, 0x82B6, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E3A0[6] = { 0x82B0, 0x82F1, 0x82BF, 0x82B6, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E3AC[6] = { 0x82B2, 0x82A4, 0x82D1, 0x82E5, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E3B8[6] = { 0x82B2, 0x82B4, 0x82A2, 0x82B5, 0x82E5, 0 };
const unsigned short NameCheck_CardName_rodata_8031E3C4[6] = { 0x82B6, 0x82B2, 0x82AD, 0x82CE, 0x82E7, 0 };
const unsigned short NameCheck_CardName_rodata_8031E3D0[6] = { 0x82B5, 0x82E5, 0x82AD, 0x82B1, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E3DC[6] = { 0x82B6, 0x82E5, 0x82BF, 0x82E3, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E3E8[6] = { 0x82B6, 0x82F1, 0x82AE, 0x82ED, 0x82A2, 0 };
const unsigned short NameCheck_CardName_rodata_8031E3F4[6] = { 0x82B9, 0x82A2, 0x82D1, 0x82E5, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E400[6] = { 0x82BC, 0x82CA, 0x82C1, 0x82C4, 0x82E9, 0 };
const unsigned short NameCheck_CardName_rodata_8031E40C[6] = { 0x82BE, 0x82C1, 0x82BF, 0x82DC, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E418[6] = { 0x82BD, 0x82F1, 0x82BB, 0x82AB, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E424[6] = { 0x82BF, 0x82A6, 0x82A8, 0x82AD, 0x82EA, 0 };
const unsigned short NameCheck_CardName_rodata_8031E430[6] = { 0x82BF, 0x82E1, 0x82F1, 0x82B1, 0x82EB, 0 };
const unsigned short NameCheck_CardName_rodata_8031E43C[6] = { 0x82BF, 0x82E5, 0x82C1, 0x82CF, 0x82E8, 0 };
const unsigned short NameCheck_CardName_rodata_8031E448[6] = { 0x82BF, 0x82E5, 0x82CF, 0x815B, 0x82E8, 0 };
const unsigned short NameCheck_CardName_rodata_8031E454[6] = { 0x82C7, 0x82A4, 0x82ED, 0x82BF, 0x82AD, 0 };
const unsigned short NameCheck_CardName_rodata_8031E460[6] = { 0x82C6, 0x82B3, 0x82C2, 0x82C9, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E46C[6] = { 0x82C7, 0x82B3, 0x82DC, 0x82ED, 0x82E8, 0 };
const unsigned short NameCheck_CardName_rodata_8031E478[6] = { 0x82C6, 0x82E9, 0x82B1, 0x82D3, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E484[6] = { 0x82C9, 0x82E5, 0x82A4, 0x82C7, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E490[6] = { 0x82CE, 0x829F, 0x815B, 0x82B6, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E49C[6] = { 0x82CE, 0x82A2, 0x82B5, 0x82E3, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E4A8[6] = { 0x82CE, 0x82A9, 0x82BF, 0x82E5, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E4B4[6] = { 0x82D3, 0x82A5, 0x82E7, 0x82BF, 0x82A8, 0 };
const unsigned short NameCheck_CardName_rodata_8031E4C0[6] = { 0x82D4, 0x82E7, 0x82AD, 0x82DD, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E4CC[6] = { 0x82D3, 0x82EB, 0x82A4, 0x82B5, 0x82E1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E4D8[6] = { 0x82D9, 0x82CB, 0x82D0, 0x82EB, 0x82A2, 0 };
const unsigned short NameCheck_CardName_rodata_8031E4E4[6] = { 0x82DA, 0x82D6, 0x82DD, 0x82A0, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E4F0[6] = { 0x82DC, 0x82A9, 0x82C8, 0x82A2, 0x82D3, 0 };
const unsigned short NameCheck_CardName_rodata_8031E4FC[6] = { 0x82DC, 0x82E8, 0x82D3, 0x829F, 0x82C8, 0 };
const unsigned short NameCheck_CardName_rodata_8031E508[6] = { 0x82DC, 0x82F1, 0x82B5, 0x82E3, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E514[6] = { 0x82DD, 0x82A9, 0x82A2, 0x82B1, 0x82AD, 0 };
const unsigned short NameCheck_CardName_rodata_8031E520[6] = { 0x82DF, 0x82AD, 0x82E7, 0x82A4, 0x82BF, 0 };
const unsigned short NameCheck_CardName_rodata_8031E52C[6] = { 0x82DF, 0x82AD, 0x82E7, 0x82CD, 0x82F1, 0 };
const unsigned short NameCheck_CardName_rodata_8031E538[6] = { 0x82E2, 0x82AD, 0x82BF, 0x82E3, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E544[6] = { 0x82E2, 0x82D4, 0x82C9, 0x82E7, 0x82DD, 0 };
const unsigned short NameCheck_CardName_rodata_8031E550[6] = { 0x82E7, 0x82A2, 0x82D1, 0x82E5, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E55C[6] = { 0x82E7, 0x82D4, 0x82D9, 0x82C4, 0x82E9, 0 };
const unsigned short NameCheck_CardName_rodata_8031E568[6] = { 0x82E8, 0x82F1, 0x82D1, 0x82E5, 0x82A4, 0 };
const unsigned short NameCheck_CardName_rodata_8031E574[6] = { 0x8394, 0x829F, 0x82AC, 0x82C8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E580[6] = { 0x82DD, 0x82C2, 0x82AD, 0x82E7, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E58C[6] = { 0x8341, 0x8343, 0x8347, 0x834C, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E598[6] = { 0x8341, 0x8343, 0x836D, 0x8352, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E5A4[6] = { 0x8341, 0x834C, 0x8382, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E5B0[6] = { 0x8341, 0x8354, 0x8352, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E5BC[6] = { 0x8341, 0x8356, 0x834C, 0x838A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E5C8[6] = { 0x8341, 0x8381, 0x8352, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E5D4[6] = { 0x8343, 0x835E, 0x8352, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E5E0[6] = { 0x8343, 0x8381, 0x834E, 0x8389, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E5EC[6] = { 0x8343, 0x8393, 0x834A, 0x834E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E5F8[6] = { 0x8343, 0x8393, 0x8350, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E604[6] = { 0x8343, 0x8393, 0x836D, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E610[6] = { 0x8343, 0x8393, 0x836F, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E61C[6] = { 0x8343, 0x8393, 0x8382, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E628[6] = { 0x8394, 0x8340, 0x834D, 0x8369, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E634[6] = { 0x8345, 0x8358, 0x836D, 0x838D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E640[6] = { 0x8345, 0x837D, 0x8359, 0x8381, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E64C[6] = { 0x8347, 0x8358, 0x8347, 0x8380, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E658[6] = { 0x8347, 0x835E, 0x8393, 0x837B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E664[6] = { 0x8349, 0x8362, 0x8370, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E670[6] = { 0x8349, 0x8369, 0x836A, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E67C[6] = { 0x8349, 0x8369, 0x836A, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E688[6] = { 0x8349, 0x837D, 0x838F, 0x838A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E694[6] = { 0x8349, 0x838F, 0x8343, 0x8384, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E6A0[6] = { 0x8349, 0x8393, 0x837B, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E6AC[6] = { 0x834B, 0x8343, 0x834C, 0x8360, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E6B8[6] = { 0x834B, 0x8343, 0x8357, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E6C4[6] = { 0x834B, 0x8360, 0x8383, 0x8381, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E6D0[6] = { 0x834A, 0x838F, 0x837B, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E6DC[6] = { 0x834B, 0x8393, 0x8356, 0x8383, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E6E8[6] = { 0x834C, 0x815B, 0x835A, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E6F4[6] = { 0x834C, 0x834A, 0x8357, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E700[6] = { 0x834C, 0x834F, 0x838B, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E70C[6] = { 0x834C, 0x8350, 0x8343, 0x8357, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E718[6] = { 0x834C, 0x8357, 0x838B, 0x8356, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E724[6] = { 0x834C, 0x8360, 0x834B, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E730[6] = { 0x834C, 0x8385, 0x8345, 0x8357, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E73C[6] = { 0x834C, 0x8393, 0x835E, 0x837D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E748[6] = { 0x834E, 0x815B, 0x838A, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E754[6] = { 0x834E, 0x838D, 0x8393, 0x837B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E760[6] = { 0x8352, 0x8345, 0x837D, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E76C[6] = { 0x8352, 0x815B, 0x837D, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E778[6] = { 0x8352, 0x834A, 0x8343, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E784[6] = { 0x8352, 0x8364, 0x834A, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E790[6] = { 0x8355, 0x815B, 0x8381, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E79C[6] = { 0x8354, 0x8343, 0x836E, 0x8365, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E7A8[6] = { 0x8354, 0x8393, 0x8358, 0x8350, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E7B4[6] = { 0x8356, 0x8369, 0x8357, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E7C0[6] = { 0x8357, 0x8376, 0x8356, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E7CC[6] = { 0x8356, 0x8383, 0x835A, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E7D8[6] = { 0x8357, 0x8387, 0x8345, 0x8374, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E7E4[6] = { 0x8357, 0x8387, 0x8350, 0x8363, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E7F0[6] = { 0x8357, 0x8387, 0x8352, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E7FC[6] = { 0x8356, 0x8387, 0x8357, 0x8387, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E808[6] = { 0x8358, 0x834A, 0x8367, 0x838D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E814[6] = { 0x8358, 0x8379, 0x838B, 0x837D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E820[6] = { 0x8359, 0x838A, 0x835A, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E82C[6] = { 0x835A, 0x8343, 0x8347, 0x834C, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E838[6] = { 0x835A, 0x8343, 0x8352, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E844[6] = { 0x835A, 0x8343, 0x836E, 0x834E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E850[6] = { 0x835A, 0x8362, 0x834E, 0x8358, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E85C[6] = { 0x835A, 0x8393, 0x8357, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E868[6] = { 0x835A, 0x8393, 0x8359, 0x838A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E874[6] = { 0x835C, 0x8345, 0x8357, 0x8374, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E880[6] = { 0x835E, 0x8353, 0x8354, 0x834E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E88C[6] = { 0x835E, 0x837D, 0x834C, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E898[6] = { 0x835E, 0x838A, 0x836F, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E8A4[6] = { 0x835F, 0x8393, 0x8352, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E8B0[6] = { 0x835E, 0x8393, 0x837C, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E8BC[6] = { 0x8360, 0x8387, 0x8345, 0x838A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E8C8[6] = { 0x8360, 0x8393, 0x834A, 0x8358, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E8D4[6] = { 0x8360, 0x8393, 0x8360, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E8E0[6] = { 0x8366, 0x834A, 0x8360, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E8EC[6] = { 0x8365, 0x8393, 0x837B, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E8F8[6] = { 0x8368, 0x8345, 0x8365, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E904[6] = { 0x8367, 0x8345, 0x8369, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E910[6] = { 0x8368, 0x834C, 0x8385, 0x835C, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E91C[6] = { 0x8368, 0x834C, 0x8385, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E928[6] = { 0x8368, 0x8381, 0x834E, 0x8389, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E934[6] = { 0x8368, 0x8382, 0x8362, 0x835E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E940[6] = { 0x8368, 0x8382, 0x8362, 0x8365, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E94C[6] = { 0x8368, 0x8382, 0x8362, 0x8367, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E958[6] = { 0x8367, 0x838B, 0x8347, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E964[6] = { 0x8369, 0x834A, 0x835F, 0x8356, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E970[6] = { 0x8369, 0x8393, 0x835A, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E97C[6] = { 0x836A, 0x8352, 0x8388, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E988[6] = { 0x836B, 0x837D, 0x8362, 0x834C, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E994[6] = { 0x836B, 0x838C, 0x836B, 0x838C, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E9A0[6] = { 0x836F, 0x8340, 0x834D, 0x8369, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E9AC[6] = { 0x836F, 0x815B, 0x8357, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E9B8[6] = { 0x8370, 0x8343, 0x8359, 0x838A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E9C4[6] = { 0x8370, 0x8343, 0x82B8, 0x82E8, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E9D0[6] = { 0x836F, 0x8343, 0x8368, 0x834E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E9DC[6] = { 0x836E, 0x8343, 0x837E, 0x8358, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E9E8[6] = { 0x836F, 0x8360, 0x8387, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031E9F4[6] = { 0x8370, 0x8393, 0x8370, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA00[6] = { 0x8372, 0x815B, 0x8360, 0x834E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA0C[6] = { 0x8371, 0x8362, 0x834C, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA18[6] = { 0x8373, 0x8393, 0x8354, 0x838D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA24[6] = { 0x8374, 0x8340, 0x8362, 0x834E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA30[6] = { 0x8374, 0x834F, 0x8356, 0x8383, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA3C[6] = { 0x8375, 0x8354, 0x8343, 0x834E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA48[6] = { 0x8375, 0x835E, 0x836F, 0x8352, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA54[6] = { 0x8374, 0x838D, 0x8345, 0x8357, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA60[6] = { 0x8377, 0x838B, 0x8379, 0x8358, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA6C[6] = { 0x8377, 0x838D, 0x8343, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA78[6] = { 0x837A, 0x8345, 0x8350, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA84[6] = { 0x837A, 0x815B, 0x8350, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA90[6] = { 0x837A, 0x834E, 0x835A, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EA9C[6] = { 0x837C, 0x8352, 0x8360, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EAA8[6] = { 0x837C, 0x8352, 0x8379, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EAB4[6] = { 0x837C, 0x838A, 0x8352, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EAC0[6] = { 0x837D, 0x8393, 0x8357, 0x838B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EACC[6] = { 0x837E, 0x8363, 0x834E, 0x8360, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EAD8[6] = { 0x837E, 0x8363, 0x834E, 0x8389, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EAE4[6] = { 0x837E, 0x8363, 0x8352, 0x8356, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EAF0[6] = { 0x8381, 0x8362, 0x834A, 0x8360, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EAFC[6] = { 0x8382, 0x8345, 0x8357, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB08[6] = { 0x8382, 0x8393, 0x8382, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB14[6] = { 0x8384, 0x8389, 0x82B9, 0x82EB, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB20[6] = { 0x8384, 0x838A, 0x8352, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB2C[6] = { 0x8384, 0x838A, 0x8354, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB38[6] = { 0x8384, 0x838A, 0x8360, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB44[6] = { 0x8384, 0x838A, 0x837D, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB50[6] = { 0x8384, 0x8393, 0x834C, 0x815B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB5C[6] = { 0x8388, 0x8343, 0x8388, 0x8343, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB68[6] = { 0x8388, 0x8363, 0x8341, 0x8356, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB74[6] = { 0x8389, 0x8366, 0x8342, 0x8393, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB80[6] = { 0x8389, 0x8393, 0x8352, 0x8345, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB8C[6] = { 0x838D, 0x8393, 0x8370, 0x838A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EB98[6] = { 0x8341, 0x8343, 0x836B, 0x8357, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EBA4[6] = { 0x8341, 0x834C, 0x8381, 0x834E, 0x8389, 0 };
const unsigned short NameCheck_CardName_rodata_8031EBB0[6] = { 0x8341, 0x838B, 0x834A, 0x8343, 0x835F, 0 };
const unsigned short NameCheck_CardName_rodata_8031EBBC[6] = { 0x8343, 0x834C, 0x8388, 0x836F, 0x8343, 0 };
const unsigned short NameCheck_CardName_rodata_8031EBC8[6] = { 0x8343, 0x835A, 0x8352, 0x8357, 0x834C, 0 };
const unsigned short NameCheck_CardName_rodata_8031EBD4[6] = { 0x8343, 0x836B, 0x8352, 0x838D, 0x8356, 0 };
const unsigned short NameCheck_CardName_rodata_8031EBE0[6] = { 0x8343, 0x836B, 0x8353, 0x838D, 0x8356, 0 };
const unsigned short NameCheck_CardName_rodata_8031EBEC[6] = { 0x8343, 0x836B, 0x8357, 0x836A, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EBF8[6] = { 0x8345, 0x837D, 0x836D, 0x837A, 0x836C, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC04[6] = { 0x8347, 0x8358, 0x834C, 0x8382, 0x815B, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC10[6] = { 0x8347, 0x8371, 0x8381, 0x837D, 0x838B, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC1C[6] = { 0x8349, 0x8356, 0x8382, 0x8368, 0x838A, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC28[6] = { 0x8349, 0x8360, 0x8383, 0x834E, 0x837E, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC34[6] = { 0x8349, 0x8369, 0x8379, 0x8362, 0x8367, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC40[6] = { 0x834A, 0x8354, 0x8362, 0x834A, 0x834C, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC4C[6] = { 0x834A, 0x835E, 0x8365, 0x8349, 0x8360, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC58[6] = { 0x834A, 0x8369, 0x8363, 0x8393, 0x837B, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC64[6] = { 0x834A, 0x838F, 0x835F, 0x837B, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC70[6] = { 0x834A, 0x838F, 0x8380, 0x8352, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC7C[6] = { 0x834C, 0x8357, 0x8387, 0x8345, 0x8343, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC88[6] = { 0x834C, 0x8365, 0x8342, 0x834B, 0x8343, 0 };
const unsigned short NameCheck_CardName_rodata_8031EC94[6] = { 0x834C, 0x8387, 0x8345, 0x8357, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031ECA0[6] = { 0x834C, 0x8393, 0x8353, 0x838D, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031ECAC[6] = { 0x834E, 0x837E, 0x8367, 0x838A, 0x8384, 0 };
const unsigned short NameCheck_CardName_rodata_8031ECB8[6] = { 0x834E, 0x8389, 0x837E, 0x8357, 0x8341, 0 };
const unsigned short NameCheck_CardName_rodata_8031ECC4[6] = { 0x834E, 0x838A, 0x8367, 0x838A, 0x8358, 0 };
const unsigned short NameCheck_CardName_rodata_8031ECD0[6] = { 0x8350, 0x8367, 0x8345, 0x8357, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031ECDC[6] = { 0x8351, 0x8393, 0x8360, 0x8357, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031ECE8[6] = { 0x8353, 0x8345, 0x8372, 0x8387, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031ECF4[6] = { 0x8353, 0x8355, 0x8343, 0x8356, 0x8387, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED00[6] = { 0x8357, 0x8353, 0x834E, 0x836F, 0x8389, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED0C[6] = { 0x8356, 0x8387, 0x834E, 0x8352, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED18[6] = { 0x8357, 0x8387, 0x8360, 0x8385, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED24[6] = { 0x8357, 0x8393, 0x834F, 0x838F, 0x8343, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED30[6] = { 0x835A, 0x8343, 0x8372, 0x8387, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED3C[6] = { 0x835D, 0x836B, 0x8362, 0x8365, 0x838B, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED48[6] = { 0x835F, 0x8362, 0x8360, 0x837D, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED54[6] = { 0x835E, 0x8393, 0x835C, 0x834C, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED60[6] = { 0x8360, 0x8347, 0x8349, 0x834E, 0x838C, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED6C[6] = { 0x8360, 0x8383, 0x8393, 0x8352, 0x838D, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED78[6] = { 0x8360, 0x8387, 0x8362, 0x8370, 0x838A, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED84[6] = { 0x8360, 0x8387, 0x8370, 0x815B, 0x838A, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED90[6] = { 0x8368, 0x8345, 0x838F, 0x8360, 0x834E, 0 };
const unsigned short NameCheck_CardName_rodata_8031ED9C[6] = { 0x8367, 0x8354, 0x8363, 0x836A, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EDA8[6] = { 0x8368, 0x8354, 0x837D, 0x838F, 0x838A, 0 };
const unsigned short NameCheck_CardName_rodata_8031EDB4[6] = { 0x8367, 0x838B, 0x8352, 0x8374, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031EDC0[6] = { 0x836A, 0x8387, 0x8345, 0x8368, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031EDCC[6] = { 0x836F, 0x8340, 0x815B, 0x8357, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EDD8[6] = { 0x836F, 0x8343, 0x8356, 0x8385, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EDE4[6] = { 0x836F, 0x834A, 0x8360, 0x8387, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EDF0[6] = { 0x8374, 0x8346, 0x8389, 0x8360, 0x8349, 0 };
const unsigned short NameCheck_CardName_rodata_8031EDFC[6] = { 0x8375, 0x8389, 0x834E, 0x837E, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE08[6] = { 0x8374, 0x838D, 0x8345, 0x8356, 0x8383, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE14[6] = { 0x837A, 0x836C, 0x8371, 0x838D, 0x8343, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE20[6] = { 0x837B, 0x8377, 0x837E, 0x8341, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE2C[6] = { 0x837D, 0x834A, 0x8369, 0x8343, 0x8374, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE38[6] = { 0x837D, 0x838A, 0x8374, 0x8340, 0x8369, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE44[6] = { 0x837D, 0x8393, 0x8356, 0x8385, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE50[6] = { 0x837E, 0x834A, 0x8343, 0x8352, 0x834E, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE5C[6] = { 0x8381, 0x834E, 0x8389, 0x8345, 0x8360, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE68[6] = { 0x8381, 0x834E, 0x8389, 0x836E, 0x8393, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE74[6] = { 0x8384, 0x834E, 0x8360, 0x8385, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE80[6] = { 0x8384, 0x8375, 0x836A, 0x8389, 0x837E, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE8C[6] = { 0x8389, 0x8343, 0x8372, 0x8387, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031EE98[6] = { 0x8389, 0x8375, 0x837A, 0x8365, 0x838B, 0 };
const unsigned short NameCheck_CardName_rodata_8031EEA4[6] = { 0x838A, 0x8393, 0x8372, 0x8387, 0x8345, 0 };
const unsigned short NameCheck_CardName_rodata_8031EEB0[6] = { 0x8260, 0x826D, 0x8260, 0x826B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EEBC[6] = { 0x8260, 0x826D, 0x8274, 0x8272, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EEC8[6] = { 0x8260, 0x8271, 0x8272, 0x8264, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EED4[6] = { 0x8261, 0x8274, 0x8272, 0x8274, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EEE0[6] = { 0x8262, 0x826B, 0x8268, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EEEC[6] = { 0x8262, 0x826E, 0x8262, 0x826A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EEF8[6] = { 0x8262, 0x826E, 0x826E, 0x826D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF04[6] = { 0x8262, 0x8274, 0x826D, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF10[6] = { 0x8263, 0x8260, 0x826C, 0x826D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF1C[6] = { 0x8263, 0x8268, 0x8262, 0x826A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF28[6] = { 0x8263, 0x8278, 0x826A, 0x8264, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF34[6] = { 0x8265, 0x8196, 0x8196, 0x826A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF40[6] = { 0x8265, 0x817E, 0x817E, 0x826A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF4C[6] = { 0x8265, 0x8274, 0x8262, 0x826A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF58[6] = { 0x8266, 0x826E, 0x826E, 0x826A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF64[6] = { 0x8266, 0x8271, 0x826E, 0x8264, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF70[6] = { 0x8267, 0x8264, 0x826B, 0x826B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF7C[6] = { 0x8269, 0x8268, 0x8279, 0x8279, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF88[6] = { 0x826A, 0x8260, 0x8261, 0x826E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EF94[6] = { 0x826A, 0x8268, 0x826A, 0x8264, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EFA0[6] = { 0x826A, 0x826B, 0x8268, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EFAC[6] = { 0x826A, 0x8274, 0x826D, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EFB8[6] = { 0x826E, 0x8272, 0x8267, 0x8268, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EFC4[6] = { 0x826F, 0x8268, 0x8272, 0x8272, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EFD0[6] = { 0x826F, 0x826E, 0x8271, 0x826D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EFDC[6] = { 0x8270, 0x8274, 0x8268, 0x826C, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EFE8[6] = { 0x8271, 0x8260, 0x826F, 0x8264, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031EFF4[6] = { 0x8272, 0x8267, 0x8196, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F000[6] = { 0x8272, 0x8267, 0x817E, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F00C[6] = { 0x8272, 0x8267, 0x8268, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F018[6] = { 0x8272, 0x826B, 0x8274, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F024[6] = { 0x8273, 0x8268, 0x8273, 0x8272, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F030[6] = { 0x8273, 0x8276, 0x8260, 0x8273, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F03C[6] = { 0x8278, 0x826E, 0x8273, 0x8274, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F048[6] = { 0x8261, 0x8260, 0x826D, 0x8263, 0x8260, 0 };
const unsigned short NameCheck_CardName_rodata_8031F054[6] = { 0x8261, 0x8268, 0x826A, 0x826A, 0x826E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F060[6] = { 0x8261, 0x8268, 0x8273, 0x8262, 0x8267, 0 };
const unsigned short NameCheck_CardName_rodata_8031F06C[6] = { 0x8261, 0x826E, 0x826D, 0x8264, 0x8271, 0 };
const unsigned short NameCheck_CardName_rodata_8031F078[6] = { 0x8262, 0x8267, 0x8268, 0x826D, 0x826A, 0 };
const unsigned short NameCheck_CardName_rodata_8031F084[6] = { 0x8263, 0x8260, 0x8271, 0x826A, 0x8278, 0 };
const unsigned short NameCheck_CardName_rodata_8031F090[6] = { 0x8263, 0x8268, 0x826B, 0x8263, 0x826E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F09C[6] = { 0x8263, 0x826E, 0x8269, 0x8268, 0x826D, 0 };
const unsigned short NameCheck_CardName_rodata_8031F0A8[6] = { 0x8263, 0x826E, 0x826A, 0x826E, 0x8274, 0 };
const unsigned short NameCheck_CardName_rodata_8031F0B4[6] = { 0x8264, 0x8260, 0x8273, 0x826C, 0x8264, 0 };
const unsigned short NameCheck_CardName_rodata_8031F0C0[6] = { 0x8265, 0x8264, 0x826B, 0x8262, 0x8267, 0 };
const unsigned short NameCheck_CardName_rodata_8031F0CC[6] = { 0x8265, 0x8274, 0x8266, 0x826B, 0x8278, 0 };
const unsigned short NameCheck_CardName_rodata_8031F0D8[6] = { 0x8265, 0x8274, 0x826A, 0x8264, 0x826D, 0 };
const unsigned short NameCheck_CardName_rodata_8031F0E4[6] = { 0x8267, 0x8268, 0x826D, 0x8268, 0x826D, 0 };
const unsigned short NameCheck_CardName_rodata_8031F0F0[6] = { 0x8268, 0x8279, 0x8260, 0x8271, 0x8268, 0 };
const unsigned short NameCheck_CardName_rodata_8031F0FC[6] = { 0x8269, 0x826E, 0x826A, 0x826E, 0x8274, 0 };
const unsigned short NameCheck_CardName_rodata_8031F108[6] = { 0x826A, 0x8260, 0x8261, 0x826E, 0x8274, 0 };
const unsigned short NameCheck_CardName_rodata_8031F114[6] = { 0x826A, 0x8264, 0x8273, 0x826E, 0x8274, 0 };
const unsigned short NameCheck_CardName_rodata_8031F120[6] = { 0x826A, 0x8268, 0x826A, 0x8264, 0x8268, 0 };
const unsigned short NameCheck_CardName_rodata_8031F12C[6] = { 0x826C, 0x8260, 0x826D, 0x826A, 0x826E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F138[6] = { 0x826C, 0x8278, 0x8260, 0x8272, 0x8272, 0 };
const unsigned short NameCheck_CardName_rodata_8031F144[6] = { 0x826D, 0x8268, 0x8266, 0x8266, 0x8260, 0 };
const unsigned short NameCheck_CardName_rodata_8031F150[6] = { 0x826D, 0x8268, 0x826D, 0x826F, 0x8274, 0 };
const unsigned short NameCheck_CardName_rodata_8031F15C[6] = { 0x826E, 0x826A, 0x8260, 0x826C, 0x8264, 0 };
const unsigned short NameCheck_CardName_rodata_8031F168[6] = { 0x826E, 0x826C, 0x8264, 0x826A, 0x826E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F174[6] = { 0x826E, 0x826D, 0x8261, 0x826E, 0x8274, 0 };
const unsigned short NameCheck_CardName_rodata_8031F180[6] = { 0x826F, 0x8264, 0x826D, 0x8268, 0x8272, 0 };
const unsigned short NameCheck_CardName_rodata_8031F18C[6] = { 0x826F, 0x8271, 0x8268, 0x8262, 0x826A, 0 };
const unsigned short NameCheck_CardName_rodata_8031F198[6] = { 0x826F, 0x8274, 0x8272, 0x8272, 0x8278, 0 };
const unsigned short NameCheck_CardName_rodata_8031F1A4[6] = { 0x8270, 0x8274, 0x8264, 0x8264, 0x8271, 0 };
const unsigned short NameCheck_CardName_rodata_8031F1B0[6] = { 0x8272, 0x8264, 0x826C, 0x8264, 0x826D, 0 };
const unsigned short NameCheck_CardName_rodata_8031F1BC[6] = { 0x8273, 0x8268, 0x8263, 0x8263, 0x8278, 0 };
const unsigned short NameCheck_CardName_rodata_8031F1C8[6] = { 0x8273, 0x8268, 0x826D, 0x8261, 0x8260, 0 };
const unsigned short NameCheck_CardName_rodata_8031F1D4[6] = { 0x8273, 0x8268, 0x8273, 0x8273, 0x8278, 0 };
const unsigned short NameCheck_CardName_rodata_8031F1E0[6] = { 0x8273, 0x8274, 0x826D, 0x8261, 0x826E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F1EC[6] = { 0x8276, 0x8267, 0x826E, 0x8271, 0x8264, 0 };
const unsigned short NameCheck_CardName_rodata_8031F1F8[6] = { 0x8278, 0x826E, 0x8273, 0x8272, 0x8274, 0 };
const unsigned short NameCheck_CardName_rodata_8031F204[6] = { 0x8281, 0x828E, 0x8281, 0x828C, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F210[6] = { 0x8281, 0x828E, 0x8295, 0x8293, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F21C[6] = { 0x8281, 0x8292, 0x8293, 0x8285, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F228[6] = { 0x8282, 0x8295, 0x8293, 0x8295, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F234[6] = { 0x8283, 0x828C, 0x8289, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F240[6] = { 0x8283, 0x828F, 0x8283, 0x828B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F24C[6] = { 0x8283, 0x828F, 0x828F, 0x828E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F258[6] = { 0x8283, 0x8295, 0x828E, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F264[6] = { 0x8284, 0x8281, 0x828D, 0x828E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F270[6] = { 0x8284, 0x8289, 0x8283, 0x828B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F27C[6] = { 0x8284, 0x8299, 0x828B, 0x8285, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F288[6] = { 0x8286, 0x8196, 0x8196, 0x828B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F294[6] = { 0x8286, 0x817E, 0x817E, 0x828B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F2A0[6] = { 0x8286, 0x8295, 0x8283, 0x828B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F2AC[6] = { 0x8287, 0x828F, 0x828F, 0x828B, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F2B8[6] = { 0x8287, 0x8292, 0x828F, 0x8285, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F2C4[6] = { 0x8288, 0x8285, 0x828C, 0x828C, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F2D0[6] = { 0x828A, 0x8289, 0x829A, 0x829A, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F2DC[6] = { 0x828B, 0x8281, 0x8282, 0x828F, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F2E8[6] = { 0x828B, 0x8289, 0x828B, 0x8285, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F2F4[6] = { 0x828B, 0x828C, 0x8289, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F300[6] = { 0x828B, 0x8295, 0x828E, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F30C[6] = { 0x828F, 0x8293, 0x8288, 0x8289, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F318[6] = { 0x8290, 0x8289, 0x8293, 0x8293, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F324[6] = { 0x8290, 0x828F, 0x8292, 0x828E, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F330[6] = { 0x8291, 0x8295, 0x8289, 0x828D, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F33C[6] = { 0x8292, 0x8281, 0x8290, 0x8285, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F348[6] = { 0x8293, 0x8288, 0x8196, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F354[6] = { 0x8293, 0x8288, 0x817E, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F360[6] = { 0x8293, 0x8288, 0x8289, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F36C[6] = { 0x8293, 0x828C, 0x8295, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F378[6] = { 0x8294, 0x8289, 0x8294, 0x8293, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F384[6] = { 0x8294, 0x8297, 0x8281, 0x8294, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F390[6] = { 0x8299, 0x828F, 0x8294, 0x8295, 0, 0 };
const unsigned short NameCheck_CardName_rodata_8031F39C[6] = { 0x8282, 0x8281, 0x828E, 0x8284, 0x8281, 0 };
const unsigned short NameCheck_CardName_rodata_8031F3A8[6] = { 0x8282, 0x8289, 0x828B, 0x828B, 0x828F, 0 };
const unsigned short NameCheck_CardName_rodata_8031F3B4[6] = { 0x8282, 0x8289, 0x8294, 0x8283, 0x8288, 0 };
const unsigned short NameCheck_CardName_rodata_8031F3C0[6] = { 0x8282, 0x828F, 0x828E, 0x8285, 0x8292, 0 };
const unsigned short NameCheck_CardName_rodata_8031F3CC[6] = { 0x8283, 0x8288, 0x8289, 0x828E, 0x828B, 0 };
const unsigned short NameCheck_CardName_rodata_8031F3D8[6] = { 0x8284, 0x8281, 0x8292, 0x828B, 0x8299, 0 };
const unsigned short NameCheck_CardName_rodata_8031F3E4[6] = { 0x8284, 0x8289, 0x828C, 0x8284, 0x828F, 0 };
const unsigned short NameCheck_CardName_rodata_8031F3F0[6] = { 0x8284, 0x828F, 0x828A, 0x8289, 0x828E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F3FC[6] = { 0x8284, 0x828F, 0x828B, 0x828F, 0x8295, 0 };
const unsigned short NameCheck_CardName_rodata_8031F408[6] = { 0x8285, 0x8281, 0x8294, 0x828D, 0x8285, 0 };
const unsigned short NameCheck_CardName_rodata_8031F414[6] = { 0x8286, 0x8285, 0x828C, 0x8283, 0x8288, 0 };
const unsigned short NameCheck_CardName_rodata_8031F420[6] = { 0x8286, 0x8295, 0x8287, 0x828C, 0x8299, 0 };
const unsigned short NameCheck_CardName_rodata_8031F42C[6] = { 0x8286, 0x8295, 0x828B, 0x8285, 0x828E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F438[6] = { 0x8288, 0x8289, 0x828E, 0x8289, 0x828E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F444[6] = { 0x8289, 0x829A, 0x8281, 0x8292, 0x8289, 0 };
const unsigned short NameCheck_CardName_rodata_8031F450[6] = { 0x828A, 0x828F, 0x828B, 0x828F, 0x8295, 0 };
const unsigned short NameCheck_CardName_rodata_8031F45C[6] = { 0x828B, 0x8281, 0x8282, 0x828F, 0x8295, 0 };
const unsigned short NameCheck_CardName_rodata_8031F468[6] = { 0x828B, 0x8285, 0x8294, 0x828F, 0x8295, 0 };
const unsigned short NameCheck_CardName_rodata_8031F474[6] = { 0x828B, 0x8289, 0x828B, 0x8285, 0x8289, 0 };
const unsigned short NameCheck_CardName_rodata_8031F480[6] = { 0x828D, 0x8281, 0x828E, 0x828B, 0x828F, 0 };
const unsigned short NameCheck_CardName_rodata_8031F48C[6] = { 0x828D, 0x8299, 0x8281, 0x8293, 0x8293, 0 };
const unsigned short NameCheck_CardName_rodata_8031F498[6] = { 0x828E, 0x8289, 0x8287, 0x8287, 0x8281, 0 };
const unsigned short NameCheck_CardName_rodata_8031F4A4[6] = { 0x828E, 0x8289, 0x828E, 0x8290, 0x8295, 0 };
const unsigned short NameCheck_CardName_rodata_8031F4B0[6] = { 0x828F, 0x828B, 0x8281, 0x828D, 0x8285, 0 };
const unsigned short NameCheck_CardName_rodata_8031F4BC[6] = { 0x828F, 0x828D, 0x8285, 0x828B, 0x828F, 0 };
const unsigned short NameCheck_CardName_rodata_8031F4C8[6] = { 0x828F, 0x828E, 0x8282, 0x828F, 0x8295, 0 };
const unsigned short NameCheck_CardName_rodata_8031F4D4[6] = { 0x8290, 0x8285, 0x828E, 0x8289, 0x8293, 0 };
const unsigned short NameCheck_CardName_rodata_8031F4E0[6] = { 0x8290, 0x8292, 0x8289, 0x8283, 0x828B, 0 };
const unsigned short NameCheck_CardName_rodata_8031F4EC[6] = { 0x8290, 0x8295, 0x8293, 0x8293, 0x8299, 0 };
const unsigned short NameCheck_CardName_rodata_8031F4F8[6] = { 0x8291, 0x8295, 0x8285, 0x8285, 0x8292, 0 };
const unsigned short NameCheck_CardName_rodata_8031F504[6] = { 0x8293, 0x8285, 0x828D, 0x8285, 0x828E, 0 };
const unsigned short NameCheck_CardName_rodata_8031F510[6] = { 0x8294, 0x8289, 0x8284, 0x8284, 0x8299, 0 };
const unsigned short NameCheck_CardName_rodata_8031F51C[6] = { 0x8294, 0x8289, 0x828E, 0x8282, 0x8281, 0 };
const unsigned short NameCheck_CardName_rodata_8031F528[6] = { 0x8294, 0x8289, 0x8294, 0x8294, 0x8299, 0 };
const unsigned short NameCheck_CardName_rodata_8031F534[6] = { 0x8294, 0x8295, 0x828E, 0x8282, 0x828F, 0 };
const unsigned short NameCheck_CardName_rodata_8031F540[6] = { 0x8297, 0x8288, 0x828F, 0x8292, 0x8285, 0 };
const unsigned short NameCheck_CardName_rodata_8031F54C[6] = { 0x8299, 0x828F, 0x8294, 0x8293, 0x8295, 0 };
/* banned-word table: anchor + 0x72E8, read by NameCheck_ScanBannedWords */
static const char *const sBannedWords[1067] = {
    (const char *)lbl_806D3624,
    (const char *)lbl_806D362C,
    (const char *)lbl_806D3634,
    (const char *)lbl_806D363C,
    (const char *)lbl_806D3644,
    (const char *)lbl_806D364C,
    (const char *)lbl_806D3654,
    (const char *)lbl_806D365C,
    (const char *)lbl_806D3664,
    (const char *)lbl_806D366C,
    (const char *)lbl_806D3674,
    (const char *)lbl_806D367C,
    (const char *)lbl_806D3684,
    (const char *)lbl_806D368C,
    (const char *)lbl_806D3694,
    (const char *)lbl_806D369C,
    (const char *)lbl_806D36A4,
    (const char *)lbl_806D36AC,
    (const char *)lbl_806D36B4,
    (const char *)lbl_806D36BC,
    (const char *)lbl_806D36C4,
    (const char *)lbl_806D36CC,
    (const char *)lbl_806D36D4,
    (const char *)lbl_806D36DC,
    (const char *)lbl_806D36E4,
    (const char *)lbl_806D36EC,
    (const char *)lbl_806D36F4,
    (const char *)lbl_806D36FC,
    (const char *)lbl_806D3704,
    (const char *)lbl_806D370C,
    (const char *)lbl_806D3714,
    (const char *)lbl_806D371C,
    (const char *)lbl_806D3724,
    (const char *)lbl_806D372C,
    (const char *)lbl_806D3734,
    (const char *)lbl_806D373C,
    (const char *)lbl_806D3744,
    (const char *)lbl_806D374C,
    (const char *)lbl_806D3754,
    (const char *)lbl_806D375C,
    (const char *)lbl_806D3764,
    (const char *)lbl_806D376C,
    (const char *)lbl_806D3774,
    (const char *)lbl_806D377C,
    (const char *)lbl_806D3784,
    (const char *)lbl_806D378C,
    (const char *)lbl_806D3794,
    (const char *)lbl_806D379C,
    (const char *)lbl_806D37A4,
    (const char *)lbl_806D37AC,
    (const char *)lbl_806D37B4,
    (const char *)lbl_806D37BC,
    (const char *)lbl_806D37C4,
    (const char *)lbl_806D37CC,
    (const char *)lbl_806D37D4,
    (const char *)lbl_806D37DC,
    (const char *)lbl_806D37E4,
    (const char *)lbl_806D37EC,
    (const char *)lbl_806D37F4,
    (const char *)lbl_806D37FC,
    (const char *)lbl_806D3804,
    (const char *)lbl_806D380C,
    (const char *)lbl_806D3814,
    (const char *)lbl_806D381C,
    (const char *)lbl_806D3824,
    (const char *)lbl_806D382C,
    (const char *)lbl_806D3834,
    (const char *)lbl_806D383C,
    (const char *)lbl_806D3844,
    (const char *)lbl_806D384C,
    (const char *)lbl_806D3854,
    (const char *)lbl_806D385C,
    (const char *)lbl_806D3864,
    (const char *)lbl_806D386C,
    (const char *)lbl_806D3874,
    (const char *)lbl_806D387C,
    (const char *)lbl_806D3884,
    (const char *)lbl_806D388C,
    (const char *)lbl_806D3894,
    (const char *)lbl_806D389C,
    (const char *)lbl_806D38A4,
    (const char *)lbl_806D38AC,
    (const char *)lbl_806D38B4,
    (const char *)lbl_806D38BC,
    (const char *)lbl_806D38C4,
    (const char *)lbl_806D38CC,
    (const char *)lbl_806D38D4,
    (const char *)lbl_806D38DC,
    (const char *)lbl_806D38E4,
    (const char *)lbl_806D38EC,
    (const char *)lbl_806D38F4,
    (const char *)lbl_806D38FC,
    (const char *)lbl_806D3904,
    (const char *)lbl_806D390C,
    (const char *)lbl_806D3914,
    (const char *)lbl_806D391C,
    (const char *)lbl_806D3924,
    (const char *)lbl_806D392C,
    (const char *)lbl_806D3934,
    (const char *)lbl_806D393C,
    (const char *)lbl_806D3944,
    (const char *)lbl_806D394C,
    (const char *)lbl_806D3954,
    (const char *)lbl_806D395C,
    (const char *)lbl_806D3964,
    (const char *)lbl_806D396C,
    (const char *)lbl_806D3974,
    (const char *)lbl_806D397C,
    (const char *)lbl_806D3984,
    (const char *)lbl_806D398C,
    (const char *)lbl_806D3994,
    (const char *)lbl_806D399C,
    (const char *)lbl_806D39A4,
    (const char *)lbl_806D39AC,
    (const char *)lbl_806D39B4,
    (const char *)lbl_806D39BC,
    (const char *)lbl_806D39C4,
    (const char *)lbl_806D39CC,
    (const char *)lbl_806D39D4,
    (const char *)lbl_806D39DC,
    (const char *)lbl_806D39E4,
    (const char *)lbl_806D39EC,
    (const char *)lbl_806D39F4,
    (const char *)lbl_806D39FC,
    (const char *)lbl_806D3A04,
    (const char *)lbl_806D3A0C,
    (const char *)lbl_806D3A14,
    (const char *)lbl_806D3A1C,
    (const char *)lbl_806D3A24,
    (const char *)lbl_806D3A2C,
    (const char *)lbl_806D3A34,
    (const char *)lbl_806D3A3C,
    (const char *)lbl_806D3A44,
    (const char *)lbl_806D3A4C,
    (const char *)lbl_806D3A54,
    (const char *)lbl_806D3A5C,
    (const char *)lbl_806D3A64,
    (const char *)lbl_806D3A6C,
    (const char *)lbl_806D3A74,
    (const char *)lbl_806D3A7C,
    (const char *)lbl_806D3A84,
    (const char *)lbl_806D3A8C,
    (const char *)lbl_806D3A94,
    (const char *)lbl_806D3A9C,
    (const char *)lbl_806D3AA4,
    (const char *)lbl_806D3AAC,
    (const char *)lbl_806D3AB4,
    (const char *)lbl_806D3ABC,
    (const char *)lbl_806D3AC4,
    (const char *)lbl_806D3ACC,
    (const char *)lbl_806D3AD4,
    (const char *)lbl_806D3ADC,
    (const char *)lbl_806D3AE4,
    (const char *)lbl_806D3AEC,
    (const char *)lbl_806D3AF4,
    (const char *)lbl_806D3AFC,
    (const char *)lbl_806D3B04,
    (const char *)lbl_806D3B0C,
    (const char *)lbl_806D3B14,
    (const char *)lbl_806D3B1C,
    (const char *)lbl_806D3B24,
    (const char *)lbl_806D3B2C,
    (const char *)lbl_806D3B34,
    (const char *)lbl_806D3B3C,
    (const char *)lbl_806D3B44,
    (const char *)lbl_806D3B4C,
    (const char *)lbl_806D3B54,
    (const char *)lbl_806D3B5C,
    (const char *)lbl_806D3B64,
    (const char *)lbl_806D3B6C,
    (const char *)lbl_806D3B74,
    (const char *)lbl_806D3B7C,
    (const char *)lbl_806D3B84,
    (const char *)lbl_806D3B8C,
    (const char *)lbl_806D3B94,
    (const char *)lbl_806D3B9C,
    (const char *)lbl_806D3BA4,
    (const char *)lbl_806D3BAC,
    (const char *)lbl_806D3BB4,
    (const char *)lbl_806D3BBC,
    (const char *)lbl_806D3BC4,
    (const char *)lbl_806D3BCC,
    (const char *)lbl_806D3BD4,
    (const char *)lbl_806D3BDC,
    (const char *)lbl_806D3BE4,
    (const char *)lbl_806D3BEC,
    (const char *)lbl_806D3BF4,
    (const char *)lbl_806D3BFC,
    (const char *)lbl_806D3C04,
    (const char *)lbl_806D3C0C,
    (const char *)lbl_806D3C14,
    (const char *)lbl_806D3C1C,
    (const char *)lbl_806D3C24,
    (const char *)lbl_806D3C2C,
    (const char *)lbl_806D3C34,
    (const char *)lbl_806D3C3C,
    (const char *)lbl_806D3C44,
    (const char *)lbl_806D3C4C,
    (const char *)lbl_806D3C54,
    (const char *)lbl_806D3C5C,
    (const char *)lbl_806D3C64,
    (const char *)lbl_806D3C6C,
    (const char *)lbl_806D3C74,
    (const char *)lbl_806D3C7C,
    (const char *)lbl_806D3C84,
    (const char *)NameCheck_CardName_rodata_8031DC68,
    (const char *)NameCheck_CardName_rodata_8031DC74,
    (const char *)NameCheck_CardName_rodata_8031DC80,
    (const char *)NameCheck_CardName_rodata_8031DC8C,
    (const char *)NameCheck_CardName_rodata_8031DC98,
    (const char *)NameCheck_CardName_rodata_8031DCA4,
    (const char *)NameCheck_CardName_rodata_8031DCB0,
    (const char *)NameCheck_CardName_rodata_8031DCBC,
    (const char *)NameCheck_CardName_rodata_8031DCC8,
    (const char *)NameCheck_CardName_rodata_8031DCD4,
    (const char *)NameCheck_CardName_rodata_8031DCE0,
    (const char *)NameCheck_CardName_rodata_8031DCEC,
    (const char *)NameCheck_CardName_rodata_8031DCF8,
    (const char *)NameCheck_CardName_rodata_8031DD04,
    (const char *)NameCheck_CardName_rodata_8031DD10,
    (const char *)NameCheck_CardName_rodata_8031DD1C,
    (const char *)NameCheck_CardName_rodata_8031DD28,
    (const char *)NameCheck_CardName_rodata_8031DD34,
    (const char *)NameCheck_CardName_rodata_8031DD40,
    (const char *)NameCheck_CardName_rodata_8031DD4C,
    (const char *)NameCheck_CardName_rodata_8031DD58,
    (const char *)NameCheck_CardName_rodata_8031DD64,
    (const char *)NameCheck_CardName_rodata_8031DD70,
    (const char *)NameCheck_CardName_rodata_8031DD7C,
    (const char *)NameCheck_CardName_rodata_8031DD88,
    (const char *)NameCheck_CardName_rodata_8031DD94,
    (const char *)NameCheck_CardName_rodata_8031DDA0,
    (const char *)NameCheck_CardName_rodata_8031DDAC,
    (const char *)NameCheck_CardName_rodata_8031DDB8,
    (const char *)NameCheck_CardName_rodata_8031DDC4,
    (const char *)NameCheck_CardName_rodata_8031DDD0,
    (const char *)NameCheck_CardName_rodata_8031DDDC,
    (const char *)NameCheck_CardName_rodata_8031DDE8,
    (const char *)NameCheck_CardName_rodata_8031DDF4,
    (const char *)NameCheck_CardName_rodata_8031DE00,
    (const char *)NameCheck_CardName_rodata_8031DE0C,
    (const char *)NameCheck_CardName_rodata_8031DE18,
    (const char *)NameCheck_CardName_rodata_8031DE24,
    (const char *)NameCheck_CardName_rodata_8031DE30,
    (const char *)NameCheck_CardName_rodata_8031DE3C,
    (const char *)NameCheck_CardName_rodata_8031DE48,
    (const char *)NameCheck_CardName_rodata_8031DE54,
    (const char *)NameCheck_CardName_rodata_8031DE60,
    (const char *)NameCheck_CardName_rodata_8031DE6C,
    (const char *)NameCheck_CardName_rodata_8031DE78,
    (const char *)NameCheck_CardName_rodata_8031DE84,
    (const char *)NameCheck_CardName_rodata_8031DE90,
    (const char *)NameCheck_CardName_rodata_8031DE9C,
    (const char *)NameCheck_CardName_rodata_8031DEA8,
    (const char *)NameCheck_CardName_rodata_8031DEB4,
    (const char *)NameCheck_CardName_rodata_8031DEC0,
    (const char *)NameCheck_CardName_rodata_8031DECC,
    (const char *)NameCheck_CardName_rodata_8031DED8,
    (const char *)NameCheck_CardName_rodata_8031DEE4,
    (const char *)NameCheck_CardName_rodata_8031DEF0,
    (const char *)NameCheck_CardName_rodata_8031DEFC,
    (const char *)NameCheck_CardName_rodata_8031DF08,
    (const char *)NameCheck_CardName_rodata_8031DF14,
    (const char *)NameCheck_CardName_rodata_8031DF20,
    (const char *)NameCheck_CardName_rodata_8031DF2C,
    (const char *)NameCheck_CardName_rodata_8031DF38,
    (const char *)NameCheck_CardName_rodata_8031DF44,
    (const char *)NameCheck_CardName_rodata_8031DF50,
    (const char *)NameCheck_CardName_rodata_8031DF5C,
    (const char *)NameCheck_CardName_rodata_8031DF68,
    (const char *)NameCheck_CardName_rodata_8031DF74,
    (const char *)NameCheck_CardName_rodata_8031DF80,
    (const char *)NameCheck_CardName_rodata_8031DF8C,
    (const char *)NameCheck_CardName_rodata_8031DF98,
    (const char *)NameCheck_CardName_rodata_8031DFA4,
    (const char *)NameCheck_CardName_rodata_8031DFB0,
    (const char *)NameCheck_CardName_rodata_8031DFBC,
    (const char *)NameCheck_CardName_rodata_8031DFC8,
    (const char *)NameCheck_CardName_rodata_8031DFD4,
    (const char *)NameCheck_CardName_rodata_8031DFE0,
    (const char *)NameCheck_CardName_rodata_8031DFEC,
    (const char *)NameCheck_CardName_rodata_8031DFF8,
    (const char *)NameCheck_CardName_rodata_8031E004,
    (const char *)NameCheck_CardName_rodata_8031E010,
    (const char *)NameCheck_CardName_rodata_8031E01C,
    (const char *)NameCheck_CardName_rodata_8031E028,
    (const char *)NameCheck_CardName_rodata_8031E034,
    (const char *)NameCheck_CardName_rodata_8031E040,
    (const char *)NameCheck_CardName_rodata_8031E04C,
    (const char *)NameCheck_CardName_rodata_8031E058,
    (const char *)NameCheck_CardName_rodata_8031E064,
    (const char *)NameCheck_CardName_rodata_8031E070,
    (const char *)NameCheck_CardName_rodata_8031E07C,
    (const char *)NameCheck_CardName_rodata_8031E088,
    (const char *)NameCheck_CardName_rodata_8031E094,
    (const char *)NameCheck_CardName_rodata_8031E0A0,
    (const char *)NameCheck_CardName_rodata_8031E0AC,
    (const char *)NameCheck_CardName_rodata_8031E0B8,
    (const char *)NameCheck_CardName_rodata_8031E0C4,
    (const char *)NameCheck_CardName_rodata_8031E0D0,
    (const char *)NameCheck_CardName_rodata_8031E0DC,
    (const char *)NameCheck_CardName_rodata_8031E0E8,
    (const char *)NameCheck_CardName_rodata_8031E0F4,
    (const char *)NameCheck_CardName_rodata_8031E100,
    (const char *)NameCheck_CardName_rodata_8031E10C,
    (const char *)NameCheck_CardName_rodata_8031E118,
    (const char *)NameCheck_CardName_rodata_8031E124,
    (const char *)NameCheck_CardName_rodata_8031E130,
    (const char *)NameCheck_CardName_rodata_8031E13C,
    (const char *)NameCheck_CardName_rodata_8031E148,
    (const char *)NameCheck_CardName_rodata_8031E154,
    (const char *)NameCheck_CardName_rodata_8031E160,
    (const char *)NameCheck_CardName_rodata_8031E16C,
    (const char *)NameCheck_CardName_rodata_8031E178,
    (const char *)NameCheck_CardName_rodata_8031E184,
    (const char *)NameCheck_CardName_rodata_8031E190,
    (const char *)NameCheck_CardName_rodata_8031E19C,
    (const char *)NameCheck_CardName_rodata_8031E1A8,
    (const char *)NameCheck_CardName_rodata_8031E1B4,
    (const char *)NameCheck_CardName_rodata_8031E1C0,
    (const char *)NameCheck_CardName_rodata_8031E1CC,
    (const char *)NameCheck_CardName_rodata_8031E1D8,
    (const char *)NameCheck_CardName_rodata_8031E1E4,
    (const char *)NameCheck_CardName_rodata_8031E1F0,
    (const char *)NameCheck_CardName_rodata_8031E1FC,
    (const char *)NameCheck_CardName_rodata_8031E208,
    (const char *)NameCheck_CardName_rodata_8031E214,
    (const char *)NameCheck_CardName_rodata_8031E220,
    (const char *)NameCheck_CardName_rodata_8031E22C,
    (const char *)NameCheck_CardName_rodata_8031E238,
    (const char *)NameCheck_CardName_rodata_8031E244,
    (const char *)NameCheck_CardName_rodata_8031E250,
    (const char *)NameCheck_CardName_rodata_8031E25C,
    (const char *)NameCheck_CardName_rodata_8031E268,
    (const char *)NameCheck_CardName_rodata_8031E274,
    (const char *)NameCheck_CardName_rodata_8031E280,
    (const char *)NameCheck_CardName_rodata_8031E28C,
    (const char *)NameCheck_CardName_rodata_8031E298,
    (const char *)NameCheck_CardName_rodata_8031E2A4,
    (const char *)NameCheck_CardName_rodata_8031E2B0,
    (const char *)NameCheck_CardName_rodata_8031E2BC,
    (const char *)NameCheck_CardName_rodata_8031E2C8,
    (const char *)NameCheck_CardName_rodata_8031E2D4,
    (const char *)NameCheck_CardName_rodata_8031E2E0,
    (const char *)NameCheck_CardName_rodata_8031E2EC,
    (const char *)NameCheck_CardName_rodata_8031E2F8,
    (const char *)NameCheck_CardName_rodata_8031E304,
    (const char *)NameCheck_CardName_rodata_8031E310,
    (const char *)NameCheck_CardName_rodata_8031E31C,
    (const char *)NameCheck_CardName_rodata_8031E328,
    (const char *)NameCheck_CardName_rodata_8031E334,
    (const char *)NameCheck_CardName_rodata_8031E340,
    (const char *)NameCheck_CardName_rodata_8031E34C,
    (const char *)NameCheck_CardName_rodata_8031E358,
    (const char *)NameCheck_CardName_rodata_8031E364,
    (const char *)NameCheck_CardName_rodata_8031E370,
    (const char *)NameCheck_CardName_rodata_8031E37C,
    (const char *)NameCheck_CardName_rodata_8031E388,
    (const char *)NameCheck_CardName_rodata_8031E394,
    (const char *)NameCheck_CardName_rodata_8031E3A0,
    (const char *)NameCheck_CardName_rodata_8031E3AC,
    (const char *)NameCheck_CardName_rodata_8031E3B8,
    (const char *)NameCheck_CardName_rodata_8031E3C4,
    (const char *)NameCheck_CardName_rodata_8031E3D0,
    (const char *)NameCheck_CardName_rodata_8031E3DC,
    (const char *)NameCheck_CardName_rodata_8031E3E8,
    (const char *)NameCheck_CardName_rodata_8031E3F4,
    (const char *)NameCheck_CardName_rodata_8031E400,
    (const char *)NameCheck_CardName_rodata_8031E40C,
    (const char *)NameCheck_CardName_rodata_8031E418,
    (const char *)NameCheck_CardName_rodata_8031E424,
    (const char *)NameCheck_CardName_rodata_8031E430,
    (const char *)NameCheck_CardName_rodata_8031E43C,
    (const char *)NameCheck_CardName_rodata_8031E448,
    (const char *)NameCheck_CardName_rodata_8031E454,
    (const char *)NameCheck_CardName_rodata_8031E460,
    (const char *)NameCheck_CardName_rodata_8031E46C,
    (const char *)NameCheck_CardName_rodata_8031E478,
    (const char *)NameCheck_CardName_rodata_8031E484,
    (const char *)NameCheck_CardName_rodata_8031E490,
    (const char *)NameCheck_CardName_rodata_8031E49C,
    (const char *)NameCheck_CardName_rodata_8031E4A8,
    (const char *)NameCheck_CardName_rodata_8031E4B4,
    (const char *)NameCheck_CardName_rodata_8031E4C0,
    (const char *)NameCheck_CardName_rodata_8031E4CC,
    (const char *)NameCheck_CardName_rodata_8031E4D8,
    (const char *)NameCheck_CardName_rodata_8031E4E4,
    (const char *)NameCheck_CardName_rodata_8031E4F0,
    (const char *)NameCheck_CardName_rodata_8031E4FC,
    (const char *)NameCheck_CardName_rodata_8031E508,
    (const char *)NameCheck_CardName_rodata_8031E514,
    (const char *)NameCheck_CardName_rodata_8031E520,
    (const char *)NameCheck_CardName_rodata_8031E52C,
    (const char *)NameCheck_CardName_rodata_8031E538,
    (const char *)NameCheck_CardName_rodata_8031E544,
    (const char *)NameCheck_CardName_rodata_8031E550,
    (const char *)NameCheck_CardName_rodata_8031E55C,
    (const char *)NameCheck_CardName_rodata_8031E568,
    (const char *)NameCheck_CardName_rodata_8031E574,
    (const char *)NameCheck_CardName_rodata_8031E580,
    (const char *)lbl_806D3C8C,
    (const char *)lbl_806D3C94,
    (const char *)lbl_806D3C9C,
    (const char *)lbl_806D3CA4,
    (const char *)lbl_806D3CAC,
    (const char *)lbl_806D3CB4,
    (const char *)lbl_806D3CBC,
    (const char *)lbl_806D3CC4,
    (const char *)lbl_806D3CCC,
    (const char *)lbl_806D3CD4,
    (const char *)lbl_806D3CDC,
    (const char *)lbl_806D3CE4,
    (const char *)lbl_806D3CEC,
    (const char *)lbl_806D3CF4,
    (const char *)lbl_806D3CFC,
    (const char *)lbl_806D3D04,
    (const char *)lbl_806D3D0C,
    (const char *)lbl_806D3D14,
    (const char *)lbl_806D3D1C,
    (const char *)lbl_806D3D24,
    (const char *)lbl_806D3D2C,
    (const char *)lbl_806D3D34,
    (const char *)lbl_806D3D3C,
    (const char *)lbl_806D3D44,
    (const char *)lbl_806D3D4C,
    (const char *)lbl_806D3D54,
    (const char *)lbl_806D3D5C,
    (const char *)lbl_806D3D64,
    (const char *)lbl_806D3D6C,
    (const char *)lbl_806D3D74,
    (const char *)lbl_806D3D7C,
    (const char *)lbl_806D3D84,
    (const char *)lbl_806D3D8C,
    (const char *)lbl_806D3D94,
    (const char *)lbl_806D3D9C,
    (const char *)lbl_806D3DA4,
    (const char *)lbl_806D3DAC,
    (const char *)lbl_806D3DB4,
    (const char *)lbl_806D3DBC,
    (const char *)lbl_806D3DC4,
    (const char *)lbl_806D3DCC,
    (const char *)lbl_806D3DD4,
    (const char *)lbl_806D3DDC,
    (const char *)lbl_806D3DE4,
    (const char *)lbl_806D3DEC,
    (const char *)lbl_806D3DF4,
    (const char *)lbl_806D3DFC,
    (const char *)lbl_806D3E04,
    (const char *)lbl_806D3E0C,
    (const char *)lbl_806D3E14,
    (const char *)lbl_806D3E1C,
    (const char *)lbl_806D3E24,
    (const char *)lbl_806D3E2C,
    (const char *)lbl_806D3E34,
    (const char *)lbl_806D3E3C,
    (const char *)lbl_806D3E44,
    (const char *)lbl_806D3E4C,
    (const char *)lbl_806D3E54,
    (const char *)lbl_806D3E5C,
    (const char *)lbl_806D3E64,
    (const char *)lbl_806D3E6C,
    (const char *)lbl_806D3E74,
    (const char *)lbl_806D3E7C,
    (const char *)lbl_806D3E84,
    (const char *)lbl_806D3E8C,
    (const char *)lbl_806D3E94,
    (const char *)lbl_806D3E9C,
    (const char *)lbl_806D3EA4,
    (const char *)lbl_806D3EAC,
    (const char *)lbl_806D3EB4,
    (const char *)lbl_806D3EBC,
    (const char *)lbl_806D3EC4,
    (const char *)lbl_806D3ECC,
    (const char *)lbl_806D3ED4,
    (const char *)lbl_806D3EDC,
    (const char *)lbl_806D3EE4,
    (const char *)lbl_806D3EEC,
    (const char *)lbl_806D3EF4,
    (const char *)lbl_806D3EFC,
    (const char *)lbl_806D3F04,
    (const char *)lbl_806D3F0C,
    (const char *)lbl_806D3F14,
    (const char *)lbl_806D3F1C,
    (const char *)lbl_806D3F24,
    (const char *)lbl_806D3F2C,
    (const char *)lbl_806D3F34,
    (const char *)lbl_806D3F3C,
    (const char *)lbl_806D3F44,
    (const char *)lbl_806D3F4C,
    (const char *)lbl_806D3F54,
    (const char *)lbl_806D3F5C,
    (const char *)lbl_806D3F64,
    (const char *)lbl_806D3F6C,
    (const char *)lbl_806D3F74,
    (const char *)lbl_806D3F7C,
    (const char *)lbl_806D3F84,
    (const char *)lbl_806D3F8C,
    (const char *)lbl_806D3F94,
    (const char *)lbl_806D3F9C,
    (const char *)lbl_806D3FA4,
    (const char *)lbl_806D3FAC,
    (const char *)lbl_806D3FB4,
    (const char *)lbl_806D3FBC,
    (const char *)lbl_806D3FC4,
    (const char *)lbl_806D3FCC,
    (const char *)lbl_806D3FD4,
    (const char *)lbl_806D3FDC,
    (const char *)lbl_806D3FE4,
    (const char *)lbl_806D3FEC,
    (const char *)lbl_806D3FF4,
    (const char *)lbl_806D3FFC,
    (const char *)lbl_806D4004,
    (const char *)lbl_806D400C,
    (const char *)lbl_806D4014,
    (const char *)lbl_806D401C,
    (const char *)lbl_806D4024,
    (const char *)lbl_806D402C,
    (const char *)lbl_806D4034,
    (const char *)lbl_806D403C,
    (const char *)lbl_806D4044,
    (const char *)lbl_806D404C,
    (const char *)lbl_806D4054,
    (const char *)lbl_806D405C,
    (const char *)lbl_806D4064,
    (const char *)lbl_806D406C,
    (const char *)lbl_806D4074,
    (const char *)lbl_806D407C,
    (const char *)lbl_806D4084,
    (const char *)lbl_806D408C,
    (const char *)lbl_806D4094,
    (const char *)lbl_806D409C,
    (const char *)lbl_806D40A4,
    (const char *)lbl_806D40AC,
    (const char *)lbl_806D40B4,
    (const char *)lbl_806D40BC,
    (const char *)lbl_806D40C4,
    (const char *)lbl_806D40CC,
    (const char *)lbl_806D40D4,
    (const char *)lbl_806D40DC,
    (const char *)lbl_806D40E4,
    (const char *)lbl_806D40EC,
    (const char *)lbl_806D40F4,
    (const char *)lbl_806D40FC,
    (const char *)lbl_806D4104,
    (const char *)lbl_806D410C,
    (const char *)lbl_806D4114,
    (const char *)lbl_806D411C,
    (const char *)lbl_806D4124,
    (const char *)lbl_806D412C,
    (const char *)lbl_806D4134,
    (const char *)lbl_806D413C,
    (const char *)lbl_806D4144,
    (const char *)lbl_806D414C,
    (const char *)lbl_806D4154,
    (const char *)lbl_806D415C,
    (const char *)lbl_806D4164,
    (const char *)lbl_806D416C,
    (const char *)lbl_806D4174,
    (const char *)lbl_806D417C,
    (const char *)lbl_806D4184,
    (const char *)lbl_806D418C,
    (const char *)lbl_806D4194,
    (const char *)lbl_806D419C,
    (const char *)lbl_806D41A4,
    (const char *)lbl_806D41AC,
    (const char *)lbl_806D41B4,
    (const char *)lbl_806D41BC,
    (const char *)lbl_806D41C4,
    (const char *)lbl_806D41CC,
    (const char *)lbl_806D41D4,
    (const char *)lbl_806D41DC,
    (const char *)lbl_806D41E4,
    (const char *)lbl_806D41EC,
    (const char *)lbl_806D41F4,
    (const char *)lbl_806D41FC,
    (const char *)lbl_806D4204,
    (const char *)lbl_806D420C,
    (const char *)lbl_806D4214,
    (const char *)lbl_806D421C,
    (const char *)lbl_806D4224,
    (const char *)lbl_806D422C,
    (const char *)lbl_806D4234,
    (const char *)lbl_806D423C,
    (const char *)lbl_806D4244,
    (const char *)lbl_806D424C,
    (const char *)lbl_806D4254,
    (const char *)lbl_806D425C,
    (const char *)lbl_806D4264,
    (const char *)lbl_806D426C,
    (const char *)lbl_806D4274,
    (const char *)lbl_806D427C,
    (const char *)lbl_806D4284,
    (const char *)lbl_806D428C,
    (const char *)lbl_806D4294,
    (const char *)lbl_806D429C,
    (const char *)lbl_806D42A4,
    (const char *)lbl_806D42AC,
    (const char *)lbl_806D42B4,
    (const char *)lbl_806D42BC,
    (const char *)lbl_806D42C4,
    (const char *)lbl_806D42CC,
    (const char *)lbl_806D42D4,
    (const char *)lbl_806D42DC,
    (const char *)lbl_806D42E4,
    (const char *)lbl_806D42EC,
    (const char *)NameCheck_CardName_rodata_8031E58C,
    (const char *)NameCheck_CardName_rodata_8031E598,
    (const char *)NameCheck_CardName_rodata_8031E5A4,
    (const char *)NameCheck_CardName_rodata_8031E5B0,
    (const char *)NameCheck_CardName_rodata_8031E5BC,
    (const char *)NameCheck_CardName_rodata_8031E5C8,
    (const char *)NameCheck_CardName_rodata_8031E5D4,
    (const char *)NameCheck_CardName_rodata_8031E5E0,
    (const char *)NameCheck_CardName_rodata_8031E5EC,
    (const char *)NameCheck_CardName_rodata_8031E5F8,
    (const char *)NameCheck_CardName_rodata_8031E604,
    (const char *)NameCheck_CardName_rodata_8031E610,
    (const char *)NameCheck_CardName_rodata_8031E61C,
    (const char *)NameCheck_CardName_rodata_8031E628,
    (const char *)NameCheck_CardName_rodata_8031E634,
    (const char *)NameCheck_CardName_rodata_8031E640,
    (const char *)NameCheck_CardName_rodata_8031E64C,
    (const char *)NameCheck_CardName_rodata_8031E658,
    (const char *)NameCheck_CardName_rodata_8031E664,
    (const char *)NameCheck_CardName_rodata_8031E670,
    (const char *)NameCheck_CardName_rodata_8031E67C,
    (const char *)NameCheck_CardName_rodata_8031E67C,
    (const char *)NameCheck_CardName_rodata_8031E688,
    (const char *)NameCheck_CardName_rodata_8031E694,
    (const char *)NameCheck_CardName_rodata_8031E6A0,
    (const char *)NameCheck_CardName_rodata_8031E6AC,
    (const char *)NameCheck_CardName_rodata_8031E6B8,
    (const char *)NameCheck_CardName_rodata_8031E6C4,
    (const char *)NameCheck_CardName_rodata_8031E6D0,
    (const char *)NameCheck_CardName_rodata_8031E6DC,
    (const char *)NameCheck_CardName_rodata_8031E6E8,
    (const char *)NameCheck_CardName_rodata_8031E6F4,
    (const char *)NameCheck_CardName_rodata_8031E700,
    (const char *)NameCheck_CardName_rodata_8031E70C,
    (const char *)NameCheck_CardName_rodata_8031E718,
    (const char *)NameCheck_CardName_rodata_8031E718,
    (const char *)NameCheck_CardName_rodata_8031E724,
    (const char *)NameCheck_CardName_rodata_8031E724,
    (const char *)NameCheck_CardName_rodata_8031E730,
    (const char *)NameCheck_CardName_rodata_8031E73C,
    (const char *)NameCheck_CardName_rodata_8031E748,
    (const char *)NameCheck_CardName_rodata_8031E754,
    (const char *)NameCheck_CardName_rodata_8031E760,
    (const char *)NameCheck_CardName_rodata_8031E76C,
    (const char *)NameCheck_CardName_rodata_8031E778,
    (const char *)NameCheck_CardName_rodata_8031E784,
    (const char *)NameCheck_CardName_rodata_8031E790,
    (const char *)NameCheck_CardName_rodata_8031E79C,
    (const char *)NameCheck_CardName_rodata_8031E7A8,
    (const char *)NameCheck_CardName_rodata_8031E7B4,
    (const char *)NameCheck_CardName_rodata_8031E7C0,
    (const char *)NameCheck_CardName_rodata_8031E7CC,
    (const char *)NameCheck_CardName_rodata_8031E7D8,
    (const char *)NameCheck_CardName_rodata_8031E7E4,
    (const char *)NameCheck_CardName_rodata_8031E7F0,
    (const char *)NameCheck_CardName_rodata_8031E7FC,
    (const char *)NameCheck_CardName_rodata_8031E808,
    (const char *)NameCheck_CardName_rodata_8031E814,
    (const char *)NameCheck_CardName_rodata_8031E820,
    (const char *)NameCheck_CardName_rodata_8031E82C,
    (const char *)NameCheck_CardName_rodata_8031E838,
    (const char *)NameCheck_CardName_rodata_8031E844,
    (const char *)NameCheck_CardName_rodata_8031E850,
    (const char *)NameCheck_CardName_rodata_8031E85C,
    (const char *)NameCheck_CardName_rodata_8031E868,
    (const char *)NameCheck_CardName_rodata_8031E874,
    (const char *)NameCheck_CardName_rodata_8031E880,
    (const char *)NameCheck_CardName_rodata_8031E88C,
    (const char *)NameCheck_CardName_rodata_8031E898,
    (const char *)NameCheck_CardName_rodata_8031E8A4,
    (const char *)NameCheck_CardName_rodata_8031E8B0,
    (const char *)NameCheck_CardName_rodata_8031E8BC,
    (const char *)NameCheck_CardName_rodata_8031E8C8,
    (const char *)NameCheck_CardName_rodata_8031E8D4,
    (const char *)NameCheck_CardName_rodata_8031E8E0,
    (const char *)NameCheck_CardName_rodata_8031E8EC,
    (const char *)NameCheck_CardName_rodata_8031E8F8,
    (const char *)NameCheck_CardName_rodata_8031E904,
    (const char *)NameCheck_CardName_rodata_8031E910,
    (const char *)NameCheck_CardName_rodata_8031E91C,
    (const char *)NameCheck_CardName_rodata_8031E928,
    (const char *)NameCheck_CardName_rodata_8031E934,
    (const char *)NameCheck_CardName_rodata_8031E940,
    (const char *)NameCheck_CardName_rodata_8031E94C,
    (const char *)NameCheck_CardName_rodata_8031E958,
    (const char *)NameCheck_CardName_rodata_8031E964,
    (const char *)NameCheck_CardName_rodata_8031E970,
    (const char *)NameCheck_CardName_rodata_8031E97C,
    (const char *)NameCheck_CardName_rodata_8031E988,
    (const char *)NameCheck_CardName_rodata_8031E994,
    (const char *)NameCheck_CardName_rodata_8031E9A0,
    (const char *)NameCheck_CardName_rodata_8031E9AC,
    (const char *)NameCheck_CardName_rodata_8031E9B8,
    (const char *)NameCheck_CardName_rodata_8031E9C4,
    (const char *)NameCheck_CardName_rodata_8031E9D0,
    (const char *)NameCheck_CardName_rodata_8031E9DC,
    (const char *)NameCheck_CardName_rodata_8031E9E8,
    (const char *)NameCheck_CardName_rodata_8031E9F4,
    (const char *)NameCheck_CardName_rodata_8031EA00,
    (const char *)NameCheck_CardName_rodata_8031EA0C,
    (const char *)NameCheck_CardName_rodata_8031EA18,
    (const char *)NameCheck_CardName_rodata_8031EA24,
    (const char *)NameCheck_CardName_rodata_8031EA30,
    (const char *)NameCheck_CardName_rodata_8031EA3C,
    (const char *)NameCheck_CardName_rodata_8031EA48,
    (const char *)NameCheck_CardName_rodata_8031EA54,
    (const char *)NameCheck_CardName_rodata_8031EA60,
    (const char *)NameCheck_CardName_rodata_8031EA6C,
    (const char *)NameCheck_CardName_rodata_8031EA78,
    (const char *)NameCheck_CardName_rodata_8031EA84,
    (const char *)NameCheck_CardName_rodata_8031EA90,
    (const char *)NameCheck_CardName_rodata_8031EA9C,
    (const char *)NameCheck_CardName_rodata_8031EAA8,
    (const char *)NameCheck_CardName_rodata_8031EAB4,
    (const char *)NameCheck_CardName_rodata_8031EAC0,
    (const char *)NameCheck_CardName_rodata_8031EACC,
    (const char *)NameCheck_CardName_rodata_8031EAD8,
    (const char *)NameCheck_CardName_rodata_8031EAE4,
    (const char *)NameCheck_CardName_rodata_8031EAF0,
    (const char *)NameCheck_CardName_rodata_8031EAFC,
    (const char *)NameCheck_CardName_rodata_8031EB08,
    (const char *)NameCheck_CardName_rodata_8031EB14,
    (const char *)NameCheck_CardName_rodata_8031EB20,
    (const char *)NameCheck_CardName_rodata_8031EB2C,
    (const char *)NameCheck_CardName_rodata_8031EB38,
    (const char *)NameCheck_CardName_rodata_8031EB44,
    (const char *)NameCheck_CardName_rodata_8031EB50,
    (const char *)NameCheck_CardName_rodata_8031EB5C,
    (const char *)NameCheck_CardName_rodata_8031EB68,
    (const char *)NameCheck_CardName_rodata_8031EB74,
    (const char *)NameCheck_CardName_rodata_8031EB80,
    (const char *)NameCheck_CardName_rodata_8031EB8C,
    (const char *)NameCheck_CardName_rodata_8031EB98,
    (const char *)NameCheck_CardName_rodata_8031EBA4,
    (const char *)NameCheck_CardName_rodata_8031EBB0,
    (const char *)NameCheck_CardName_rodata_8031EBBC,
    (const char *)NameCheck_CardName_rodata_8031EBC8,
    (const char *)NameCheck_CardName_rodata_8031EBD4,
    (const char *)NameCheck_CardName_rodata_8031EBE0,
    (const char *)NameCheck_CardName_rodata_8031EBEC,
    (const char *)NameCheck_CardName_rodata_8031EBF8,
    (const char *)NameCheck_CardName_rodata_8031EC04,
    (const char *)NameCheck_CardName_rodata_8031EC10,
    (const char *)NameCheck_CardName_rodata_8031EC1C,
    (const char *)NameCheck_CardName_rodata_8031EC28,
    (const char *)NameCheck_CardName_rodata_8031EC34,
    (const char *)NameCheck_CardName_rodata_8031EC40,
    (const char *)NameCheck_CardName_rodata_8031EC4C,
    (const char *)NameCheck_CardName_rodata_8031EC58,
    (const char *)NameCheck_CardName_rodata_8031EC64,
    (const char *)NameCheck_CardName_rodata_8031EC70,
    (const char *)NameCheck_CardName_rodata_8031EC7C,
    (const char *)NameCheck_CardName_rodata_8031EC88,
    (const char *)NameCheck_CardName_rodata_8031EC94,
    (const char *)NameCheck_CardName_rodata_8031ECA0,
    (const char *)NameCheck_CardName_rodata_8031ECAC,
    (const char *)NameCheck_CardName_rodata_8031ECB8,
    (const char *)NameCheck_CardName_rodata_8031ECC4,
    (const char *)NameCheck_CardName_rodata_8031ECD0,
    (const char *)NameCheck_CardName_rodata_8031ECDC,
    (const char *)NameCheck_CardName_rodata_8031ECE8,
    (const char *)NameCheck_CardName_rodata_8031ECF4,
    (const char *)NameCheck_CardName_rodata_8031ED00,
    (const char *)NameCheck_CardName_rodata_8031ED0C,
    (const char *)NameCheck_CardName_rodata_8031ED18,
    (const char *)NameCheck_CardName_rodata_8031ED24,
    (const char *)NameCheck_CardName_rodata_8031ED30,
    (const char *)NameCheck_CardName_rodata_8031ED3C,
    (const char *)NameCheck_CardName_rodata_8031ED48,
    (const char *)NameCheck_CardName_rodata_8031ED54,
    (const char *)NameCheck_CardName_rodata_8031ED60,
    (const char *)NameCheck_CardName_rodata_8031ED6C,
    (const char *)NameCheck_CardName_rodata_8031ED78,
    (const char *)NameCheck_CardName_rodata_8031ED84,
    (const char *)NameCheck_CardName_rodata_8031ED90,
    (const char *)NameCheck_CardName_rodata_8031ED9C,
    (const char *)NameCheck_CardName_rodata_8031EDA8,
    (const char *)NameCheck_CardName_rodata_8031EDB4,
    (const char *)NameCheck_CardName_rodata_8031EDC0,
    (const char *)NameCheck_CardName_rodata_8031EDCC,
    (const char *)NameCheck_CardName_rodata_8031EDD8,
    (const char *)NameCheck_CardName_rodata_8031EDE4,
    (const char *)NameCheck_CardName_rodata_8031EDF0,
    (const char *)NameCheck_CardName_rodata_8031EDFC,
    (const char *)NameCheck_CardName_rodata_8031EE08,
    (const char *)NameCheck_CardName_rodata_8031EE14,
    (const char *)NameCheck_CardName_rodata_8031EE20,
    (const char *)NameCheck_CardName_rodata_8031EE2C,
    (const char *)NameCheck_CardName_rodata_8031EE38,
    (const char *)NameCheck_CardName_rodata_8031EE44,
    (const char *)NameCheck_CardName_rodata_8031EE50,
    (const char *)NameCheck_CardName_rodata_8031EE5C,
    (const char *)NameCheck_CardName_rodata_8031EE68,
    (const char *)NameCheck_CardName_rodata_8031EE74,
    (const char *)NameCheck_CardName_rodata_8031EE80,
    (const char *)NameCheck_CardName_rodata_8031EE8C,
    (const char *)NameCheck_CardName_rodata_8031EE98,
    (const char *)NameCheck_CardName_rodata_8031EEA4,
    (const char *)lbl_806D42F4,
    (const char *)lbl_806D42FC,
    (const char *)lbl_806D4304,
    (const char *)lbl_806D430C,
    (const char *)lbl_806D4314,
    (const char *)lbl_806D431C,
    (const char *)lbl_806D4324,
    (const char *)lbl_806D432C,
    (const char *)lbl_806D4334,
    (const char *)lbl_806D433C,
    (const char *)lbl_806D4344,
    (const char *)lbl_806D434C,
    (const char *)lbl_806D4354,
    (const char *)lbl_806D435C,
    (const char *)lbl_806D4364,
    (const char *)lbl_806D436C,
    (const char *)lbl_806D4374,
    (const char *)lbl_806D437C,
    (const char *)lbl_806D4384,
    (const char *)lbl_806D438C,
    (const char *)lbl_806D4394,
    (const char *)lbl_806D439C,
    (const char *)lbl_806D43A4,
    (const char *)lbl_806D43AC,
    (const char *)lbl_806D43B4,
    (const char *)lbl_806D43BC,
    (const char *)lbl_806D43C4,
    (const char *)lbl_806D43CC,
    (const char *)lbl_806D43D4,
    (const char *)lbl_806D43DC,
    (const char *)lbl_806D43E4,
    (const char *)lbl_806D43EC,
    (const char *)lbl_806D43F4,
    (const char *)lbl_806D43FC,
    (const char *)lbl_806D4404,
    (const char *)lbl_806D440C,
    (const char *)lbl_806D4414,
    (const char *)lbl_806D441C,
    (const char *)lbl_806D4424,
    (const char *)lbl_806D442C,
    (const char *)lbl_806D4434,
    (const char *)lbl_806D443C,
    (const char *)lbl_806D4444,
    (const char *)lbl_806D444C,
    (const char *)lbl_806D4454,
    (const char *)lbl_806D445C,
    (const char *)lbl_806D4464,
    (const char *)lbl_806D446C,
    (const char *)lbl_806D4474,
    (const char *)lbl_806D447C,
    (const char *)lbl_806D4484,
    (const char *)lbl_806D448C,
    (const char *)lbl_806D4494,
    (const char *)lbl_806D449C,
    (const char *)lbl_806D44A4,
    (const char *)lbl_806D44AC,
    (const char *)lbl_806D44B4,
    (const char *)lbl_806D44BC,
    (const char *)lbl_806D44C4,
    (const char *)lbl_806D44CC,
    (const char *)lbl_806D44D4,
    (const char *)NameCheck_CardName_rodata_8031EEB0,
    (const char *)NameCheck_CardName_rodata_8031EEBC,
    (const char *)NameCheck_CardName_rodata_8031EEC8,
    (const char *)NameCheck_CardName_rodata_8031EED4,
    (const char *)NameCheck_CardName_rodata_8031EEE0,
    (const char *)NameCheck_CardName_rodata_8031EEEC,
    (const char *)NameCheck_CardName_rodata_8031EEF8,
    (const char *)NameCheck_CardName_rodata_8031EF04,
    (const char *)NameCheck_CardName_rodata_8031EF10,
    (const char *)NameCheck_CardName_rodata_8031EF1C,
    (const char *)NameCheck_CardName_rodata_8031EF28,
    (const char *)NameCheck_CardName_rodata_8031EF34,
    (const char *)NameCheck_CardName_rodata_8031EF40,
    (const char *)NameCheck_CardName_rodata_8031EF4C,
    (const char *)NameCheck_CardName_rodata_8031EF58,
    (const char *)NameCheck_CardName_rodata_8031EF64,
    (const char *)NameCheck_CardName_rodata_8031EF70,
    (const char *)NameCheck_CardName_rodata_8031EF7C,
    (const char *)NameCheck_CardName_rodata_8031EF88,
    (const char *)NameCheck_CardName_rodata_8031EF94,
    (const char *)NameCheck_CardName_rodata_8031EFA0,
    (const char *)NameCheck_CardName_rodata_8031EFAC,
    (const char *)NameCheck_CardName_rodata_8031EFB8,
    (const char *)NameCheck_CardName_rodata_8031EFC4,
    (const char *)NameCheck_CardName_rodata_8031EFD0,
    (const char *)NameCheck_CardName_rodata_8031EFDC,
    (const char *)NameCheck_CardName_rodata_8031EFE8,
    (const char *)NameCheck_CardName_rodata_8031EFF4,
    (const char *)NameCheck_CardName_rodata_8031F000,
    (const char *)NameCheck_CardName_rodata_8031F00C,
    (const char *)NameCheck_CardName_rodata_8031F018,
    (const char *)NameCheck_CardName_rodata_8031F024,
    (const char *)NameCheck_CardName_rodata_8031F030,
    (const char *)NameCheck_CardName_rodata_8031F03C,
    (const char *)NameCheck_CardName_rodata_8031F048,
    (const char *)NameCheck_CardName_rodata_8031F054,
    (const char *)NameCheck_CardName_rodata_8031F060,
    (const char *)NameCheck_CardName_rodata_8031F06C,
    (const char *)NameCheck_CardName_rodata_8031F078,
    (const char *)NameCheck_CardName_rodata_8031F084,
    (const char *)NameCheck_CardName_rodata_8031F090,
    (const char *)NameCheck_CardName_rodata_8031F09C,
    (const char *)NameCheck_CardName_rodata_8031F0A8,
    (const char *)NameCheck_CardName_rodata_8031F0B4,
    (const char *)NameCheck_CardName_rodata_8031F0C0,
    (const char *)NameCheck_CardName_rodata_8031F0CC,
    (const char *)NameCheck_CardName_rodata_8031F0D8,
    (const char *)NameCheck_CardName_rodata_8031F0E4,
    (const char *)NameCheck_CardName_rodata_8031F0F0,
    (const char *)NameCheck_CardName_rodata_8031F0FC,
    (const char *)NameCheck_CardName_rodata_8031F108,
    (const char *)NameCheck_CardName_rodata_8031F114,
    (const char *)NameCheck_CardName_rodata_8031F120,
    (const char *)NameCheck_CardName_rodata_8031F12C,
    (const char *)NameCheck_CardName_rodata_8031F138,
    (const char *)NameCheck_CardName_rodata_8031F144,
    (const char *)NameCheck_CardName_rodata_8031F150,
    (const char *)NameCheck_CardName_rodata_8031F15C,
    (const char *)NameCheck_CardName_rodata_8031F168,
    (const char *)NameCheck_CardName_rodata_8031F174,
    (const char *)NameCheck_CardName_rodata_8031F180,
    (const char *)NameCheck_CardName_rodata_8031F18C,
    (const char *)NameCheck_CardName_rodata_8031F198,
    (const char *)NameCheck_CardName_rodata_8031F1A4,
    (const char *)NameCheck_CardName_rodata_8031F1B0,
    (const char *)NameCheck_CardName_rodata_8031F1BC,
    (const char *)NameCheck_CardName_rodata_8031F1C8,
    (const char *)NameCheck_CardName_rodata_8031F1D4,
    (const char *)NameCheck_CardName_rodata_8031F1E0,
    (const char *)NameCheck_CardName_rodata_8031F1EC,
    (const char *)NameCheck_CardName_rodata_8031F1F8,
    (const char *)lbl_806D42F4,
    (const char *)lbl_806D44DC,
    (const char *)lbl_806D44E4,
    (const char *)lbl_806D44EC,
    (const char *)lbl_806D44F4,
    (const char *)lbl_806D44FC,
    (const char *)lbl_806D4504,
    (const char *)lbl_806D450C,
    (const char *)lbl_806D4514,
    (const char *)lbl_806D451C,
    (const char *)lbl_806D4524,
    (const char *)lbl_806D452C,
    (const char *)lbl_806D4534,
    (const char *)lbl_806D453C,
    (const char *)lbl_806D4544,
    (const char *)lbl_806D454C,
    (const char *)lbl_806D4554,
    (const char *)lbl_806D455C,
    (const char *)lbl_806D4564,
    (const char *)lbl_806D456C,
    (const char *)lbl_806D4574,
    (const char *)lbl_806D457C,
    (const char *)lbl_806D4584,
    (const char *)lbl_806D458C,
    (const char *)lbl_806D4594,
    (const char *)lbl_806D459C,
    (const char *)lbl_806D45A4,
    (const char *)lbl_806D45AC,
    (const char *)lbl_806D45B4,
    (const char *)lbl_806D45BC,
    (const char *)lbl_806D45C4,
    (const char *)lbl_806D45CC,
    (const char *)lbl_806D45D4,
    (const char *)lbl_806D45DC,
    (const char *)lbl_806D45E4,
    (const char *)lbl_806D45EC,
    (const char *)lbl_806D45F4,
    (const char *)lbl_806D45FC,
    (const char *)lbl_806D4604,
    (const char *)lbl_806D460C,
    (const char *)lbl_806D4614,
    (const char *)lbl_806D461C,
    (const char *)lbl_806D4624,
    (const char *)lbl_806D462C,
    (const char *)lbl_806D4634,
    (const char *)lbl_806D463C,
    (const char *)lbl_806D4644,
    (const char *)lbl_806D464C,
    (const char *)lbl_806D4654,
    (const char *)lbl_806D465C,
    (const char *)lbl_806D4664,
    (const char *)lbl_806D466C,
    (const char *)lbl_806D4674,
    (const char *)lbl_806D467C,
    (const char *)lbl_806D4684,
    (const char *)lbl_806D468C,
    (const char *)lbl_806D4694,
    (const char *)lbl_806D469C,
    (const char *)lbl_806D46A4,
    (const char *)lbl_806D46AC,
    (const char *)lbl_806D46B4,
    (const char *)NameCheck_CardName_rodata_8031F204,
    (const char *)NameCheck_CardName_rodata_8031F210,
    (const char *)NameCheck_CardName_rodata_8031F21C,
    (const char *)NameCheck_CardName_rodata_8031F228,
    (const char *)NameCheck_CardName_rodata_8031F234,
    (const char *)NameCheck_CardName_rodata_8031F240,
    (const char *)NameCheck_CardName_rodata_8031F24C,
    (const char *)NameCheck_CardName_rodata_8031F258,
    (const char *)NameCheck_CardName_rodata_8031F264,
    (const char *)NameCheck_CardName_rodata_8031F270,
    (const char *)NameCheck_CardName_rodata_8031F27C,
    (const char *)NameCheck_CardName_rodata_8031F288,
    (const char *)NameCheck_CardName_rodata_8031F294,
    (const char *)NameCheck_CardName_rodata_8031F2A0,
    (const char *)NameCheck_CardName_rodata_8031F2AC,
    (const char *)NameCheck_CardName_rodata_8031F2B8,
    (const char *)NameCheck_CardName_rodata_8031F2C4,
    (const char *)NameCheck_CardName_rodata_8031F2D0,
    (const char *)NameCheck_CardName_rodata_8031F2DC,
    (const char *)NameCheck_CardName_rodata_8031F2E8,
    (const char *)NameCheck_CardName_rodata_8031F2F4,
    (const char *)NameCheck_CardName_rodata_8031F300,
    (const char *)NameCheck_CardName_rodata_8031F30C,
    (const char *)NameCheck_CardName_rodata_8031F318,
    (const char *)NameCheck_CardName_rodata_8031F324,
    (const char *)NameCheck_CardName_rodata_8031F330,
    (const char *)NameCheck_CardName_rodata_8031F33C,
    (const char *)NameCheck_CardName_rodata_8031F348,
    (const char *)NameCheck_CardName_rodata_8031F354,
    (const char *)NameCheck_CardName_rodata_8031F360,
    (const char *)NameCheck_CardName_rodata_8031F36C,
    (const char *)NameCheck_CardName_rodata_8031F378,
    (const char *)NameCheck_CardName_rodata_8031F384,
    (const char *)NameCheck_CardName_rodata_8031F390,
    (const char *)NameCheck_CardName_rodata_8031F39C,
    (const char *)NameCheck_CardName_rodata_8031F3A8,
    (const char *)NameCheck_CardName_rodata_8031F3B4,
    (const char *)NameCheck_CardName_rodata_8031F3C0,
    (const char *)NameCheck_CardName_rodata_8031F3CC,
    (const char *)NameCheck_CardName_rodata_8031F3D8,
    (const char *)NameCheck_CardName_rodata_8031F3E4,
    (const char *)NameCheck_CardName_rodata_8031F3F0,
    (const char *)NameCheck_CardName_rodata_8031F3FC,
    (const char *)NameCheck_CardName_rodata_8031F408,
    (const char *)NameCheck_CardName_rodata_8031F414,
    (const char *)NameCheck_CardName_rodata_8031F420,
    (const char *)NameCheck_CardName_rodata_8031F42C,
    (const char *)NameCheck_CardName_rodata_8031F438,
    (const char *)NameCheck_CardName_rodata_8031F444,
    (const char *)NameCheck_CardName_rodata_8031F450,
    (const char *)NameCheck_CardName_rodata_8031F45C,
    (const char *)NameCheck_CardName_rodata_8031F468,
    (const char *)NameCheck_CardName_rodata_8031F474,
    (const char *)NameCheck_CardName_rodata_8031F480,
    (const char *)NameCheck_CardName_rodata_8031F48C,
    (const char *)NameCheck_CardName_rodata_8031F498,
    (const char *)NameCheck_CardName_rodata_8031F4A4,
    (const char *)NameCheck_CardName_rodata_8031F4B0,
    (const char *)NameCheck_CardName_rodata_8031F4BC,
    (const char *)NameCheck_CardName_rodata_8031F4C8,
    (const char *)NameCheck_CardName_rodata_8031F4D4,
    (const char *)NameCheck_CardName_rodata_8031F4E0,
    (const char *)NameCheck_CardName_rodata_8031F4EC,
    (const char *)NameCheck_CardName_rodata_8031F4F8,
    (const char *)NameCheck_CardName_rodata_8031F504,
    (const char *)NameCheck_CardName_rodata_8031F510,
    (const char *)NameCheck_CardName_rodata_8031F51C,
    (const char *)NameCheck_CardName_rodata_8031F528,
    (const char *)NameCheck_CardName_rodata_8031F534,
    (const char *)NameCheck_CardName_rodata_8031F540,
    (const char *)NameCheck_CardName_rodata_8031F54C
};
const unsigned int SetCourseParams_rodata_80320604[6] = { TEXT_WORD('M', 'I', 'D', 'N'), TEXT_WORD('I', 'G', 'H', 'T'), 0x00000000, TEXT_WORD('F', 'R', 'E', 'E'), TEXT_WORD(' ', 'R', 'U', 'N'), 0x00000000 };
#pragma force_active reset
/* --- .rodata 0x8032061C..0x80320960: card-name conversion tables and messages --- */
#pragma force_active on
static const NameCode sLower[26] = { 0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D, 0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A };
static const NameCode sUpper[26] = { 0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C, 0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279 };
static const NameCode sKatakana[82] = { 0x8340, 0x8341, 0x8342, 0x8343, 0x8344, 0x8345, 0x8346, 0x8347, 0x8348, 0x8349, 0x834A, 0x834B, 0x834C, 0x834D, 0x834E, 0x834F, 0x8350, 0x8351, 0x8352, 0x8353, 0x8354, 0x8355, 0x8356, 0x8357, 0x8358, 0x8359, 0x835A, 0x835B, 0x835C, 0x835D, 0x835E, 0x835F, 0x8360, 0x8361, 0x8362, 0x8363, 0x8364, 0x8365, 0x8366, 0x8367, 0x8368, 0x8369, 0x836A, 0x836B, 0x836C, 0x836D, 0x836E, 0x836F, 0x8370, 0x8371, 0x8372, 0x8373, 0x8374, 0x8375, 0x8376, 0x8377, 0x8378, 0x8379, 0x837A, 0x837B, 0x837C, 0x837D, 0x837E, 0x8380, 0x8381, 0x8382, 0x8383, 0x8384, 0x8385, 0x8386, 0x8387, 0x8388, 0x8389, 0x838A, 0x838B, 0x838C, 0x838D, 0x838E, 0x838F, 0x8392, 0x8393, 0x0000 };
static const NameCode sHiragana[82] = { 0x829F, 0x82A0, 0x82A1, 0x82A2, 0x82A3, 0x82A4, 0x82A5, 0x82A6, 0x82A7, 0x82A8, 0x82A9, 0x82AA, 0x82AB, 0x82AC, 0x82AD, 0x82AE, 0x82AF, 0x82B0, 0x82B1, 0x82B2, 0x82B3, 0x82B4, 0x82B5, 0x82B6, 0x82B7, 0x82B8, 0x82B9, 0x82BA, 0x82BB, 0x82BC, 0x82BD, 0x82BE, 0x82BF, 0x82C0, 0x82C1, 0x82C2, 0x82C3, 0x82C4, 0x82C5, 0x82C6, 0x82C7, 0x82C8, 0x82C9, 0x82CA, 0x82CB, 0x82CC, 0x82CD, 0x82CE, 0x82CF, 0x82D0, 0x82D1, 0x82D2, 0x82D3, 0x82D4, 0x82D5, 0x82D6, 0x82D7, 0x82D8, 0x82D9, 0x82DA, 0x82DB, 0x82DC, 0x82DD, 0x82DE, 0x82DF, 0x82E0, 0x82E1, 0x82E2, 0x82E3, 0x82E4, 0x82E5, 0x82E6, 0x82E7, 0x82E8, 0x82E9, 0x82EA, 0x82EB, 0x82EC, 0x82ED, 0x82F0, 0x82F1, 0x0000 };
static const NameCode sSymbols[26] = { 0x8149, 0x8148, 0x8195, 0x8197, 0x8169, 0x816A, 0x8183, 0x8184, 0x814F, 0x817B, 0x817C, 0x817E, 0x8180, 0x8181, 0x815E, 0x815F, 0x8151, 0x8144, 0x8145, 0x8147, 0x8146, 0x8196, 0x819E, 0x815B, 0x8140, 0x0000 };
static const NameCode sDigits[10] = { 0x824F, 0x8250, 0x8251, 0x8252, 0x8253, 0x8254, 0x8255, 0x8256, 0x8257, 0x8258 };
static const NameCharacterSets sCharacterSets[10] = {
    { sHiragana, 81, sKatakana, 81 },
    { sHiragana, 81, 0, 0 },
    { sKatakana, 81, 0, 0 },
    { sUpper, 26, sLower, 26 },
    { sUpper, 26, 0, 0 },
    { sLower, 26, 0, 0 },
    { sDigits, 10, 0, 0 },
    { sHiragana, 81, sSymbols, 24 },
    { sUpper, 26, sSymbols, 24 },
    { sLower, 26, sSymbols, 24 },
};
#pragma force_active reset



extern int strcmp(const void *, const void *);
extern int strncmp(const void *, const void *, unsigned int);
extern void *strstr(const void *, const void *);
extern void *strcpy(void *, const void *);
extern void *strcat(void *, const void *);
extern void *memset(void *, int, unsigned int);
#include "game/types/namecode_str.h"
extern void DebugPrintf(const char *, ...);
/* The bracket pairs and the separators the banned-word scan looks for. */
extern char lbl_806D46E4[];
extern char lbl_806D46E8[];
extern char lbl_806D46EC[];
extern char lbl_806D46F0[];
extern char lbl_806D46F4[];
extern char lbl_806D46F8[];
extern char lbl_806D46FC[];
extern char lbl_806D4700[];
extern char lbl_806D4704[];
extern char lbl_806D4708[];
extern char lbl_806D470C[];
extern char lbl_806D4710[];
extern char lbl_806D4714[];
extern char lbl_806D471C[];
extern char lbl_806D4720[];
extern char lbl_806D4728[];
extern char lbl_806D472C[];
extern char lbl_806D4730[];
extern char lbl_806D4734[];
extern char lbl_806D4738[];
extern char lbl_806D473C[];
NameDelimiterPair NameCheck_ScanBannedWords_data_8040E450[12] = {
    { (char *)lbl_806D46E4, (char *)lbl_806D46E8 },
    { (char *)lbl_806D46EC, (char *)lbl_806D46F0 },
    { (char *)lbl_806D46E8, (char *)lbl_806D46F0 },
    { (char *)lbl_806D46E8, (char *)lbl_806D46F4 },
    { (char *)lbl_806D46F8, (char *)lbl_806D46F0 },
    { (char *)lbl_806D46FC, (char *)lbl_806D4700 },
    { (char *)lbl_806D4704, (char *)lbl_806D4708 },
    { (char *)lbl_806D4700, (char *)lbl_806D4708 },
    { (char *)lbl_806D4700, (char *)lbl_806D470C },
    { (char *)lbl_806D4710, (char *)lbl_806D4708 },
    { (char *)lbl_806D4714, (char *)lbl_806D471C },
    { (char *)lbl_806D4720, (char *)lbl_806D4728 }
};
char *NameCheck_ScanBannedWords_data_8040E4B0[5] = {
    (char *)lbl_806D472C,
    (char *)lbl_806D4730,
    (char *)lbl_806D4734,
    (char *)lbl_806D4738,
    (char *)lbl_806D473C
};

extern const NameCode lbl_806D4740[4];
extern const char lbl_806D4750[4];
extern const NameCode lbl_806D4754[2], lbl_806D4758[4]; /* patterns: NameCode strings */
extern const char lbl_806D4760[8], lbl_806D4768[8], lbl_806D4770[8];
extern const char lbl_806D4778[8], lbl_806D4780[8], lbl_806D4788[8];

static inline NameBool contains(unsigned int c, const NameCode *set, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (c == *set) return 1;
        set++;
    }
    return 0;
}

static inline NameCode *find_code(NameCode *s, const void *t) { return (NameCode *)NAMECODE_STRSTR(s, t); }
static inline NameBool contains_at(const NameCode *p, const NameCode *set, int count)
{
    NameBool found;
    int i;
    const NameCode *q;
    q = set;
    found = 0;
    for (i = 0; i < count; i++) {
        if (*p == *q) { found = 1; break; }
        q++;
    }
    return found;
}

static inline NameBool at_boundary(const NameCode *p, const NameCode *set, int count)
{
    NameBool found = 0;
    int i;
    if (p) {
        for (i = 0; i < count; i++) {
            if (*p == *set) { found = 1; break; }
            set++;
        }
    }
    return found;
}

#pragma inline_max_size(10000)
static inline int extract_one(const NameCode *buf, NameCode *out, int position,
                             const NameCode *set, int count)
{
    int cursor;
    int length = 0;
    for (cursor = position; cursor < 5; cursor++) {
        if (contains(buf[cursor], set, count) == 1) out[length++] = buf[cursor];
        else if (length > 0) break;
    }
    return cursor;
}
static inline int extract_two(const NameCode *buf, NameCode *out, int position,
                             const NameCode *a, int na, const NameCode *b, int nb)
{
    int cursor;
    int length = 0;
    for (cursor = position; cursor < 5; cursor++) {
        if (contains(buf[cursor], a, na) == 1) out[length++] = buf[cursor];
        else if (contains(buf[cursor], b, nb) == 1) out[length++] = buf[cursor];
        else if (length > 0) break;
    }
    return cursor;
}

/* A scan may consume several characters while it walks the table. */
#define COLLECT_RUN(SET, COUNT) \
    for (k = position; k < 5; k++) { \
        found = 0; \
        for (j = 0; j < (COUNT); j++) { \
            if (buf[position] == (SET)[j]) { \
                parts[part][length++] = buf[position++]; \
                found = 1; \
            } \
        } \
        if (!found) { parts[part][length] = 0; break; } \
    }

#define SPLIT_PARTS(WITH_SYMBOLS) \
    for (word = 0; word < 5; word++) memset(parts[word], 0, 10); \
    position = 0; \
    for (part = 0; part < 5; part++) { \
        length = 0; \
        COLLECT_RUN(upper, 26); \
        if (length > 0) continue; \
        COLLECT_RUN(lower, 26); \
        if (length > 0) continue; \
        COLLECT_RUN(katakana, 81); \
        if (length > 0) continue; \
        COLLECT_RUN(hiragana, 81); \
        if (length > 0) continue; \
        COLLECT_RUN(digits, 10); \
        if (length > 0) continue; \
        if (WITH_SYMBOLS) { COLLECT_RUN(symbols, 25); } \
    }

#define CHECK_WORD(WORD) \
    for (word = 0; word < 1067; word++) { \
        if (NAMECODE_STRCMP(sBannedWords[word], (WORD)) == 0) return 1; \
    }

#define PRINT_PARTS() \
    DebugPrintf(lbl_806D4768, parts[0]); \
    DebugPrintf(lbl_806D4770, parts[1]); \
    DebugPrintf(lbl_806D4778, parts[2]); \
    DebugPrintf(lbl_806D4780, parts[3]); \
    DebugPrintf(lbl_806D4788, parts[4])

#define CHECK_WORD_V(W, WORD) \
    for (W = 0; W < 1067; W++) { \
        if (NAMECODE_STRCMP(sBannedWords[W], (WORD)) == 0) return 1; \
    }

#define CHECK_PARTS(WITH_SYMBOLS) { NameBool found; int position, length, part; \
    SPLIT_PARTS(WITH_SYMBOLS); \
    PRINT_PARTS(); \
    for (k = 0; k < 5; k++) { \
        memset(first, 0, 12); \
        NAMECODE_STRCPY(first, parts[k]); \
        DebugPrintf(lbl_806D4750, first); \
        CHECK_WORD(first); \
        for (j = k + 1; j < 5; j++) { \
            NAMECODE_STRCAT(first, parts[j]); \
            DebugPrintf(lbl_806D4750, first); \
            CHECK_WORD(first); \
        } \
    } \
}

#pragma use_lmw_stmw on
NameBool NameCheck_ScanBannedWords(NameCode *name)
{
    NameCode buf[6];
    NameCode first[6], second[6];
    NameCode parts[5][5];
    NameCode single[2];
#define upper sUpper
#define lower sLower
#define katakana sHiragana /* this function's names were swapped: 0x80320728 holds hiragana */
#define hiragana sKatakana
#define digits sDigits
#define symbols sSymbols
    NameCode *open;
    const NameCode *boundary_set;
    NameCode *close, *p, *next;
    int j;
    NameBool found, invalid;
    int word, i, k, part, position, length, count;
    unsigned int group;
    int boundary_count;
    wcscpy(buf, name);
    buf[5] = 0;
    CHECK_WORD(buf);
    for (group = 0; group < 10; group++) {
        for (k = 0; k < 6; k++) { second[k] = 0; first[k] = 0; }
        if (!sCharacterSets[group].second) {
            position = extract_one(buf, first, 0, sCharacterSets[group].first, sCharacterSets[group].first_count);
            extract_one(buf, second, position, sCharacterSets[group].first, sCharacterSets[group].first_count);
        } else {
            position = extract_two(buf, first, 0, sCharacterSets[group].first, sCharacterSets[group].first_count,
                                   sCharacterSets[group].second, sCharacterSets[group].second_count);
            extract_two(buf, first, position, sCharacterSets[group].first, sCharacterSets[group].first_count,
                        sCharacterSets[group].second, sCharacterSets[group].second_count);
        }
        DebugPrintf("nameCheck %2d 1st : %s\n", group, first);
        DebugPrintf("nameCheck %2d 2nd : %s\n", group, second);
        {
            int word;
            for (word = 0; word < 1067; word++) {
                if (NAMECODE_STRCMP(sBannedWords[word], first) == 0) return 1;
                if (NAMECODE_STRCMP(sBannedWords[word], second) == 0) return 1;
            }
        }
    }
    for (group = 0; group < 12; group++) {
        boundary_set = katakana;
        boundary_count = 81;
        if ((int)group >= 11) { boundary_set = lower; boundary_count = 26; }
        else if ((int)group >= 10) { boundary_set = upper; boundary_count = 26; }
        else if ((int)group >= 5) { boundary_set = hiragana; boundary_count = 81; }
        next = find_code(buf, NameCheck_ScanBannedWords_data_8040E450[group].open);
        open = next;
        if (next) {
            while (next) {
                next = find_code(open + 1, NameCheck_ScanBannedWords_data_8040E450[group].open);
                if (next) open = next;
            }
            DebugPrintf("checkHaed\n");
            if (open != buf && contains_at(open - 1, boundary_set, boundary_count) == 1) break;
            DebugPrintf("checkBack\n");
            close = find_code(open, NameCheck_ScanBannedWords_data_8040E450[group].close);
            if (close) {
                /* The original guard tests byte-address + 1, then reads a code unit. */
                if ((char *)close + 1 && contains_at(close + 1, boundary_set, boundary_count) == 1) break;
                DebugPrintf("check[%d] - top:%s end:%s\n", group, open, close);
                invalid = 0;
                for (p = open + 1; *p != *close; p++) {
                    NameBool found;
                    single[0] = *p; single[1] = 0;
                    DebugPrintf(lbl_806D4750, single);
                    found = 0;
                    for (j = 0; j < 25; j++) {
                        if (*p == symbols[j]) { found = 1; break; }
                    }
                    if (!found) { invalid = 1; break; }
                }
                if (invalid == 1) break;
                {
                    NameCode *p; int j;
                    for (p = open + 1; *p != *close; p++) {
                        for (j = 0; (unsigned int)j < 5; j++) {
                            if (NAMECODE_STRNCMP(p, NameCheck_ScanBannedWords_data_8040E4B0[j], 2) == 0) return 1;
                        }
                    }
                }
                break;
            }
        }
    }
    open = (NameCode *)NAMECODE_STRSTR(buf, lbl_806D4754);
    if (open) {
        NameCode *p; int count; NameBool prefix_found; const NameCode *q; NameBool found; int j; const NameCode *set; int bcount;
        count = 0; prefix_found = 0;
        for (p = buf; *p != *open; p++) {
            for (j = 0; j < 3; j++) {
                if (*p == lbl_806D4740[j]) { count++; break; }
            }
            prefix_found = 0;
            for (j = 0; j < 25; j++) {
                if (*p == symbols[j]) { prefix_found = 1; break; }
            }
            if (!prefix_found) count = 0;
        }
        if (count >= 2) {
            for (j = 0; j < 26; j++) {
                if (*open == upper[j]) { prefix_found = 1; break; }
                if (prefix_found == 1) break;
            }
            set = upper; bcount = 26;
            if (prefix_found == 1) { set = lower; bcount = 26; }
            found = 0;
            if (open + 1) {
                q = set;
                for (i = 0; i < bcount; i++) {
                    if (open[1] == *q) { found = 1; break; }
                    q++;
                }
            }
            if (!found) return 1;
        }
    }
    open = (NameCode *)NAMECODE_STRSTR(buf, lbl_806D4758);
    DebugPrintf(lbl_806D4760, open);
    if (open) {
        NameCode *p; int count; NameBool prefix_found; const NameCode *q; NameBool found; int j; const NameCode *set; int bcount;
        count = 0; prefix_found = 0;
        for (p = buf; *p != *open; p++) {
            for (j = 0; j < 3; j++) {
                if (*p == lbl_806D4740[j]) { count++; break; }
            }
            prefix_found = 0;
            for (j = 0; j < 25; j++) {
                if (*p == symbols[j]) { prefix_found = 1; break; }
            }
            if (!prefix_found) count = 0;
        }
        DebugPrintf("Counter is%d\n", count);
        if (count >= 1) {
            for (j = 0; j < 26; j++) {
                if (*open == upper[j]) { prefix_found = 1; break; }
                if (prefix_found == 1) break;
            }
            set = upper; bcount = 26;
            if (prefix_found == 1) { set = lower; bcount = 26; }
            found = 0;
            if (open + 2) {
                q = set;
                for (i = 0; i < bcount; i++) {
                    if (open[2] == *q) { found = 1; break; }
                    q++;
                }
            }
            if (!found) return 1;
        }
    }
    CHECK_PARTS(1);
    found = 0;
    for (k = 0; k < 5; k++) {
        for (j = 0; j < 81; j++) {
            if (buf[k] == katakana[j]) { found = 1; break; }
        }
        if (found) break;
    }
    for (k = 0; k < 5; k++) {
        for (j = 0; j < 81; j++) {
            if (buf[k] == hiragana[j]) { found = 1; break; }
        }
        if (found) break;
    }
    if (!found) {
        count = 0;
        for (k = 0; k < 5; k++) {
            for (j = 0; j < 26; j++) if (buf[k] == upper[j]) { count++; break; }
        }
        if (count >= 2) found = 1;
    }
    if (!found) {
        count = 0;
        for (k = 0; k < 5; k++) {
            for (j = 0; j < 26; j++) if (buf[k] == lower[j]) { count++; break; }
        }
        if (count >= 2) found = 1;
    }
    if (!found) {
        count = 0;
        for (k = 0; k < 5; k++) {
            for (j = 0; j < 10; j++) if (buf[k] == digits[j]) { count++; break; }
        }
        if (count >= 2) found = 1;
    }
    if (found) {
        for (k = 0; k < 5;) {
            for (j = 0; j < 25; j++) {
                if (buf[k] == symbols[j]) {
                    for (j = k; j < 5; j++) buf[j] = buf[j + 1];
                    break;
                }
            }
            if ((unsigned int)j >= 25) k++;
        }
        CHECK_WORD_V(k, buf);
    }
    CHECK_PARTS(0);
    return 0;
}
#pragma use_lmw_stmw reset
unsigned char NameCheck_CardName(const unsigned short *name)
{
    unsigned short buf[6];
    unsigned short *cursor;
    int leading;
    int i;
    int j;
    if (wcslen(name) > 5) {
        DebugPrintf("checkCardName over name string %d\n", wcslen(name));
        return 0;
    }
    wcscpy(buf, name);
    buf[5] = 0;
    cursor = buf;
    for (leading = 0; leading < 5; leading++) {
        if (buf[leading] != 0x8140) break;
    }
    if (leading > 0) {
        for (i = leading; i < 6; i++) buf[i - leading] = buf[i];
    }
    for (i = 4; i >= 0; i--) {
        if (buf[i] != 0x8140 && buf[i] != 0) break;
        buf[i] = 0;
    }
    if (NameCheck_ScanBannedWords(buf) == 1) return 1;
    /* full-width katakana -> hiragana */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 81; j++) {
            if (cursor[i] == sKatakana[j]) {
                cursor[i] = sHiragana[j];
                break;
            }
        }
    }
    if (NameCheck_ScanBannedWords(buf) == 1) return 1;
    /* full-width lower case -> upper case */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 26; j++) {
            if (*cursor == sLower[j]) {
                *cursor = sUpper[j];
                break;
            }
        }
        cursor++;
    }
    return NameCheck_ScanBannedWords(buf) == 1;
}
C_REGION_END
