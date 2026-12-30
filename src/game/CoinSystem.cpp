/* The course coins (g_coinRows): set-up, respawning, pickup and drawing.
 *
 * Its own unit, not part of Cull_SphereInFrustum.cpp before it: the target
 * has two separate 0.0f pool entries (the one at 0x806D73E0 used only before
 * 0x80138CE4, 0.0f only from here on), and MWCC pools every 0.0f literal of
 * one TU into a single constant, so this was an original TU boundary. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/RaceContextSlot.h"
#include "game/CoinSystem.h"
#include "game/RaceSound.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/Scene3D.h"
#include "game/KartItem.h"
#include "game/clNormal3D.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/voice/RaceVoice.h"

#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Coin.h"
#include "game/types/ScopedTimer.h"
#include "game/types/GXChannel.h"
#include "game/JObjNav.h"
#include "game/types/Matrix44.h"
#include "game/types/RoundResult.h"
#include "game/clGame.h"
#include "game/types/operator_new.h"
#include "game/speed_curves.h"
#include "game/types/SpawnRow.h"

#include "sysdolphin/baselib/jobj.h"
#include "game/Mtx4x4_TransposeTo4x3.h"
#include <dolphin/mtx.h>
#include "game/SpriteGroupCreate.h"
#include "game/RankLog.h"
#include "game/Terrain.h"
#include "game/types/teSingleton.h"
#include "game/unused_zero.h"
#include "game/KartPosition.h"
#include "game/SoundOnceInline.h"
void CoinRows_Draw();
extern "C" {
clNormal3D *g_itemCoinModel;
clNormal3D *g_marioCoinModel;
clNormal3D *g_coinSparkleModel;
Coin *g_coinRows;
int g_coinRowCount;
int g_coinSparkDelay;
int g_coinSparkAngleIdx;
int g_coinSparkYIdx;

/* Defined below. */
}

unsigned char g_coinChallengeBonusPending[8];
int g_coinsCollectedBySlot[4];

/* This unit's .rodata. */

/* Defined below. */
static void ReturnToRow(Coin *coin);
void CoinSystem_UpdateAll();

/* Sets up the course coins. The three clNormal3D models
 * are `new`ed, so the extab (-Cpp_exceptions on) carries the operator
 * delete cleanups. Every failure jumps to one shared Shutdown-and-return
 * tail (written out at each exit instead, main.dol no longer matches). */
int CoinSystem_Init(const SpawnRow *table, int kind)
{
    int i;
    if (g_coinRowCount != 0) CoinSystem_Shutdown();
    if (kind == COIN_KIND_NONE) goto fail;
    if (!IsCardPlayAvailable()) kind = COIN_KIND_ITEM;
    g_coinChallengeBonusPending[0] = 0;
    for (int k = 0; k < 4; k++) g_coinsCollectedBySlot[k] = 0;
    g_itemCoinModel = new clNormal3D("item_coin.dat", 1);
    g_marioCoinModel = new clNormal3D("mario_coin.dat", 1);
    g_coinSparkleModel = new clNormal3D("k_kira13.dat", 1);
    if (!g_itemCoinModel || !g_marioCoinModel || !g_coinSparkleModel) goto fail;
    g_itemCoinModel->SetFlags(RENDER_XLU, 0);
    g_marioCoinModel->SetFlags(RENDER_XLU, 0);
    HSD_JObjSetFlags(g_coinSparkleModel->GetRootJObj(), JOBJ_BILLBOARD);
    if (!table) table = GetCoinSpawnTable();
    if (!table) goto fail;
    g_coinRowCount = 0;
    for (i = 0; !table[i].IsEnd(); i++) g_coinRowCount++;
    if (g_coinRowCount == 0) goto fail;
    {
        clRankLog *log = teSingleton<clRankLog>::GetInstance();
        if (log) log->SetCourseCoinCount(g_coinRowCount);
    }
    g_coinRows = new Coin[g_coinRowCount];
    if (!g_coinRows) goto fail;
    for (i = 0; i < g_coinRowCount; i++) {
        float height;
        g_coinRows[i].pos.x = table[i].x;
        g_coinRows[i].pos.y = table[i].y;
        g_coinRows[i].pos.z = table[i].z;
        g_coinRows[i].mode = kind;
        g_coinRows[i].state = COIN_RESPAWN_WAIT;
        g_coinRows[i].owner = 0;
        g_coinRows[i].unused6C = 0;
        g_coinRows[i].count = -1;
        g_coinRows[i].timer = 0.0f;
        g_coinRows[i].scale = 0.0f;
        if ((table[i].flags & SPAWN_ON_GROUND) && Terrain_GetGroundHeight(&g_coinRows[i].pos, &height)) {
            g_coinRows[i].pos.y = height;
        }
        for (int k = 0; k < COIN_SPARKS; k++) {
            g_coinRows[i].sparks[k].life = -1.0f;
        }
    }
    g_coinSparkDelay = 0;
    g_coinSparkAngleIdx = 0;
    g_coinSparkYIdx = 0;
    {
        clRsInfomation *progress = RoundResult_GetInstance();
        progress->coinGoal = 0;
        progress->coins = 0;
        int count = g_coinRowCount;
        RoundResult_GetInstance()->coinGoal = count;
    }
    return 1;
fail:
    CoinSystem_Shutdown();
    return 0;
}

