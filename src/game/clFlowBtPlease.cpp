/*
 * clFlowBtPlease: the flow scene that shows the cup and the player plates
 * before the race starts (0x801D1800..0x801D3480)
 * (nsFlowBtPlease::clPlayerPlate).
 *
 * `-inline deferred`, definitions in reverse address order. The rows are
 * a std::list<nsMenuUtil::clMenuNode *> (MSL headers), walked by the same
 * TickNodes / DrawNodes loops as clFlowGpPlease.cpp.
 * The row classes nsMenuUtil::clStringNode / clSpriteNode / clFilterNode
 * and their base clMenuNode have only inline virtuals here, so the unit
 * writes weak tables for them after clPlayerPlate's table; the linker
 * keeps the earlier units' copies and zero-fills these
 * (docs/notes/rtti_classes.md, "clFlowBtPlease").
 */
#include "game/types/SpriteAnimSample.h"
#include <list>
#include "game/GameIds.h"
#include "game/Scene3D.h"
#include "game/sprite/Sprite.h"
/* The target passes the value as a const short here (it changes register
 * allocation in clPlayerPlate's constructor); a redeclaration may add it. */
struct Sprite;
int Sprite_SetAnimParam(Sprite *, short key, const short value);
#include "game/types/PcbLinkSlot.h"
#include "game/types/PlayerData.h"
#include "game/RankingSpriteOwner_private.h"
#include "game/types/clFlowProcess.h"
#include "game/types/pcb_link.h"
#include "game/singleton.h"
#include "game/types/size_t.h"

extern "C" {
class clRankLog;

#include "game/clGame.h"
#include "game/PCBCheck.h"
#include "game/clFlow.h"
#include "game/CourseUiTables.h"
#include "game/CourseTables.h"
#include "game/TextRenderer_Draw.h"
#include "game/SpriteGroupCreate.h"
#include "game/RankLog.h"
#include "game/FaceEffect.h"
/* KartItem.cpp functions; KartItem.h declares `struct Vec`, which this unit has as a typedef from mtx.h */
#include "game/KartItem.h"
#include "game/LObjList.h"
}
#include "game/types/clCamera.h"
#include "game/types/LObjList.h"

#include "game/types/clMenuNode.h"
#include "game/types/TextManager.h"

namespace nsFlowBtPlease {
/* One player's name plate with the driver model. */
class clPlayerPlate : public nsMenuUtil::clMenuNode {
public:
    clPlayerPlate(int frames, float fromX, float toX, float panelY,
                  int position, int screen, int character, unsigned char originalKart,
                  int unused, const char *name, int number, const char *detail, int label,
                  clCamera *scene_, LObjList *lights_);
    virtual void Update();
    virtual void Draw();
    const RankingPlacement *placement;
    std::auto_ptr<Sprite> back, front, mark;
    AIOwn<KartDriver> driver;
    float from, to, speed, time, value;
    clCamera *scene;
    LObjList *lights;
    Mtx matrix;
    float y;
    short resource;
    unsigned char hideMark;
    TextManager text0, text1, text2;
    float labelPos[4][2];
    unsigned char noPhoto;     /* no camera photo: resource is the namCAM_CPU face */
    short labelA, labelB;
    unsigned char emblemLabel; /* labelA is a win-streak emblem, not the character label */
};
}

#include "game/types/clFlowBtPlease.h"

/* Ranking curve samples, character names, panel placements and animation IDs. */
#include "game/speed_curves.h"
#include "game/ResourceTable.h"
/* Character names for the ranking board, katakana and full-width roman, by
 * character; RankingCharacterName shows the katakana row when
 * isEnglishVersion() returns 0. */
