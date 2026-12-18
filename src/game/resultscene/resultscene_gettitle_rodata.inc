/* Read-only data for the popup and title scenes starting at 0x80368D80. */
extern "C" {
/* Short texts live in .sdata2, still shared through the pool file. */
extern const char lbl_806D8798[], lbl_806D879C[], lbl_806D87A4[], lbl_806D87AC[], lbl_806D87B4[], lbl_806D87BC[];
extern const PopupAnim resultscene_nm1_rodata_80368D80[4] __attribute__((aligned(8))) = {
    {137, 135, 134, 136, 106, 436, 105},
    {141, 139, 138, 140, 108, 437, 107},
    {145, 143, 142, 144, 110, 438, 109},
    {149, 147, 146, 148, 112, 439, 111},
};
extern const PopupInfo g_popupInfoJP[12] = {
    {0, 0x1CFB, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {2, 0x1CFD, "カードを", "入れてください", 1, 0x1D05, "持っていない", lbl_806D8798},
    {2, 0x1CFE, "コインを%d枚", "入れてください", 1, 0x1D05, "作らない", lbl_806D8798},
    {2, 0x1CFE, lbl_806D879C, "入れてください", 1, 0x1D05, "作らない", lbl_806D8798},
    {1, 0x1CFB, lbl_806D87A4, lbl_806D8798, 1, 0x1D05, "作らない", lbl_806D8798},
    {1, 0x1D03, "更新する", lbl_806D8798, 1, 0x1D05, "更新しない", lbl_806D8798},
    {1, 0x1D03, "書きかえる", lbl_806D8798, 1, 0x1D05, "書きかえない", lbl_806D8798},
    {2, 0x1D02, "コンティニュー", lbl_806D87AC, 2, 0x1D05, "コンティニュー", lbl_806D87B4},
    {1, 0x1D02, "対戦する", lbl_806D8798, 1, 0x1D05, "対戦しない", lbl_806D8798},
    {0, 0x1D01, lbl_806D8798, lbl_806D8798, 0, 0x1D07, lbl_806D8798, lbl_806D8798},
    {1, 0x1D03, "書きかえる", lbl_806D8798, 1, 0x1D05, "書きかえない", lbl_806D8798},
    {1, 0x1CFF, "記録する", lbl_806D8798, 1, 0x1D05, "記録しない", lbl_806D8798},
};
extern const PopupInfo g_popupInfoEN[12] = {
    {0, 0x1CFB, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {2, 0x1CFD, lbl_806D87BC, "insert card", 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {2, 0x1CFE, "Please insert", "%d coin(s)", 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {2, 0x1CFE, "Please insert", "%d coin(s)", 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {0, 0x1CFB, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {0, 0x1D03, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {0, 0x1D03, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {0, 0x1D02, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {0, 0x1D02, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {0, 0x1D01, lbl_806D8798, lbl_806D8798, 0, 0x1D07, lbl_806D8798, lbl_806D8798},
    {0, 0x1D03, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
    {0, 0x1CFF, lbl_806D8798, lbl_806D8798, 0, 0x1D05, lbl_806D8798, lbl_806D8798},
};
}
