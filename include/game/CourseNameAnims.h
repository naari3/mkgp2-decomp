#ifndef GAME_COURSENAMEANIMS_H
#define GAME_COURSENAMEANIMS_H

/* The sprites of the course names by cup and round length (short, long). A
 * static table of the header: clCSPartsTARanking and clCSSceneAccoladeTA each
 * have a copy. */
static const short kCourseNameAnims[8][2] = {
    {0x1AB6, 0x1AB7}, /* CUP_MR */
    {0x1ABA, 0x1ABB}, /* CUP_DK */
    {0x1AC4, 0x1AC5}, /* CUP_WC */
    {0x1AC6, 0x1AC7}, /* CUP_PC */
    {0x1AC8, 0x1AC9}, /* CUP_KP */
    {0x1ACA, 0x1ACB}, /* CUP_RB */
    {0x1AB4, 0x1AB5}, /* CUP_YI */
    {0x1AB8, 0x1AB9} /* CUP_DN */
};

#endif