static const char *characterNamesKana[CHARA_COUNT] = {
    "マリオ", "ルイージ", "ワリオ", "ピーチ",
    "クッパ", "キノピオ", "ドンキー", "ヨッシー",
    "パックマン", "ミズパック", "アカベイ", "ワルイージ",
    "まめっち"
};
static const char *characterNamesRoman[CHARA_COUNT] = {
    "ＭＡＲＩＯ", "ＬＵＩＧＩ", "ＷＡＲＩＯ", "ＰＥＡＣＨ",
    "ＫＩＮＧ", "ＴＯＡＤ", "ＤＫ", "ＹＯＳＨＩ",
    "ＰＡＣ", "Ｍｓ．Ｐ", "ＲＥＤ", "ＷＡＬＵ",
    "ＭＡＭＥ"
};
static const char rankingEmptyName[12] = "";
static const RankingPlacement rankingPlacements[4] = {
    { -8.2f, 1.5f, 3.0f, -34.2f, 1.5f, 3.0f, 20.0f, -20.0f },
    { 14.5f, 1.5f, 3.0f, 48.5f, 1.5f, 3.0f, 20.0f, -40.0f },
    { -8.2f, -10.0f, 3.0f, -34.2f, -10.0f, 3.0f, 10.0f, -20.0f },
    { 14.5f, -10.0f, 3.0f, 48.5f, -10.0f, 3.0f, 10.0f, -40.0f },
};
static const short rankingScreenParams[4][3] = {
    { 6896, 6900, 3108 },
    { 6897, 6901, 3109 },
    { 6898, 6902, 3110 },
    { 6899, 6903, 3111 },
};
static const short rankingLabels[24] = { 3122, 3123, 3132, 3126, 3134, 3131, 3133, 3127, 3124, 3130, 3128, 3125, 3129, 0, 3135, 3136, 3137, 3138, 3139, 3140, 3141, 3142, 3143, 3144 };
static const short rankingResources[15] = { 0xC49, 0xC4A, 0xC4B, 0xC4C, 0xC51, 0xC52, 0xC53, 0xC54, 0xC59, 0xC5A, 0xC5B, 0xC5C, 0xC5E, 0xC61, 0xC62 };

static const float rankingMirrorX[16] = {
    450.0f, 440.0f, 445.0f, 440.0f, 450.0f, 445.0f, 450.0f, 450.0f,
    450.0f, 450.0f, 470.0f, 470.0f, 450.0f, 450.0f, 450.0f, 470.0f
};

#include "game/SpriteHandle.h"
#include "game/types/teSingleton.h"
class clRankLog;
static inline const char *RankingCharacterName(int character) {
    if (isEnglishVersion() == 0) {
        return characterNamesKana[character];
    }
    return characterNamesRoman[character];
}
static inline int RankingNameOffset(void) {
    if (isEnglishVersion() == 0) {
        return 12;
    }
    return -6;
}


inline void FadeTrack::SetTrack(float from, float to, float speed) { SetAll(from, to, speed, 0.0f, from); }
static inline void RankingStartFade(nsMenuUtil::clMenuNode *p) {
    p->tracks[0].SetAll(0.0f, 1.0f, 0.033333335f, 0.0f, 0.0f);
}
inline float RankingPlacement::RankingPlacementY() const { return y; }
inline float RankingPlacement::RankingPlacementZ() const { return z; }

static inline void TickNodes(RankingFlowIter node, RankingFlowIter end) {
    for (; node != end; ++node) {
        (*node)->Tick();
    }
}

static inline void UpdateRankingTransform(nsFlowBtPlease::clPlayerPlate *self) {
    Mtx scale, rotate, translate;
    self->value = self->from * (1.0f - self->time) + self->to * self->time;
    self->time += self->speed;
    if (self->time > 1.0f) {
        self->time = 1.0f;
    }
    PSMTXScale(scale, 0.45f, 0.45f, 0.45f);
    PSMTXTrans(translate, self->value, self->placement->RankingPlacementY(), self->placement->RankingPlacementZ());
    PSMTXIdentity(self->matrix);
    PSMTXConcat(scale, self->matrix, self->matrix);
    PSMTXRotRad(rotate, 'x', 0.017453292f * self->placement->rx);
    PSMTXConcat(rotate, self->matrix, self->matrix);
    PSMTXRotRad(rotate, 'y', 0.017453292f * self->placement->ry);
    PSMTXConcat(rotate, self->matrix, self->matrix);
    PSMTXConcat(translate, self->matrix, self->matrix);
    self->driver.p->ItemStateMachine_Timed(0, 0.0f, 0.0f);
}

