/* The title checks of RankLog.cpp (TaTitle_CheckAllCoursesRecorded ..
 * DetermineNameId), included by it inside its extern "C" block. */
int DetermineNameId(int score, int chara)
{
    unsigned char allB = 0;
    unsigned char allA = 0;
    int na = 0;
    int nb = 0;
    int j;
    int thr;
    int id;
    unsigned char normal;

    for (j = 1; j < 9; j++) {
        if (PlayerData_IsCupCleared150(&g_playerData, j, 0) == 1) {
            na++;
        }
        if (PlayerData_IsCupCleared150(&g_playerData, j, 1) == 1) {
            nb++;
        }
    }
    if (na == 8) {
        allA = 1;
    }
    if (nb == 8) {
        allB = 1;
    }
    if (allB == 1 && score >= 150) {
        return 0x25;
    }
    if (allA == 1) {
        for (thr = 0x80, id = 0x24; thr >= 0x64; thr -= 4, id--) {
            if (thr >= score) {
                return id;
            }
        }
    }
    normal = 1;
    if (chara == 3 || chara == 9) {
        normal = 0;
    }
    for (thr = 0x60, id = 0x1C; thr >= 0x3C; thr -= 4, id--) {
        if (thr <= score) {
            return id;
        }
    }
    if (score >= 0x38) {
        return normal == 1 ? 0x11 : 0x12;
    }
    if (score >= 0x34) {
        return normal == 1 ? 0xF : 0x10;
    }
    if (score >= 0x30) {
        return normal == 1 ? 0xD : 0x0E;
    }
    for (id = 0xA, thr = 0x2C; id >= 0; thr -= 4, id--) {
        if (thr <= score) {
            return id + 2;
        }
    }
    if (score >= 0) {
        return g_gameMode == 1 ? 1 : 0;
    }
    return 0;
}

unsigned char TitleCheck_AlwaysFalse(void)
{
    return 0;
}

