/* The course screens' id tables: course background images, cup names,
 * round labels, course name sprites and the record cursor's x position. */
#include "game/CourseUiTables.h"
/* --- owned .rodata 0x8039EA10..0x8039ECC8 (tools/own_data.py) --- */
const short g_courseBgImages[17][8][2] = {
    { { 2708, 2709 }, { 2710, 2711 }, { 2712, 2713 }, { 2714, 2715 }, { 2708, 2709 }, { 2716, 2717 }, { 2718, 2719 }, { 2714, 2715 } },
    { { 2708, 2709 }, { 2710, 2711 }, { 2712, 2713 }, { 2714, 2715 }, { 2708, 2709 }, { 2716, 2717 }, { 2718, 2719 }, { 2714, 2715 } }, /* CUP_MR */
    { { 2680, 2681 }, { 2682, 2683 }, { 2684, 2685 }, { 2686, 2687 }, { 2684, 2685 }, { 2686, 2687 }, { 2688, 2689 }, { 2690, 2691 } }, /* CUP_DK */
    { { 2666, 2667 }, { 2668, 2669 }, { 2670, 2671 }, { 2672, 2673 }, { 2670, 2671 }, { 2672, 2673 }, { 2674, 2675 }, { 2676, 2677 } }, /* CUP_WC */
    { { 2722, 2723 }, { 2724, 2725 }, { 2726, 2727 }, { 2728, 2729 }, { 2730, 2731 }, { 2732, 2733 }, { 2722, 2723 }, { 2724, 2725 } }, /* CUP_PC */
    { { 2694, 2695 }, { 2696, 2697 }, { 2698, 2699 }, { 2700, 2701 }, { 2698, 2699 }, { 2700, 2701 }, { 2702, 2703 }, { 2704, 2705 } }, /* CUP_KP */
    { { 2736, 2737 }, { 2738, 2739 }, { 2740, 2741 }, { 2746, 2747 }, { 2744, 2745 }, { 2742, 2743 }, { 2748, 2749 }, { 2750, 2751 } }, /* CUP_RB */
    { { 2764, 2765 }, { 2766, 2767 }, { 2768, 2769 }, { 2766, 2767 }, { 2764, 2765 }, { 2766, 2767 }, { 2768, 2769 }, { 2766, 2767 } }, /* CUP_YI */
    { { 2754, 2755 }, { 2756, 2757 }, { 2758, 2759 }, { 2760, 2761 }, { 2754, 2755 }, { 2756, 2757 }, { 2758, 2759 }, { 2760, 2761 } }, /* CUP_DN */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_MR_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_DK_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_WC_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_PC_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_KP_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_RB_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_YI_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } } /* CUP_DN_CHALLENGE */
};
const short g_cupNameSprites[18] = { 0x1729, 0x172A, 0x172C, 0x172D, 0x172E, 0x172F, 0x1730, 0x1729, 0x172B, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
const short g_roundLabelAnimIds[8] = { 0x1732, 0x1733, 0x1734, 0x1735, 0x1732, 0x1733, 0x1734, 0x1735 };
const short g_courseNameSprites[8][2] = {
    { 0x16E8, 0x16E7 }, /* CUP_MR */
    { 0x16EB, 0x16EC }, /* CUP_DK */
    { 0x16FD, 0x16FE }, /* CUP_WC */
    { 0x16FF, 0x1700 }, /* CUP_PC */
    { 0x1701, 0x1702 }, /* CUP_KP */
    { 0x1703, 0x1704 }, /* CUP_RB */
    { 0x16E5, 0x16E6 }, /* CUP_YI */
    { 0x16E9, 0x16EA } /* CUP_DN */
};
const float g_courseRecordCursorX[17] = { 450.0f, 420.0f, 376.0f, 460.0f, 430.0f, 386.0f, 430.0f, 460.0f, 490.0f, 418.0f, 500.0f, 516.0f, 410.0f, 415.0f, 460.0f, 510.0f, 0.0f };

/* The two halves (512 and 128 pixels wide) of the course's background picture
 * (tpl2_BGimg_*_Na/b), which the please-wait and time attack result screens
 * put in place of images RES_BGIMG_MH_5A/5B. */
short Course_GetBgImage(int cup, int round, int half) {
    if (half == 0) {
        return g_courseBgImages[cup][round][0];
    }
    return g_courseBgImages[cup][round][1];
}

short Cup_GetNameSprite(int cup) { return g_cupNameSprites[cup]; }

short Round_GetLabelAnimId(int round) { return g_roundLabelAnimIds[round]; }

/* The course name sprite (tpl2_JP_sp_COURSEname01) of the cup's two courses;
 * even rounds and selections are the first, odd ones the second. */
short Course_GetNameSprite(int cup, int round) { return g_courseNameSprites[cup - 1][round % 2]; }

float Course_GetRecordCursorX(int cup, int longRound) { return g_courseRecordCursorX[(cup - 1) * 2 + longRound]; }