/* ---- definitions, highest address first (-inline deferred) ---- */
/* clPlayerPlate has no key function (Update and Draw are inline, its
 * destructor is implicit), so its vtable is emitted where the constructor
 * first uses it and the three virtuals are generated right after it. The
 * implicit destructor goes to the .text of clMenuNode.h (-sym on), after
 * FadeTrack's constructor (0x801D3354, 0x801D3364). */

inline void nsFlowBtPlease::clPlayerPlate::Draw() {
    back->Draw();
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    void *draw = TextRenderer_GetInstance();
    TextRenderer_Draw(draw, &text0, 7);
    TextRenderer_Draw(draw, &text2, 7);
    TextRenderer_Draw(draw, &text1, 7);
    SetCourseScene3D(scene);
    if (scene->Ready()) {
        lights->ApplyForCObj();
        scene->DebugFlush();
        driver.p->RenderTimed(KART_RENDER_ALL, 1);
        scene->Render();
        SetCourseScene3D(0);
    }
    ResCtrl ctrl;
    ctrl.resId = resource;
    ctrl.Show(labelPos[3][0] + tracks[3].value, y + labelPos[3][1], 1.0f);
    if (noPhoto == 0) {
        ctrl.SetScaleXY(g_faceIconScaleX, g_faceIconScaleY);
    }
    ctrl.DrawOnce(6);
    if (labelB >= 0) {
        ctrl.Clear();
        ctrl.resId = labelB;
        ctrl.Show(labelPos[3][0] + tracks[3].value, y + labelPos[3][1], 1.0f);
        ctrl.SetScaleXY(0.6888889f, 0.6972477f);
        ctrl.DrawOnce(6);
    }
    if (labelA >= 0) {
        ctrl.Clear();
        ctrl.resId = labelA;
        float offset = 0.0f;
        if (emblemLabel == 0) {
            offset = 6.8888893f;
        }
        ctrl.Show(labelPos[3][0] + tracks[3].value, (y + labelPos[3][1]) - offset, 1.0f);
        ctrl.SetScale(0.6888889f);
        ctrl.DrawOnce(6);
    }
    front->Draw();
    if (hideMark != 1) {
        mark->Draw();
    }
}

inline void nsFlowBtPlease::clPlayerPlate::Update() {
    float x = tracks[3].value;
    back->SetPos(x, y);
    front->SetPos(x, y);
    mark->SetPos(72.0f + x, y - 38.0f);
    text0.SetPos(x + labelPos[0][0], y + labelPos[0][1]);
    text2.SetPos(x + labelPos[1][0], y + labelPos[1][1]);
    text1.SetPos(x + labelPos[2][0], y + labelPos[2][1]);
    text0.ApplyAlign();
    text2.ApplyAlign();
    text1.ApplyAlign();
    back->AdvanceAnim(0.0165f);
    front->AdvanceAnim(0.0165f);
    mark->AdvanceAnim(0.0165f);
    UpdateRankingTransform(this);
}