unsigned char TitleCheck_ThreeWinsNoLoss(void)
{
    PlayerData *pd = &g_playerData;
    int losses = pd->losses;
    int wins = pd->wins;

    if (losses > 0) {
        return 0;
    }
    if (wins == 3) {
        SetTitle(1, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_NewLossWithTitle2E(void)
{
    PlayerData *pd = &g_playerData;
    int losses = pd->losses;

    if (losses == 0) {
        return 0;
    }
    if (g_playerDataAtRaceStart.losses == losses) {
        return 0;
    }
    if (pd->title == 0x2E) {
        SetTitle(2, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_WinsMilestone(void)
{
    int wins = g_playerData.wins;
    int i;

    if (wins == g_playerDataAtRaceStart.wins) {
        return 0;
    }
    for (i = 17; i >= 0; i--) {
        if (wins == RankLog_rodata_803269CC[i]) {
            SetTitle(i + 3, 0);
            return 1;
        }
    }
    return 0;
}

unsigned char TitleCheck_ConsecutiveWins(void)
{
    int wins = g_consecutiveWins;

    if (wins >= 2 && wins <= 4) {
        SetTitle(0x15, wins);
        return 1;
    }
    if (wins >= 5) {
        SetTitle(0x16, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_WinAfterTwoNonWins(void)
{
    if (g_roundCount != 2) {
        return 0;
    }
    if (g_prevPrevRaceResult != 0 && g_prevRaceResult != 0 && g_raceResult == 0) {
        SetTitle(0x17, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_TotalPlaysMilestone(void)
{
    PlayerData *pd = &g_playerData;
    int total = pd->wins + pd->losses;
    int i;

    if (total == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (total % RankLog_rodata_80326A14[i] == 0) {
            SetTitle(i + 0x18, 0);
            return 1;
        }
    }
    return 0;
}

unsigned char TitleCheck_NewClearedCountStep(void)
{
    if (g_ccClass == 0) {
        return 0;
    }
    if (g_ccClass == 1) {
        int cur = PlayerData_GetStreak(&g_playerData);

        if (cur != PlayerData_GetStreak(&g_playerDataAtRaceStart) && (signed char)cur > 0 && cur <= 16) {
            SetTitle(cur + 0x1B, 0);
            return 1;
        }
        return 0;
    } else {
        unsigned char *a = (unsigned char *)&g_playerDataAtRaceStart;
        unsigned char *b = (unsigned char *)&g_playerData;
        int na = 0;
        int nb = 0;
        int i;

        for (i = 0; i < 0x20; a++, b++, i++) {
            if (a[0x48] == 1) {
                na++;
            }
            if (a[0x88] == 1) {
                na++;
            }
            if (b[0x48] == 1) {
                nb++;
            }
            if (b[0x88] == 1) {
                nb++;
            }
        }
        if (na == nb) {
            return 0;
        }
        for (i = 0; i < 16; i++) {
            if (na == TitleCheck_NewClearedCountStep_rodata_80326A24[i]) {
                SetTitle(i + 0x2C, 0);
                return 1;
            }
        }
        return 0;
    }
}

unsigned char CheckTitle_OriginalKartCoinMilage(void)
{
    int milage = GetCoinMilage(&g_playerData);
    int id = -1;

    if (milage >= 10000 && milage <= 10100) {
        id = 2;
    }
    if (milage >= 4000 && milage <= 4100) {
        id = 1;
    }
    if (milage >= 1470 && milage <= 1570) {
        id = 0;
    }
    if (id >= 0) {
        SetTitle(id + 0x3C, 0);
        return 1;
    }
    if (g_kartVariant != 2) {
        return 0;
    }
    if (g_characterId < 0 || g_characterId >= 13) {
        return 0;
    }
    if (milage >= CheckTitle_OriginalKartCoinMilage_rodata_80326A64[g_characterId][0] && milage <= CheckTitle_OriginalKartCoinMilage_rodata_80326A64[g_characterId][1]) {
        SetTitle(0x3F, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_BattleWinsMilestone(void)
{
    int tbl[4] = {20, 15, 10, 5};
    int i;

    for (i = 0; i < 4; i++) {
        if (g_roundCount == tbl[i]) {
            SetTitle(i + 0x40, 0);
            return 1;
        }
    }
    return 0;
}

unsigned char TitleCheck_UndefeatedStreak15(void)
{
    if (g_undefeatedStreak >= 15) {
        SetTitle(0x46, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_ResultRightAfterJump(void)
{
    if (g_airStateFrames >= 0 && g_airStateFrames < 60) {
        if (g_raceResult > 0) {
            SetTitle(0x47, 0);
            return 1;
        }
        if (g_raceResult == 0) {
            SetTitle(0x48, 0);
            return 1;
        }
    }
    return 0;
}

unsigned char TitleCheck_ThreePerfects(void)
{
    if (g_perfectCount >= 3) {
        SetTitle(0x49, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_HazardPasses(void)
{
    unsigned char hit = 0;

    if (g_cupId == 5) {
        if (g_hazardPassCount >= 6) {
            hit = 1;
        }
    } else if (g_cupId == 6) {
        if (g_hazardPassCount >= 4) {
            hit = 1;
        }
    }
    if (hit == 1) {
        SetTitle(0x4A, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_AllCoursesCleared(void)
{
    if (g_allCoursesCleared == 1) {
        SetTitle(0x4B, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_SecondPlay(void)
{
    if (g_playCount == 1) {
        SetTitle(0x4C, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_FiftyRaces(void)
{
    if (g_totalRaces >= 50) {
        SetTitle(0x4D, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_PrevScoreZero(void)
{
    if (g_prevRaceScore == 0) {
        SetTitle(0x4E, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_SixSpecificDefeats(void)
{
    if (g_specificDefeatCount >= 6) {
        SetTitle(0x4F, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_NoMatchesNoDefeats(void)
{
    if (g_matchCount + g_defeatCount == 0) {
        SetTitle(0x50, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_Distance900(void)
{
    if (g_totalDistance >= 900) {
        SetTitle(0x51, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_TenGpWinsNoLoss(void)
{
    if (g_gpWinCount >= 10 && g_gpLossCount == 0) {
        SetTitle(0x52, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_SixGhostDefeats(void)
{
    if (g_ghostDefeatCount >= 6) {
        SetTitle(0x53, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_HeavyLossWithWin(void)
{
    int target = TargetScore();

    if (target <= 0) {
        return 0;
    }
    if (g_gpWinCount > 0 && g_gpLossCount >= 9) {
        SetTitle(0x54, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_Coins180(void)
{
    if (g_maxCoins >= 180) {
        SetTitle(0x55, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_WinAfterNonWin(void)
{
    if (g_roundCount > 0 && g_prevRaceResult != 0 && g_raceResult == 0) {
        SetTitle(0x56, 0);
        return 1;
    }
    return 0;
}

unsigned char CheckTitle_EnhancedKartTA(void)
{
    if (g_kartVariant == 3 && g_gameMode == 2 && g_raceResult == 0 &&
        g_totalScore >= g_scoreThreshold + 5) {
        SetTitle(0x57, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_ScoreUpLowRank(void)
{
    if (g_currentRaceScore > g_prevRaceScore && g_raceResult >= 4) {
        SetTitle(0x58, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_SevenHits(void)
{
    if (g_hitCount >= 7) {
        SetTitle(0x59, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_ScoreOverQuarterTarget(void)
{
    int target = TargetScore();

    if (target <= 0) {
        return 0;
    }
    if (g_currentRaceScore <= target / 4) {
        SetTitle(0x5A, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_TechGrade0(void)
{
    if (g_technicalTitleGrade == 0) {
        SetTitle(0x5B, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_TechGrade1(void)
{
    if (g_technicalTitleGrade == 1) {
        SetTitle(0x5C, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_TechGradeMax_NoLoss(void)
{
    if (g_technicalTitleGrade == 2 && g_raceResult == 0) {
        SetTitle(0x5D, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_AllRecordsCleared(void)
{
    int sum = 0;
    int i;

    for (i = 0; i < 4; i++) {
        sum += g_coinsCollectedBySlot[i];
    }

    if (sum == RoundResult_GetInstance()->coinGoal - 1) {
        SetTitle(0x5E, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_ConsecutiveWinsTier(void)
{
    static const int tierTitles[10] = {96, 103, 95, 97, 99, 101, 100, 98, 102, 104};
    if (g_consecutiveWinsTier > 0) {
        SetTitle(tierTitles[g_consecutiveWinsTier - 1], 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_RankingPosition(void)
{
    if (g_rankingPosition < 0) {
        return 0;
    }
    SetTitle(g_rankingPosition + 0x69, 0);
    return 1;
}

unsigned char TitleCheck_FirstPlayEver(void)
{
    if (g_playCount == 0) {
        SetTitle(0x6C, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_FirstPlayToday_TA(void)
{
    OSCalendarTime td;

    OSTicksToCalendarTime(OSGetTime(), &td);
    if (td.wday == 0 && g_roundCount == 3) {
        SetTitle(0x6D, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_FirstResult(void)
{
    if (g_playerDataAtRaceStart.wins + g_playerDataAtRaceStart.losses == 0 && g_playerData.wins + g_playerData.losses > 0) {
        SetTitle((g_ccClass == 2 ? 1 : 0) + 0x6E, 0);
        return 1;
    }
    return 0;
}

#pragma dont_inline on
unsigned char TitleCheck_MidpointMilestone(void)
{
    unsigned char hit = 0;

    if (g_gameMode == 0) {
        if (g_roundIndex == 2 || g_roundIndex == 6) {
            hit = 1;
        }
    } else if (g_gameMode == 2) {
        if (g_roundCount > 0) {
            hit = 1;
        }
    }
    if (hit == 1) {
        g_stagingTitleId = DateTitle_GetMonthSeasonIndex() + 0x70;
        g_titleParam = 0;
        return 1;
    }
    return 0;
}
#pragma dont_inline reset

unsigned char TitleCheck_CupCleared(void)
{
    if (g_gameMode == 1) {
        return 0;
    }
    if (g_raceResult == 0) {
        int lr = g_longRoundFlag == 1 ? 1 : 0;
        int slot = CupSlot(g_cupId);
        SetTitle(0x7E + slot * 2 + lr, 0);
        return 1;
    }
    return 0;
}

unsigned char TitleCheck_NewClearedRecord_Race(void)
{
    static const int courses[8] = {7, 1, 8, 2, 3, 4, 5, 6};
    PlayerData *pd = &g_playerData;
    int base = pd->missGp == 0 ? 0 : 6;
    int j;
    int cur;
    int prev;
    int mode;

    for (mode = 0; mode < 2; mode++) {
        cur = 0;
        prev = 0;
        for (j = 1; j < 9; j++) {
            if (PlayerData_HasReachedRound(pd, mode, j, 3) == 1) {
                cur++;
            }
            if (PlayerData_HasReachedRound(&g_playerDataAtRaceStart, mode, j, 3) == 1) {
                prev++;
            }
        }
        if (cur != prev && cur >= 8) {
            g_stagingTitleId = 1 + base + mode;
            return 1;
        }
    }
    for (mode = 0; mode < 2; mode++) {
        cur = 0;
        prev = 0;
        for (j = 1; j < 9; j++) {
            if (PlayerData_HasReachedRound(pd, mode, j, 7) == 1) {
                cur++;
            }
            if (PlayerData_HasReachedRound(&g_playerDataAtRaceStart, mode, j, 7) == 1) {
                prev++;
            }
        }
        if (cur != prev && cur >= 8) {
            g_stagingTitleId = 3 + base + mode;
            return 1;
        }
    }
    for (mode = 0; mode < 2; mode++) {
        cur = 0;
        prev = 0;
        for (j = 1; j < 9; j++) {
            if (PlayerData_IsCupCleared150(pd, j, mode) == 1) {
                cur++;
            }
            if (PlayerData_IsCupCleared150(&g_playerDataAtRaceStart, j, mode) == 1) {
                prev++;
            }
        }
        if (cur != prev && cur >= 8) {
            g_stagingTitleId = 5 + base + mode;
            return 1;
        }
    }
    {
        int i;

        for (i = 0; i < 2; i++) {
            for (j = 0; j < 8; j++) {
                cur = 0;
                prev = 0;
                if (PlayerData_HasReachedRound(pd, i, courses[j], 3) == 1) {
                    cur = 1;
                }
                if (PlayerData_HasReachedRound(&g_playerDataAtRaceStart, i, courses[j], 3) == 1) {
                    prev = 1;
                }
                if (cur != prev && cur >= 1) {
                    g_stagingTitleId = j + 0xD;
                    return 1;
                }
            }
        }
    }
    {
        int i;

        for (i = 0; i < 2; i++) {
            for (j = 0; j < 8; j++) {
                cur = 0;
                prev = 0;
                if (PlayerData_HasReachedRound(pd, i, courses[j], 7) == 1) {
                    cur = 1;
                }
                if (PlayerData_HasReachedRound(&g_playerDataAtRaceStart, i, courses[j], 7) == 1) {
                    prev = 1;
                }
                if (cur != prev && cur >= 1) {
                    g_stagingTitleId = j + 0x15;
                    return 1;
                }
            }
        }
    }
    for (j = 0; j < 8; j++) {
        cur = 0;
        prev = 0;
        if (PlayerData_IsCupCleared150(pd, courses[j], 0) == 1) {
            cur = 1;
        }
        if (PlayerData_IsCupCleared150(&g_playerDataAtRaceStart, courses[j], 0) == 1) {
            prev = 1;
        }
        if (cur != prev && cur >= 1) {
            g_stagingTitleId = j + 0x1D;
            return 1;
        }
    }
    for (j = 0; j < 8; j++) {
        cur = 0;
        prev = 0;
        if (PlayerData_IsCupCleared150(pd, courses[j], 1) == 1) {
            cur = 1;
        }
        if (PlayerData_IsCupCleared150(&g_playerDataAtRaceStart, courses[j], 1) == 1) {
            prev = 1;
        }
        if (cur != prev && cur >= 1) {
            g_stagingTitleId = j + 0x25;
            return 1;
        }
    }
    return 0;
}

unsigned char TaTitle_CheckAllCoursesRecorded(void)
{
    int a;
    int b;
    int c;
    int d;
    void *entry;

    for (a = 0; a < 2; a++) {
        for (b = 0; b < 8; b++) {
            for (c = 0; c < 2; c++) {
                for (d = 0; d < 2; d++) {
                    entry = TaRecord_GetEntry_Indexed(0, a + 1, b + 1, c, d);
                    if (wcscmp(&g_playerData, entry) != 0) {
                        return 0;
                    }
                }
            }
        }
    }
    SetTitle(0x2D, 0);
    return 1;
}