/* Frees the models and the coin rows. */
void CoinSystem_Shutdown()
{
    if (g_itemCoinModel) delete g_itemCoinModel;
    if (g_marioCoinModel) delete g_marioCoinModel;
    if (g_coinSparkleModel) delete g_coinSparkleModel;
    if (g_coinRows) delete[] g_coinRows;
    g_itemCoinModel = 0;
    g_marioCoinModel = 0;
    g_coinSparkleModel = 0;
    g_coinRows = 0;
    g_coinRowCount = 0;
}

/* Takes up to `n` coins away from `owner`. The owner's COIN_HELD coins are
 * counted; every coin of the owner then loses that many from its counter,
 * and the coins whose counter drops below zero are released
 * (COIN_DROP_WAIT) with staggered timers after the ones already released.
 * Stores the number the owner still holds in owner->coins and returns the
 * number removed. */
int CoinSystem_RemoveCoins(KartDriver *owner, int n) {
    int removed;
    int held;
    Coin *c;

    if (g_coinRowCount == 0) {
        return 0;
    }
    if (owner == 0 || n <= 0) {
        return 0;
    }
    removed = 0;
    held = 0;
    float t = 0.0f;
    for (c = g_coinRows; c < g_coinRows + g_coinRowCount; c++) {
        if (c->owner == owner) {
            if (c->state == COIN_HELD) {
                removed++;
            } else if (c->state == COIN_DROP_WAIT && c->timer >= t) {
                t = 5.0f + c->timer;
            }
        }
    }
    if (removed > n) {
        removed = n;
    }
    for (c = g_coinRows; c < g_coinRows + g_coinRowCount; c++) {
        if (c->owner == owner && c->count >= 0) {
            c->count -= removed;
            if (c->count < 0) {
                c->mode = COIN_KIND_ITEM;
                c->state = COIN_DROP_WAIT;
                c->timer = t;
                c->scale = 0.0f;
                t += 5.0f;
            } else {
                held++;
            }
        }
    }
    owner->coins = held;
    return removed;
}

/* CoinSystem_UpdateAll under the coin timer (METRIC_COIN). */
void CoinSystem_TimedUpdate()
{
    ScopedTimer t(METRIC_COIN);
    CoinSystem_UpdateAll();
}

/* Brings the spin angle back into one turn. */
inline void Coin::WrapSpin() {
    if (spin < DEG_TO_RAD(360.0f)) {
        spin += DEG_TO_RAD(360.0f);
    }
    if (spin >= DEG_TO_RAD(360.0f)) {
        spin -= DEG_TO_RAD(360.0f);
    }
}

inline void Coin::StartHoming() {
    if (timer == 0.0f) {
        scale = 1.0f;
        timer = 0.1f;
        rot = 0.0f;
    }
}

/* One frame of the course's coins. First each kart (with fewer than 99
 * coins) picks up the idle coins within 24 units, or within 240 units with
 * the coin magnet bit set, which sends them homing instead. Then every coin
 * steps its state: waiting to respawn (at most one coin starts rising every
 * 5 frames), rising for 30 frames, bobbing while idle, flying to its owner
 * when collected, and the dropped coins' wait and fall. */