nsFlowBtPlease::clPlayerPlate::clPlayerPlate(int frames, float fromX, float toX, float panelY,
        int position, int screen, int character, unsigned char originalKart, int unused,
        const char *name, int number, const char *detail, int label, clCamera *scene_, LObjList *lights_)
    : nsMenuUtil::clMenuNode(0, frames),
      placement(&rankingPlacements[position]),
      back(new Sprite(0x1E1, 1, 0)), front(new Sprite(0x1E0, 1, 0)),
      mark(new Sprite(0xCA, 1, 0)),
      driver(new KartDriver(6, character, matrix, 0, 0, originalKart == 1 ? KART_ORIGINAL : KART_NORMAL)),
      speed(0.0f), time(0.0f), scene(scene_), lights(lights_), y(panelY), hideMark(0) {
    noPhoto = 0;
    emblemLabel = 0;
    tracks[3].SetAll(fromX, toX, 0.06666667f, 0.0f, fromX);
    mark->SetLoop(1);
    mark->layer = 7;
    front->SetPos(0.0f, 0.0f);
    text0.SetTextureW(name);
    SpriteAnimSample pos;
    front->Sample(RES_BLANK, &pos);
    labelPos[0][0] = pos.x;
    labelPos[0][1] = pos.y;
    text0.SetPos(pos.x, pos.y);
    Sprite_SetAnimParam(front.get(), RES_BLANK, RES_BLANK);
    Sprite_SetAnimParam(front.get(), RES_SYSFONT_DIGIT_0, RES_BLANK);
    Sprite_SetAnimParam(front.get(), RES_SYSFONT_DIGIT_0 + 2, RES_BLANK);
    Sprite_SetAnimParam(front.get(), RES_SYSFONT_DIGIT_0 + 4, RES_BLANK);
    Sprite_SetAnimParam(front.get(), RES_SYSFONT_DIGIT_0 + 6, RES_BLANK);
    text2.SetTextureW(detail);
    text2.advance = -2.0f;
    front->Sample(RES_SYSFONT_DIGIT_0 + 8, &pos);
    labelPos[1][0] = pos.x;
    labelPos[1][1] = pos.y;
    text2.SetPos(pos.x, pos.y);
    Sprite_SetAnimParam(front.get(), RES_SYSFONT_DIGIT_0 + 8, RES_BLANK);
    text1.SetAlign(0);
    text1.SetTexture("%03d", number);
    front->Sample(RES_SYSFONT_DIGIT_0 + 10, &pos);
    int dx = RankingNameOffset();
    labelPos[2][0] = pos.x + dx;
    labelPos[2][1] = pos.y;
    text1.SetPos(pos.x, pos.y);
    Sprite_SetAnimParam(front.get(), RES_SYSFONT_DIGIT_0 + 10, RES_BLANK);
    text1.SetAlign(2);
    front->Sample(RES_CP_FACE_FRAME_RED, &pos);
    labelPos[3][0] = pos.x;
    labelPos[3][1] = pos.y;
    const short (*params)[3] = rankingScreenParams;
    Sprite_SetAnimParam(back.get(), RES_VS_INFO_PANEL, params[screen][0]);
    Sprite_SetAnimParam(front.get(), RES_VS_INFO_BAR_1, params[screen][1]);
    if (screen == GetDisplayBufferIndex()) {
        Sprite_SetAnimParam(front.get(), RES_VS_INFO_YOU_1, (short)(screen + RES_VS_INFO_YOU_1));
    } else {
        Sprite_SetAnimParam(front.get(), RES_VS_INFO_YOU_1, RES_BLANK);
    }
    labelA = -1;
    if (label == -1) {
        Sprite_SetAnimParam(front.get(), RES_CP_MARIO_CAP, RES_BLANK);
    } else if (label == 0) {
        Sprite_SetAnimParam(front.get(), RES_CP_MARIO_CAP, RES_BLANK);
        labelA = rankingLabels[character];
    } else {
        Sprite_SetAnimParam(front.get(), RES_CP_MARIO_CAP, RES_BLANK);
        labelA = FaceEffect_GetEmblemId(label - 1);
        emblemLabel = 1;
    }
    if (label >= 0) {
        resource = screen + RES_NAMCAM_PHOTO_0;
        Sprite_SetAnimParam(front.get(), RES_CP_FACE_FRAME_RED, RES_BLANK);
        labelB = FaceEffect_GetEmblemRes(screen);
    } else {
        noPhoto = 1;
        resource = rankingResources[character];
        Sprite *sprite = front.get();
        short anim = FaceEffect_GetEmblemRes(screen);
        Sprite_SetAnimParam(sprite, RES_CP_FACE_FRAME_RED, anim);
        labelB = -1;
    }
    back->SetPos(-640.0f, 0.0f);
    front->SetPos(-640.0f, 0.0f);
    front->layer = 7;
    float initial;
    float destination;
    destination = placement->x;
    initial = placement->start;
    from = initial;
    to = destination;
    speed = 1.0f / frames;
    time = 0.0f;
    value = initial;
    UpdateRankingTransform(this);
}

