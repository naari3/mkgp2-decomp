#ifndef GAME_COURSENAMEANIMS_H
#define GAME_COURSENAMEANIMS_H

#include "game/GameIds.h"

/* The sprites of the course names by cup and round length (short, long). A
 * static table of the header: clCSPartsTARanking and clCSSceneAccoladeTA each
 * have a copy. */
static const short kCourseNameAnims[8][2] = {
    {RES_TAINFO_COURSE_MR_1, RES_TAINFO_COURSE_MR_2}, /* CUP_MR */
    {RES_TAINFO_COURSE_DK_1, RES_TAINFO_COURSE_DK_2}, /* CUP_DK */
    {RES_TAINFO_COURSE_WC_1, RES_TAINFO_COURSE_WC_2}, /* CUP_WC */
    {RES_TAINFO_COURSE_PC_1, RES_TAINFO_COURSE_PC_2}, /* CUP_PC */
    {RES_TAINFO_COURSE_KP_1, RES_TAINFO_COURSE_KP_2}, /* CUP_KP */
    {RES_TAINFO_COURSE_RB_1, RES_TAINFO_COURSE_RB_2}, /* CUP_RB */
    {RES_TAINFO_COURSE_YI_1, RES_TAINFO_COURSE_YI_2}, /* CUP_YI */
    {RES_TAINFO_COURSE_DN_1, RES_TAINFO_COURSE_DN_2} /* CUP_DN */
};

#endif