/* Back in its row after the respawn wait, one coin every 5 frames. */
inline void Coin::WaitRespawn() {
    if (timer > 0.0f) {
        timer -= 1.0f;
    } else if (g_coinSparkDelay == 0) {
        state = COIN_RISE;
        ReturnToRow(this);
        scale = 0.0f;
        g_coinSparkDelay = 5;
    }
}

/* A lost coin waits its turn, then flies off at a random angle. */
inline void Coin::WaitDrop() {
    if (timer > 0.0f) {
        timer -= 1.0f;
    } else {
        timer = 0.0f;
        rot = DEG_TO_RAD(90.0f) * g_randTable48[g_coinSparkYIdx] - DEG_TO_RAD(45.0f);
        scale = 0.0f;
        state = (state == COIN_DROP_WAIT_2) ? COIN_DROP_2 : COIN_DROP;
        StepRand48(g_coinSparkYIdx);
    }
}

/* Half a second rising out of the ground, growing to full size. */
inline void Coin::Rise() {
    float t = timer / 30.0f;
    cur.x = pos.x;
    cur.y = 5.0f * t + pos.y;
    cur.z = pos.z;
    scale = t;
    if ((timer += 1.0f) >= 30.0f) {
        state = COIN_IDLE;
        timer = 0.0f;
        scale = 1.0f;
    }
}

/* The collected coin counts for its kart (a Mario coin also for the round
 * result of a local player, and a pending challenge bonus turns it into
 * one), with the coin sound for a local player. */
inline void Coin::CountForOwner() {
    if (mode == COIN_KIND_MARIO) {
        g_coinsCollectedBySlot[owner->slot]++;
        if (owner->localPlayer == 1 && !g_raceEnded) {
            RoundResult_GetInstance()->coins++;
        }
    }
    count = owner->coins;
    owner->coins++;
    VoiceSystem_CountCoinStreak();
    if (g_coinChallengeBonusPending[0] == 1) {
        g_coinChallengeBonusPending[0] = 0;
        mode = COIN_KIND_MARIO;
    }
    if (owner->localPlayer == 1) {
        if (mode == COIN_KIND_MARIO) {
            SoundMgr_Restart(SE_MARIO_COIN);
        } else {
            SoundMgr_Restart(SE_COIN);
        }
    }
}

/* The sparks of a coin being collected: each live one falls 2 a frame and
 * dies after 10. */
inline void Coin::AgeSparks() {
    for (int i = 0; i < COIN_SPARKS; i++) {
        if (sparks[i].life >= 0.0f) {
            sparks[i].offset.y -= 2.0f;
            if ((sparks[i].life += 1.0f) > 10.0f) {
                sparks[i].life = -1.0f;
            }
        }
    }
}

/* One frame of the course coins. Each race kart with fewer than 99 coins
 * picks up the idle coins within 24 units (240 with the magnet, which makes
 * them home in); then every coin takes its state's step: the respawn wait,
 * rising, the idle bob, collecting (counts the coin, plays its sound, rises
 * over the kart with sparkles), homing and dropping. */