static int WaitSync(clFlowBtPlease *self);

/* The versus "please wait" screen: course backdrop and title, mirror mark for
 * reverse rounds, and a name plate with the driver for every linked cabinet
 * in this machine's group. */
clFlowBtPlease::clFlowBtPlease() {
    world = new clCamera("cone.dat");
    lights = new LObjList("cone.dat", 0);
    count = 0;
    delay = 300;
    timer = 0;
    phase = PHASE_WAIT_SYNC;
    Vec pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 50.0f;
    world->SetEyePosition(&pos);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    world->SetInterest(&pos);
    SetSyncTarget(FLOW_BT_PLEASE);
    SetupBgSprites(0);
    state = -1;
    Sprite *sprite = new Sprite(0x14F, 1, 0);
    bool longRound = g_longRoundFlag != 0;
    Sprite_SetAnimParam(sprite, RES_BGIMG_MH_5A, Course_GetBgImage(g_cupId, longRound, 0));
    Sprite_SetAnimParam(sprite, RES_BGIMG_MH_5B, Course_GetBgImage(g_cupId, longRound, 1));
    sprite->SetPos(320.0f, 240.0f);
    sprite->layer = 0;
    list.push_back(new nsMenuUtil::clMenuNode(sprite, 0));
    nsMenuUtil::clMenuNode *entry;
    if (g_reverseRoundFlag == 1) {
        Sprite *mirror =
            new Sprite(0x9E, 1, rankingMirrorX[(g_cupId - 1) * 2 + g_longRoundFlag], 110.0f, 1.0f, 1.0f, 0.0f, 1.0f);
        mirror->layer = 6;
        entry = new nsMenuUtil::clMenuNode(mirror, 20);
        entry->tracks[0].SetTrack(0.0f, 1.0f, 0.1f);
        list.push_back(entry);
    }
    entry = new nsMenuUtil::clSpriteNode(320.0f, 70.0f, Cup_GetNameSprite(g_cupId), 7, 20);
    entry->tracks[0].SetTrack(0.0f, 1.0f, 0.1f);
    list.push_back(entry);
    entry = new nsMenuUtil::clSpriteNode(320.0f, 94.0f, RES_ITEMINFO_RED_LINE, 7, 20);
    entry->tracks[1].SetTrack(0.0f, 1.45f, 0.05f);
    nsMenuUtil::clMenuNode *trackOwner = entry;
    trackOwner->tracks[2].SetTrack(1.0f, 1.0f, 1.0f);
    trackOwner = entry;
    trackOwner->tracks[0].SetTrack(0.0f, 1.0f, 0.1f);
    list.push_back(entry);
    nsMenuUtil::clStringNode *text = new nsMenuUtil::clStringNode(
        320.0f, 110.0f, (const unsigned short *)Course_GetName(g_cupId, g_longRoundFlag, -1), 20);
    text->layer = 5;
    list.push_back(text);
    entry = new nsMenuUtil::clFilterNode(10, 60, 40, 10, 1);
    entry->tracks[0].SetTrack(0.0f, 0.3f, 0.1f);
    list.push_back(entry);
    for (int i = 0; i < 4; ++i) {
        players[i] = 0;
        PcbLinkSlot *slot = PcbSlot_GetByIndex(i);
        if ((int)slot->hdr.bytes.head.role == g_localPcbRole) {
            int character = slot->info.display.character;
            const char *name = RankingCharacterName(character);
            if (slot->hdr.bytes.status.cardUse) {
                name = (const char *)slot->info.name;
            }
            int number = slot->info.wins;
            clRankLog *titleSource = teSingleton<clRankLog>::GetInstance();
            const char *title = titleSource->GetTitleName(slot->info.title[0], slot->info.title[1], slot->info.display.character, slot->info.title[2]);
            if (!IsCardPlayAvailable()) {
                title = "　";
            }
            nsFlowBtPlease::clPlayerPlate *plate = new nsFlowBtPlease::clPlayerPlate(
                15, (float)((count & 1) == 0 ? -146 : 768), (float)((count & 1) == 0 ? 174 : 466),
                (float)(count / 2 == 0 ? 206 : 346), count, slot->info.display.screen, slot->info.display.character,
                ((unsigned int)slot->info.classes.bytes.kart >= KART_ORIGINAL ? 1 : 0) != 0, slot->info.classes.bytes.mode, name,
                number, title, !FaceEffect_IsSlotActive(i) ? -1 : PCB_SLOT_WINS(slot, info.classes.half.wins), world,
                lights);
            players[i] = plate;
            list.push_back(plate);
            ++count;
        }
    }
}

