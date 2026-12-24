/* .rodata 0x8032D270..0x8032D370: the class names of DbgMenu.cpp's type
 * records. The unit writes all of them itself except "clHidaka_test99": that
 * class is not in the image (no table, no record, no function), only its
 * name is left between clHidaka_base's and clHidaka_test13's, so a class of
 * that name was defined behind clHidaka_test13 and dropped by the linker.
 * Until it is written the names stay here. */
#include "game/autodata.h"

const char DbgMenu_rodata_8032D270[32] =
    "clHidaka_base" "\0"
    "" "\0"
    "" "\0"
    "clHidaka_test99";
const char lbl_8032D290[] = "clHidaka_test13";
const char lbl_8032D2A0[] = "clHidaka_test12";
const char lbl_8032D2B0[] = "clHidaka_test11";
const char lbl_8032D2C0[] = "clHidaka_test10";
const char lbl_8032D2D0[] = "clHidaka_test09";
const char lbl_8032D2E0[] = "clHidaka_test08";
const char lbl_8032D2F0[] = "clHidaka_test07";
const char lbl_8032D300[] = "clHidaka_test06";
const char lbl_8032D310[] = "clHidaka_test05";
const char lbl_8032D320[] = "clHidaka_test04";
const char lbl_8032D330[] = "clHidaka_test03";
const char lbl_8032D340[] = "clHidaka_test02";
const char lbl_8032D350[] = "clHidaka_test01";
const char lbl_8032D360[] = "clHidaka_test00";