void CoinSystem_UpdateAll() {
    Coin *c;
    /* a is shared by the pickup loop (the range) and the switch cases (a
     * homing target coordinate); the saved FPRs only match with this
     * sharing. */
    float a;

    if (g_coinRowCount == 0) {
        return;
    }

    for (int i = 0; i < 8; i++) {
        KartDriver *kart = RaceSlot_GetDriverPtr(i);
        if (kart == 0 || kart->slot < RACESLOT_KART_FIRST || kart->slot > RACESLOT_KART_LAST) {
            continue;
        }
        for (Coin *p = g_coinRows; p < g_coinRows + g_coinRowCount; p++) {
            Vec toKart;
            if (kart->coins >= 99) {
                break;
            }
            if (p->state != COIN_IDLE) {
                continue;
            }
            toKart.x = kart->GetKartRootMtx()[0][3] - p->cur.x;
            toKart.y = kart->GetKartRootMtx()[1][3] - p->cur.y;
            toKart.z = kart->GetKartRootMtx()[2][3] - p->cur.z;
            a = 576.0f;
            /* Through the getter the pointer stays a late temp, so the
             * sparkle pointer in case 3 reuses its saved register. */
            ItemEffectBus *flags = kart->GetItemBus();
            if (flags->HasFlag(ITEMFX_MAGNET)) {
                a = 57600.0f;
            }
            if (PSVECSquareMag(&toKart) < a) {
                p->state = COIN_COLLECT;
                if (flags->HasFlag(ITEMFX_MAGNET)) {
                    p->state = COIN_HOMING;
                }
                p->owner = kart;
                p->count = -1;
                p->timer = 0.0f;
                p->scale = 0.0f;
            }
        }
    }

    if (g_coinSparkDelay != 0) {
        g_coinSparkDelay--;
    }

    for (c = g_coinRows; c < g_coinRows + g_coinRowCount; c++) {
        Mtx m;
        float b;
        float remaining;
        Vec toKartHoming;
        Vec dir;
        Vec eye;
        Vec at;
        Vec toKartNear;
        float distSq;
        switch (c->state) {
        case COIN_RESPAWN_WAIT:
            c->WaitRespawn();
            break;
        case COIN_RISE:
            c->Rise();
            break;
        case COIN_IDLE:
            /* The idle bob and sway, a 240-frame cycle. */
            b = c->timer / 240.0f;
            c->spin += 0.2f * LUT_Sin12Bit(360.0f * b);
            c->WrapSpin();
            c->cur.y = 5.0f * LUT_Sin12Bit(720.0f * b) + (5.5f + c->pos.y);
            if ((c->timer += 1.0f) >= 240.0f) {
                c->timer = 0.0f;
            }
            break;
        case COIN_COLLECT:
            if (c->timer == 0.0f) {
                c->CountForOwner();
            }
            b = c->timer / 20.0f;
            c->cur.x = c->owner->GetKartRootMtx()[0][3];
            c->cur.y = 20.0f * b + (10.0f + c->owner->GetKartRootMtx()[1][3]);
            c->cur.z = c->owner->GetKartRootMtx()[2][3];
            c->scale = 1.0f - b;
            c->AgeSparks();
            if (((int)c->timer & 3) == 0) {
                for (int i = 0; i < COIN_SPARKS; i++) {
                    if (c->sparks[i].life < 0.0f) {
                        c->sparks[i].life = 0.0f;
                        c->sparks[i].offset.x =
                            5.0f * LUT_Sin12Bit(360.0f * g_randTable64[g_coinSparkAngleIdx]);
                        c->sparks[i].offset.y = 10.0f * g_randTable48[g_coinSparkYIdx];
                        c->sparks[i].offset.z =
                            5.0f * LUT_CosineDeg(360.0f * g_randTable64[g_coinSparkAngleIdx]);
                        StepRand64(g_coinSparkAngleIdx);
                        StepRand48(g_coinSparkYIdx);
                        break;
                    }
                }
            }
            if ((c->timer += 1.0f) >= 20.0f) {
                c->state = COIN_HELD;
                c->timer = 0.0f;
                c->scale = 0.0f;
            }
            break;
        case COIN_HOMING: {
            /* Pulled by the magnet: flies towards where the kart will be in
             * 60 frames, faster as it goes, and is collected within 24. */
            c->StartHoming();
            c->spin += DEG_TO_RAD(15.0f);
            c->WrapSpin();
            a = c->owner->GetKartRootMtx()[0][3] + 60.0f * c->owner->GetVelocityPtr()->x;
            b = c->owner->GetKartRootMtx()[1][3] + 60.0f * c->owner->GetVelocityPtr()->y;
            float tz = c->owner->GetKartRootMtx()[2][3] + 60.0f * c->owner->GetVelocityPtr()->z;
            remaining = 1.0f - c->timer / 60.0f;
            c->cur.x = a - remaining * (a - c->cur.x);
            c->cur.y = b - remaining * (b - c->cur.y);
            c->cur.z = tz - remaining * (tz - c->cur.z);
            toKartHoming.x = c->owner->GetKartRootMtx()[0][3] - c->cur.x;
            toKartHoming.y = c->owner->GetKartRootMtx()[1][3] - c->cur.y;
            toKartHoming.z = c->owner->GetKartRootMtx()[2][3] - c->cur.z;
            distSq = PSVECSquareMag(&toKartHoming);
            c->timer += 1.2f - remaining;
            if (c->timer < 30.0f) {
                c->cur.y += 1.5f;
            }
            c->scale -= 0.012f;
            if (distSq < 576.0f) {
                c->StartCollect();
            }
        } break;
        case COIN_DROP_WAIT:
        case COIN_DROP_WAIT_2:
            c->WaitDrop();
            break;
        case COIN_DROP:
        case COIN_DROP_2: {
            /* A coin the kart lost: thrown out from the kart (the view
             * direction turned by the coin's angle) and up in an arc for 20
             * frames, shrinking after 10, then it waits to respawn. */
            float t = c->timer / 20.0f;
            KartDriver_ReadPosition(c->owner, &c->cur);
            if (GetCourseScene3D() != 0) {
                GetCourseScene3D()->GetEyePosition(&eye);
                GetCourseScene3D()->GetInterest(&at);
                PSVECSubtract(&eye, &at, &dir);
                PSVECNormalize(&dir, &dir);
            } else {
                dir.x = c->owner->GetKartRootMtx()[0][2];
                dir.y = c->owner->GetKartRootMtx()[1][2];
                dir.z = c->owner->GetKartRootMtx()[2][2];
            }
            PSMTXRotRad(m, 'Y', DEG_TO_RAD(180.0f) + c->rot);
            PSMTXMultVec(m, &dir, &dir);
            PSVECScale(&dir, &dir, 50.0f * c->owner->GetVelocityMagnitude() * t);
            PSVECAdd(&c->cur, &dir, &c->cur);
            float s = LUT_Sin12Bit(180.0f * t);
            dir.x = c->owner->GetKartRootMtx()[0][1];
            dir.y = c->owner->GetKartRootMtx()[1][1];
            dir.z = c->owner->GetKartRootMtx()[2][1];
            PSVECScale(&dir, &dir, 15.0f * s + 10.0f);
            PSVECAdd(&c->cur, &dir, &c->cur);
            c->spin += DEG_TO_RAD(30.0f);
            if (c->spin >= DEG_TO_RAD(360.0f)) {
                c->spin -= DEG_TO_RAD(360.0f);
            }
            if ((c->timer += 1.0f) < 10.0f) {
                c->scale = 1.0f;
            } else {
                c->scale = s;
            }
            if (c->timer >= 20.0f) {
                c->state = COIN_RESPAWN_WAIT;
                c->timer = 300.0f;
                c->owner = 0;
                c->scale = 0.0f;
            }
        } break;
        case COIN_HOMING_NEAR: {
            /* As COIN_HOMING over a 30-frame lead, collected within 15. */
            c->StartHoming();
            c->spin += 0.2f * LUT_Sin12Bit(360.0f * (c->timer / 40.0f));
            c->WrapSpin();
            b = c->owner->GetKartRootMtx()[0][3] + 30.0f * c->owner->GetVelocityPtr()->x;
            a = c->owner->GetKartRootMtx()[1][3] + 30.0f * c->owner->GetVelocityPtr()->y;
            float tz = c->owner->GetKartRootMtx()[2][3] + 30.0f * c->owner->GetVelocityPtr()->z;
            remaining = 1.0f - c->timer / 30.0f;
            c->cur.x = b - remaining * (b - c->cur.x);
            c->cur.y = a - remaining * (a - c->cur.y);
            c->cur.z = tz - remaining * (tz - c->cur.z);
            toKartNear.x = c->owner->GetKartRootMtx()[0][3] - c->cur.x;
            toKartNear.y = c->owner->GetKartRootMtx()[1][3] - c->cur.y;
            toKartNear.z = c->owner->GetKartRootMtx()[2][3] - c->cur.z;
            distSq = PSVECSquareMag(&toKartNear);
            c->timer += 1.2f - remaining;
            c->scale -= 0.012f;
            if (distSq < 225.0f) {
                c->StartCollect();
            }
        } break;
        }
    }
}