clFlowBtPlease::~clFlowBtPlease() {
    for (RankingFlowIter it = list.begin(); it != list.end(); ++it) {
        delete *it;
    }
    delete world;
    delete lights;
}

/* A plate's waiting mark goes away once that cabinet has reached this step.
 * Waits 300 frames, then for every cabinet to sync, then fades out and
 * starts the race timer. */
int clFlowBtPlease::Update() {
    int i;
    for (i = 0; i < 4; ++i) {
        PcbLinkSlot *slot = PcbSlot_GetByIndex(i);
        if ((int)slot->hdr.bytes.head.role == g_localPcbRole &&
            (PCB_HDR_SCENE(slot->hdr.word) == FLOW_BT_PLEASE || PCB_HDR_SCENE(slot->hdr.word) == FLOW_BT_PLEASE + 1)) {
            if (players[i]) {
                players[i]->hideMark = 1;
            }
        }
    }
    RankingFlowIter it = list.begin();
    TickNodes(it, list.end());
    if (phase == PHASE_WAIT_SYNC) {
        if (delay-- > 0) {
            return -1;
        }
        return WaitSync(this);
    } else {
        return WaitSync(this);
    }
}

/* ASSUMED function boundary: the two arms of Update end in the same code, and
 * the float pool has its literals (0, 1, 1/30, then 30 and the int-to-float
 * constant) in front of the 0.0165 that Update uses before reaching it. So
 * it was an ordinary function behind Update: -inline deferred compiles the
 * file from the bottom up, automatic inlining expands it twice and the
 * linker drops its own copy. The name is ours. */
static int WaitSync(clFlowBtPlease *self) {
    SetSyncTarget(FLOW_BT_PLEASE + 1); /* the wait after this step's own one */
    ++self->timer;
    if (IsSyncReached() && self->phase == clFlowBtPlease::PHASE_WAIT_SYNC) {
        self->phase = clFlowBtPlease::PHASE_FADE_OUT;
        self->timer = 0;
        nsMenuUtil::clMenuNode *fade = new nsMenuUtil::clFilterNode;
        RankingStartFade(fade);
        self->list.push_back(fade);
    }
    if (self->phase == clFlowBtPlease::PHASE_FADE_OUT) {
        if ((float)self->timer > 30.0f) {
            FlowCoinDisplay_Show(-1);
            SetTimerModeEnabled(1);
            SyncSlot_ApplyCourseChoice();
            g_lakituStartAnimDone = 0;
            g_autoAccelerate = 0;
            g_raceTimerOn = 1;
            g_playerData.lastCharacter = g_characterId;
            self->state = FLOW_FINISHED;
        }
    }
    return self->state;
}

static inline void DrawNodes(RankingFlowIter it, RankingFlowIter end) {
    for (; it != end; ++it) {
        (*it)->Render();
    }
}
void clFlowBtPlease::Draw() { DrawNodes(list.begin(), list.end()); }
