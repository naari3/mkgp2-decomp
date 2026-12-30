/* The course screens' id tables: course background images, cup names,
 * round labels, course name sprites and the record cursor's x position. */
#include "game/GameIds.h"
#include "game/CourseUiTables.h"
const short g_courseBgImages[CUP_COUNT][8][2] = {
    {
        { RES_BG_MR_1A, RES_BG_MR_1B }, { RES_BG_MR_2A, RES_BG_MR_2B }, { RES_BG_MR_3A, RES_BG_MR_3B },
        { RES_BG_MR_4A, RES_BG_MR_4B }, { RES_BG_MR_1A, RES_BG_MR_1B }, { RES_BG_MR_5A, RES_BG_MR_5B },
        { RES_BG_MR_6A, RES_BG_MR_6B }, { RES_BG_MR_4A, RES_BG_MR_4B }
    },
    { /* CUP_MR */
        { RES_BG_MR_1A, RES_BG_MR_1B }, { RES_BG_MR_2A, RES_BG_MR_2B }, { RES_BG_MR_3A, RES_BG_MR_3B },
        { RES_BG_MR_4A, RES_BG_MR_4B }, { RES_BG_MR_1A, RES_BG_MR_1B }, { RES_BG_MR_5A, RES_BG_MR_5B },
        { RES_BG_MR_6A, RES_BG_MR_6B }, { RES_BG_MR_4A, RES_BG_MR_4B }
    },
    { /* CUP_DK */
        { RES_BG_DK_1A, RES_BG_DK_1B }, { RES_BG_DK_2A, RES_BG_DK_2B }, { RES_BG_DK_3A, RES_BG_DK_3B },
        { RES_BG_DK_4A, RES_BG_DK_4B }, { RES_BG_DK_3A, RES_BG_DK_3B }, { RES_BG_DK_4A, RES_BG_DK_4B },
        { RES_BG_DK_5A, RES_BG_DK_5B }, { RES_BG_DK_6A, RES_BG_DK_6B }
    },
    { /* CUP_WC */
        { RES_BG_WC_1A, RES_BG_WC_1B }, { RES_BG_WC_2A, RES_BG_WC_2B }, { RES_BG_WC_3A, RES_BG_WC_3B },
        { RES_BG_WC_4A, RES_BG_WC_4B }, { RES_BG_WC_3A, RES_BG_WC_3B }, { RES_BG_WC_4A, RES_BG_WC_4B },
        { RES_BG_WC_5A, RES_BG_WC_5B }, { RES_BG_WC_6A, RES_BG_WC_6B }
    },
    { /* CUP_PC */
        { RES_BG_PC_1A, RES_BG_PC_1B }, { RES_BG_PC_2A, RES_BG_PC_2B }, { RES_BG_PC_3A, RES_BG_PC_3B },
        { RES_BG_PC_4A, RES_BG_PC_4B }, { RES_BG_PC_5A, RES_BG_PC_5B }, { RES_BG_PC_6A, RES_BG_PC_6B },
        { RES_BG_PC_1A, RES_BG_PC_1B }, { RES_BG_PC_2A, RES_BG_PC_2B }
    },
    { /* CUP_KP */
        { RES_BG_KP_1A, RES_BG_KP_1B }, { RES_BG_KP_2A, RES_BG_KP_2B }, { RES_BG_KP_3A, RES_BG_KP_3B },
        { RES_BG_KP_4A, RES_BG_KP_4B }, { RES_BG_KP_3A, RES_BG_KP_3B }, { RES_BG_KP_4A, RES_BG_KP_4B },
        { RES_BG_KP_5A, RES_BG_KP_5B }, { RES_BG_KP_6A, RES_BG_KP_6B }
    },
    { /* CUP_RB */
        { RES_BG_RB_1A, RES_BG_RB_1B }, { RES_BG_RB_2A, RES_BG_RB_2B }, { RES_BG_RB_3A, RES_BG_RB_3B },
        { RES_BG_RB_6A, RES_BG_RB_6B }, { RES_BG_RB_5A, RES_BG_RB_5B }, { RES_BG_RB_4A, RES_BG_RB_4B },
        { RES_BG_RB_7A, RES_BG_RB_7B }, { RES_BG_RB_8A, RES_BG_RB_8B }
    },
    { /* CUP_YI */
        { RES_BG_YI_1A, RES_BG_YI_1B }, { RES_BG_YI_2A, RES_BG_YI_2B }, { RES_BG_YI_3A, RES_BG_YI_3B },
        { RES_BG_YI_2A, RES_BG_YI_2B }, { RES_BG_YI_1A, RES_BG_YI_1B }, { RES_BG_YI_2A, RES_BG_YI_2B },
        { RES_BG_YI_3A, RES_BG_YI_3B }, { RES_BG_YI_2A, RES_BG_YI_2B }
    },
    { /* CUP_DN */
        { RES_BG_DN_1A, RES_BG_DN_1B }, { RES_BG_DN_2A, RES_BG_DN_2B }, { RES_BG_DN_3A, RES_BG_DN_3B },
        { RES_BG_DN_4A, RES_BG_DN_4B }, { RES_BG_DN_1A, RES_BG_DN_1B }, { RES_BG_DN_2A, RES_BG_DN_2B },
        { RES_BG_DN_3A, RES_BG_DN_3B }, { RES_BG_DN_4A, RES_BG_DN_4B }
    },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_MR_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_DK_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_WC_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_PC_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_KP_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_RB_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* CUP_YI_CHALLENGE */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } } /* CUP_DN_CHALLENGE */
};
const short g_cupNameSprites[CUP_COUNT] = {
    RES_CUP_NAME_YI, RES_CUP_NAME_MR, RES_CUP_NAME_DK, RES_CUP_NAME_WC, RES_CUP_NAME_PC, RES_CUP_NAME_KP,
    RES_CUP_NAME_RB, RES_CUP_NAME_YI, RES_CUP_NAME_DN, 0, 0, 0, 0, 0, 0, 0, 0
};
const short g_roundLabelAnimIds[8] = {
    RES_ROUND_DIGIT_1, RES_ROUND_DIGIT_1 + 1, RES_ROUND_DIGIT_1 + 2, RES_ROUND_DIGIT_1 + 3,
    RES_ROUND_DIGIT_1, RES_ROUND_DIGIT_1 + 1, RES_ROUND_DIGIT_1 + 2, RES_ROUND_DIGIT_1 + 3
};
const short g_courseNameSprites[8][2] = {
    { RES_COURSE_NAME_MR_1, RES_COURSE_NAME_MR_2 }, /* CUP_MR */
    { RES_COURSE_NAME_DK_1, RES_COURSE_NAME_DK_2 }, /* CUP_DK */
    { RES_COURSE_NAME_WC_1, RES_COURSE_NAME_WC_2 }, /* CUP_WC */
    { RES_COURSE_NAME_PC_1, RES_COURSE_NAME_PC_2 }, /* CUP_PC */
    { RES_COURSE_NAME_KP_1, RES_COURSE_NAME_KP_2 }, /* CUP_KP */
    { RES_COURSE_NAME_RB_1, RES_COURSE_NAME_RB_2 }, /* CUP_RB */
    { RES_COURSE_NAME_YI_1, RES_COURSE_NAME_YI_2 }, /* CUP_YI */
    { RES_COURSE_NAME_DN_1, RES_COURSE_NAME_DN_2 } /* CUP_DN */
};
const float g_courseRecordCursorX[17] = { 450.0f, 420.0f, 376.0f, 460.0f, 430.0f, 386.0f, 430.0f, 460.0f, 490.0f, 418.0f, 500.0f, 516.0f, 410.0f, 415.0f, 460.0f, 510.0f, 0.0f };

/* The two halves (512 and 128 pixels wide) of the course's background picture
 * (tpl2_BGimg_*_Na/b), which the please-wait and time attack result screens
 * put in place of images RES_BG_MR_5A/5B. */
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

float Course_GetRecordCursorX(int cup, int longRound) { return g_courseRecordCursorX[CourseIndex(cup, longRound)]; }