/* The coin has reached its kart: the sparkle starts. */
inline void Coin::StartCollect() {
    state = COIN_COLLECT;
    timer = 0.0f;
    scale = 1.0f;
    rot = 0.0f;
}

/* CoinRows_Draw under the coin timer (METRIC_COIN). */
void CoinRows_DrawTimed()
{
    ScopedTimer t(METRIC_COIN);
    CoinRows_Draw();
}

/* Draws the course's coins: each one in view and nearer than 2000 gets its
 * spin and position, then the item coins, the Mario coins (two parts) and
 * the sparks of coins being collected are drawn, each model in one batch,
 * faded by the coin's scale. */
void CoinRows_Draw()
{
    if (g_coinRowCount == 0) {
        return;
    }
    for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
        Vec v;
        o->visible = 0;
        if (o->state == COIN_RESPAWN_WAIT || o->state == COIN_HELD) {
            continue;
        }
        if (o->scale <= 0.0f) {
            continue;
        }
        if (!Cull_SphereVisibleEx(&o->cur, &v, 24.0f)) {
            continue;
        }
        if (v.z > -2000.0f) {
            Matrix44 m;
            o->visible = 1;
            m.Identity();
            m.RotateY(o->spin);
            m.SetTranslation(o->cur.x, o->cur.y, o->cur.z);
            Mtx4x4_TransposeTo4x3(&m, o->mtx);
        }
    }
    {
        GXChannel ch(g_itemCoinModel->GetFirstChildJObj(0),
            HSD_JObjGetDObj(g_itemCoinModel->GetFirstChildJObj(0)), RENDER_XLU, 1);
        for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
            if (o->visible && o->mode == COIN_KIND_ITEM) {
                g_itemCoinModel->SetColorAlphaOnly(o->scale);
                ch.PushTransform(o->mtx);
            }
        }
    }
    {
        GXChannel ch(g_marioCoinModel->GetFirstChildJObj(0),
            HSD_JObjGetDObj(g_marioCoinModel->GetFirstChildJObj(0)), RENDER_XLU, 1);
        for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
            if (o->visible && o->mode == COIN_KIND_MARIO) {
                g_marioCoinModel->SetColorAlphaOnly(o->scale);
                ch.PushTransform(o->mtx);
            }
        }
    }
    {
        HSD_JObj *jobj = HSD_JObjGetNext(g_marioCoinModel->GetFirstChildJObj(0));
        GXChannel ch(jobj, HSD_JObjGetDObj(HSD_JObjGetNext(g_marioCoinModel->GetFirstChildJObj(0))), RENDER_XLU, 1);
        for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
            if (o->visible && o->mode == COIN_KIND_MARIO) {
                g_marioCoinModel->SetColorAlphaOnly(o->scale);
                ch.PushTransform(o->mtx);
            }
        }
    }
    {
        GXChannel ch(g_coinSparkleModel->GetRootJObj(),
                     HSD_JObjGetDObj(g_coinSparkleModel->GetRootJObj()), RENDER_XLU, 1);
        for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
            if (o->visible == 1 && o->state == COIN_COLLECT) {
                for (int i = 0; i < COIN_SPARKS; i++) {
                    CoinSpark *t = &o->sparks[i];
                    if (t->life >= 0.0f) {
                        Vec pos;
                        Matrix44 m;
                        Matrix44 sc;
                        float mtx[3][4];
                        float f = t->life / 10.0f;
                        PSVECAdd(&o->cur, &t->offset, &pos);
                        float scale = 1.5f - 0.8f * f;
                        float fade = 1.0f - f;
                        float alpha = fade * o->scale;
                        sc.SetScale(scale);
                        m.Identity();
                        m *= sc;
                        m.SetTranslation(pos.x, pos.y, pos.z);
                        Mtx4x4_TransposeTo4x3(&m, mtx);
                        g_coinSparkleModel->SetColorAlphaOnly(alpha);
                        ch.PushTransform(mtx);
                    }
                }
            }
        }
    }
}

void CoinRows_CollectAll()
{
    for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
        if (o->state == COIN_RESPAWN_WAIT || o->state == COIN_RISE) {
            o->state = COIN_IDLE;
            o->scale = 1.0f;
            ReturnToRow(o);
        }
    }
}

void CoinSystem_RespawnWaitingCoins()
{
    for (Coin *o = g_coinRows; o < g_coinRows + g_coinRowCount; o++) {
        if (o->state == COIN_RESPAWN_WAIT) {
            o->state = COIN_RISE;
            o->scale = 0.0f;
            ReturnToRow(o);
        }
    }
}

/* Puts the coin back on its place in the row, at the start of a state. */
static void ReturnToRow(Coin *coin)
{
    coin->timer = 0.0f;
    coin->cur = coin->pos;
    coin->spin = 0.0f;
}
