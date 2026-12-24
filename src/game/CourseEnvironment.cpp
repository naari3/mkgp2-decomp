#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
#pragma push
#pragma use_lmw_stmw on
#include "game/ObjectChainRenderPrivate.h"
#include "game/GameIds.h"
#include "game/JObjInline.h"
/* ASSUMED: a function the linker dropped. The file's pool starts with 0.0f
 * in front of the "jobj.h" strings, but ObjectChain_RenderInZRange reaches
 * the strings first. Something generated in front of it used 0.0f; its name
 * and body are not known. */
void ObjectChain_Unused(float *out) {
    *out = 0.0f;
}

/* fakematch (hand-expanded inlining): the four nested copies are the
 * compiler's own expansion of the function into itself, written out.
 * natural: the body once, the matrix through the jobj.h inline
 * (JObj_EvalIfDirtyAndGetMtxPtr as `inline`), and at the end
 *     HSD_JObj *next = Object_GetFirstChildJObj(obj, node);
 *     if (next) ObjectChain_RenderInZRange(cam, arg, next, obj, hi, lo);
 * That gives the same 265 instructions and the same inlining depth at every
 * level (assert + dirty test inline, then JObj_NeedsEval, JObj_EvalIfDirty,
 * JObj_EvalIfDirtyAndGetMtxPtr called), with r27 and r28 swapped between
 * `node` and the matrix pointer in the outermost level only (20 lines).
 * Reassigning `node` instead of `next` saves r26 as well (64 lines); the
 * order of the declarations, C or C++, and the accessor's return form do not
 * move the outer pair. Any extra node (`!= 0`, `const`) costs one level.
 * 12-24, colouring trace of the natural form: the saved registers go obj,
 * arg, cam, then the inner levels' temporaries (three take r28, two r27),
 * then the outer `mtx` (r27, the lowest one handed out that its neighbours
 * leave free), `next`, and `node` last (r28). For the target the outer
 * matrix pointer has to be coloured while only r28 is handed out, that is
 * ahead of the inner temporaries, so it is numbered above them here: a
 * named local of the outermost level cannot be. Tried without effect: the
 * pointer as a const local, the function compiled as C++, `next` const.
 * `node->mtx` read directly after an inline setup (no pointer local) and
 * the accessor repeated at each use change the size (267, 207, 311
 * instructions). */
void ObjectChain_RenderInZRange(ChainCamera *cam, void *arg, HSD_JObj *node, void *obj, float hi, float lo) {
    {
        ChainMtx *mtx;
        ChainVec pos;
        if (!node) __assert("jobj.h", 0x47c, "jobj");
        if (node && HSD_JObjMtxIsDirty(node)) HSD_JObjSetupMatrixSub(node);
        mtx = (ChainMtx *)((char *)node + 0x44);
        if (hi >= 0.0f) {
            pos.x = (*mtx)[0][3] - cam->eye.x;
            pos.y = (*mtx)[1][3] - cam->eye.y;
            pos.z = (*mtx)[2][3] - cam->eye.z;
            PSMTXMultVec(cam->view, &pos, &pos);
        } else {
            pos.z = hi - 1.0f;
            lo = hi - 2.0f;
        }
        if (lo <= pos.z && pos.z <= hi) {
            Object_BindMatrixSource(obj, *mtx, 0);
            Object_DriveAnimMatrix(obj);
            Object_RenderJObjTree(obj, 7);
        }
        node = Object_GetFirstChildJObj(obj, node);
        if (node) {
            {
                ChainMtx *mtx;
                ChainVec pos;
                if (!node) __assert("jobj.h", 0x47c, "jobj");
                if (node && JObj_NeedsEval(node)) HSD_JObjSetupMatrixSub(node);
                mtx = (ChainMtx *)((char *)node + 0x44);
                if (hi >= 0.0f) {
                    pos.x = (*mtx)[0][3] - cam->eye.x;
                    pos.y = (*mtx)[1][3] - cam->eye.y;
                    pos.z = (*mtx)[2][3] - cam->eye.z;
                    PSMTXMultVec(cam->view, &pos, &pos);
                } else {
                    pos.z = hi - 1.0f;
                    lo = hi - 2.0f;
                }
                if (lo <= pos.z && pos.z <= hi) {
                    Object_BindMatrixSource(obj, *mtx, 0);
                    Object_DriveAnimMatrix(obj);
                    Object_RenderJObjTree(obj, 7);
                }
                node = Object_GetFirstChildJObj(obj, node);
                if (node) {
                    {
                        ChainMtx *mtx;
                        ChainVec pos;
                        if (!node) __assert("jobj.h", 0x47c, "jobj");
                        JObj_EvalIfDirty(node);
                        mtx = (ChainMtx *)((char *)node + 0x44);
                        if (hi >= 0.0f) {
                            pos.x = (*mtx)[0][3] - cam->eye.x;
                            pos.y = (*mtx)[1][3] - cam->eye.y;
                            pos.z = (*mtx)[2][3] - cam->eye.z;
                            PSMTXMultVec(cam->view, &pos, &pos);
                        } else {
                            pos.z = hi - 1.0f;
                            lo = hi - 2.0f;
                        }
                        if (lo <= pos.z && pos.z <= hi) {
                            Object_BindMatrixSource(obj, *mtx, 0);
                            Object_DriveAnimMatrix(obj);
                            Object_RenderJObjTree(obj, 7);
                        }
                        node = Object_GetFirstChildJObj(obj, node);
                        if (node) {
                            {
                                ChainMtx *mtx;
                                ChainVec pos;
                                mtx = (ChainMtx *)JObj_EvalIfDirtyAndGetMtxPtr(node);
                                if (hi >= 0.0f) {
                                    pos.x = (*mtx)[0][3] - cam->eye.x;
                                    pos.y = (*mtx)[1][3] - cam->eye.y;
                                    pos.z = (*mtx)[2][3] - cam->eye.z;
                                    PSMTXMultVec(cam->view, &pos, &pos);
                                } else {
                                    pos.z = hi - 1.0f;
                                    lo = hi - 2.0f;
                                }
                                if (lo <= pos.z && pos.z <= hi) {
                                    Object_BindMatrixSource(obj, *mtx, 0);
                                    Object_DriveAnimMatrix(obj);
                                    Object_RenderJObjTree(obj, 7);
                                }
                                node = Object_GetFirstChildJObj(obj, node);
                                if (node) {
                                    ObjectChain_RenderInZRange(cam, arg, node, obj, hi, lo);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
#pragma pop
C_REGION_END
#pragma cplusplus reset

#pragma cplusplus on
#include "game/SceneFog.h"
#pragma push
#pragma use_lmw_stmw on
#include "game/types/text_word.h"
#include "game/types/size_t.h"
#include "game/CourseEnvironmentPrivate.h"
/* --- owned .rodata 0x802EAF10..0x802EB03A (tools/own_data.py) --- */
#pragma force_active on
#pragma force_active reset
/* --- owned .data 0x803F5CE8..0x803F60B4 (tools/own_data.py) --- */
#pragma force_active on
/* ZoneObject lists; the first word of a row is its kind and variant bytes
 * and the 16-bit slot (always 0 here). */
extern "C" void *g_courseZoneObjectLists[243] = {
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)"test_course_ph_pos_a_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)"test_course_ph_pos_a_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)"test_course_ph_pos_a_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)"test_course_ph_pos_a_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)"test_course_ph_pos_b_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)"test_course_ph_pos_b_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)"test_course_ph_pos_b_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)"test_course_ph_pos_b_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)"test_course_ph_pos_c_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)"test_course_ph_pos_c_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)"test_course_ph_pos_c_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)"test_course_ph_pos_c_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(2, 0, 0, 0),
    (void *)"test_course_p_flower_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(0, 1, 0, 0),
    (void *)"test_course_kinopio_byebye_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)"test_course_kinopio_jump_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(0, 2, 0, 0),
    (void *)"test_course_kinopio_sit_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(4, 0, 0, 0),
    (void *)"test_course_f_ship_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(3, 0, 0, 0),
    (void *)"test_course_start_gate_joint",
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(5, 0, 0, 0),
    (void *)"test_course_coconut_joint",
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
#include "src/game/CourseEnvironment_tables.inc"
#pragma force_active reset

extern "C" {
struct HSD_JObj *ResolveJointByName(clNormal3D *, const char *);
#include "game/MemoryManager_Alloc.h"
extern int g_cupId, g_gameMode, g_longRoundFlag, g_reverseRoundFlag;
extern int g_courseObjectLap;
void DistanceSwitchList_Update(SwitchList *);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void TaskBucket_DrawGroup(clMapAnimManager *, int);
void *CObj_GetViewMatrix_Cached(struct clCamera *);
void PSMTXCopy(void *, void *);
void CObj_GetEyePosition(struct clCamera *, void *);
void clNormal3D_Exec(clNormal3D *);
unsigned char TaskBucket_UpdateGroup(clMapAnimManager *, int);
void JObj_Show(clNormal3D *, HSD_JObj *, unsigned int);
void JObj_Hide(clNormal3D *, HSD_JObj *, unsigned int);
void Occluder_FreeAll();
#include "game/clGame.h"
void TransparentDraw_RemoveByOwner(void *);
extern CourseSubsystem *g_specialFaceMesh;
void WarpDashMgr_Cleanup();
void ShadowAreaMgr_Destroy();
const char **GetJointNameTable();
const char *GetCourseModelFilename();
const char *GetCollisionBinFilename();
CourseObject *GetCourseObjectTable();
void *SceneDrawList_RegisterArchive(void *, int);
void clNormal3D_SetAnimLoop(clNormal3D *, float, int, float, float, float);
int strcmp(const char *, const char *);
void MapAnim_LoadCupGroup(clMapAnimManager *, const char *, int, void *);
#include "game/Terrain.h"
void clPlaneHitManager_Create(void *, int);
void Collision_RegisterSpecialFaces();
void *clMapEffect_CreateForCup(clNormal3D *, void *);
void Occluder_CollectFromJObj(HSD_JObj *);
struct HSD_JObj *Archive_GetRootJObj(clNormal3D *);
unsigned long long OSGetTime();
#include "game/Debug.h"
int ShadowTree_GetJObjCount(void *);
int ShadowTree_GetDObjCount(void *);
void WarpDashMgr_GetOrCreate(int, unsigned char, bool, int);
void *CourseVariantTableLookup();
void ShadowAreaMgr_GetOrCreate(void *);
extern void *const g_specialFaceGroupsByCup[][2];
extern int g_bboxNodeCount, g_bboxEntryCount;
}
void *operator new(size_t);

/* The direction of the round, from the reverse flag. As an enum the
 * conditional and the comparison with it are each turned into 0/1 by the
 * compiler (`neg; or; srwi` twice in Load), which an int or bool helper
 * folds into one test (docs/thread_tips.md). */
enum RoundDirection { ROUND_FORWARD, ROUND_REVERSE };
static inline RoundDirection GetRoundDirection() {
    return g_reverseRoundFlag != 0 ? ROUND_REVERSE : ROUND_FORWARD;
}

#include "game/types/ScopedTimer.h"

#include "game/JObjEvalInline.h"

extern "C" {
void CourseEnvironment::RenderSubsystemPass4_Timed() {
    ScopedTimer timer(0x21);
    if (this->subsystem) this->subsystem->Render(4);
}
void CourseEnvironment::RenderSubsystemPass2_Timed() {
    ScopedTimer timer(0x21);
    if (this->subsystem) this->subsystem->Render(2);
}

void CourseEnvironment::RenderObjects() {
    int i;
    for (i = 0; i < 8; ++i) {
        if (this->renderers[i]) this->renderers[i]->Cull();
    }
    if (this->objectManager) DistanceSwitchList_Update(this->objectManager);
    if (this->joint48) HSD_JObjSetFlags(this->joint48, JOBJ_HIDDEN);
    if (this->models[0]) {
        if (this->joint28 && this->joint2C) {
            this->models[0]->RenderJObjEx(this->joint28, 7);
            if (this->subsystem) this->subsystem->Render(1);
            this->models[0]->RenderJObjEx(this->joint2C, 7);
        } else {
            Object_RenderJObjTree(this->models[0], 7);
            if (this->subsystem) this->subsystem->Render(1);
        }
    }
    if (this->joint48) {
        SceneFog_Disable();
        HSD_JObjClearFlags(this->joint48, JOBJ_HIDDEN);
        this->models[0]->RenderJObjEx(this->joint48, 7);
        SceneFog_Apply();
    }
    if (this->objects) {
        for (int j = 0; this->objects[j].filename; ++j) {
            CourseObject *o = &this->objects[j];
            if (o->model && o->joint) {
                HSD_JObj *joint = Object_GetFirstChildJObj(o->model, o->joint);
                if (joint) {
                    o = &this->objects[j];
                    ObjectChain_RenderInZRange((ChainCamera *)this, (void *)o->mode, joint, o->model, o->nearZ, o->farZ);
                }
            }
        }
    }
    if (this->zones) {
        for (i = 0; i < 32; ++i) {
            CourseZoneSlot *s = &this->slots[i];
            if (s->references && s->model) {
                HSD_JObj *joint = Object_GetFirstChildJObj(s->model, s->joint);
                if (joint) ObjectChain_RenderInZRange((ChainCamera *)this, 0, joint, s->model, -1.0f, -1.0f);
                TaskBucket_DrawGroup(this->zoneManager, i);
            }
        }
    }
    if (this->effects) this->effects->Draw();
}

void CourseEnvironment::RenderObjects_Timed() {
    ScopedTimer timer(0x20);
    RenderObjects();
}
}

/* The byte result keeps the same conditional islands as the inline geometry test. */
static inline unsigned char InsideEdge(float ax, float az, float bx, float bz, float x, float z) {
    if ((bx - ax) * (z - az) - (bz - az) * (x - ax) > 0.0f) return 0;
    return 1;
}
static inline int InsideLastEdge(float ax, float az, float bx, float bz, float x, float z) {
    return (bx - ax) * (z - az) - (bz - az) * (x - ax) <= 0.0f;
}
extern "C" {
void CourseEnvironment::UpdateAndCullZones() {
    int i;
    PSMTXCopy(CObj_GetViewMatrix_Cached(GetCourseScene3D()), this->view);
    this->view[2][3] = 0.0f;
    this->view[1][3] = 0.0f;
    this->view[0][3] = 0.0f;
    CObj_GetEyePosition(GetCourseScene3D(), this->projection);
    for (i = 0; i < 8; ++i) if (this->models[i]) Object_DriveAnimMatrix(this->models[i]);
    if (this->secondaryModel) Object_DriveAnimMatrix(this->secondaryModel);
    if (g_gameMode != GAMEMODE_VS && this->objects) {
        for (int j = 0; this->objects[j].filename; ++j) {
            if (this->objects[j].model) clNormal3D_Exec(this->objects[j].model);
        }
    }
    if (this->zoneVisibility) this->zoneVisibility->Update();
    if (this->effects) this->effects->Update();
    if (this->subsystem) this->subsystem->Update();
    if (this->zones) {
        float camera[3];
        CObj_GetEyePosition(GetCourseScene3D(), camera);
        for (int reset = 0; reset < 32; ++reset) {
            CourseZoneSlot *s = &this->slots[reset];
            if (!s->filename && s->model) {
                if (s->references == 100) s->references = 0;
                else if (s->references > 100) s->references = 100;
            }
            s->references = 0;
        }
        ZoneObject *objects;
        int zoneOffset;
        CourseZone *z;
        for (zoneOffset = 0; (z = (CourseZone *)((char *)this->zones + zoneOffset))->kind != -1; zoneOffset += sizeof(CourseZone)) {
            int kind = z->kind;
            objects = z->objects;
            if (kind) {
                if (!InsideEdge(z->x0, z->z0, z->x1, z->z1, camera[0], camera[2])) continue;
                if (!InsideEdge(z->x1, z->z1, z->x2, z->z2, camera[0], camera[2])) continue;
                if (!InsideEdge(z->x2, z->z2, z->x3, z->z3, camera[0], camera[2])) continue;
                if (!((unsigned char)InsideLastEdge(z->x3, z->z3, z->x0, z->z0, camera[0], camera[2]) > 0)) continue;
                if (kind == 2) break;
            }
            if (objects) {
                for (; objects->kind != -1; ++objects) {
                    if (objects->variant == -1 || objects->variant == g_courseObjectLap)
                        ++this->slots[objects->slot].references;
                }
            }
        }
        for (i = 0; i < 32; ++i) {
            CourseZoneSlot *s = &this->slots[i];
            if (s->references) {
                if (s->filename) {
                    if (s->model && !TaskBucket_UpdateGroup(this->zoneManager, i)) clNormal3D_Exec(s->model);
                } else if (s->joint) {
                    if (s->references == 100) JObj_Hide(this->models[0], s->joint, JOBJ_HIDDEN);
                    else if (s->references < 100) JObj_Show(this->models[0], s->joint, JOBJ_HIDDEN);
                }
            }
        }
    }
}
void CourseEnvironment::UpdateAndCullZones_Timed() {
    ScopedTimer timer(0x1F);
    UpdateAndCullZones();
}
HSD_JObj *CourseEnvironment::ResolveJointInSlot0(const char *name) {
    if (this->models[0]) return ResolveJointByName(this->models[0], name);
    return 0;
}

static inline void PrintRendererStatistics(const char *format, CourseEnvironment *self, int (*count)(void *), int elementSize) {
    DebugPrintf(format, count(self->renderers[0]), count(self->renderers[0]) * elementSize);
}

int CourseEnvironment::Load(int course) {
    const char *strings = "test_course_ph_pos_a_joint";
    ZoneObject *o;
    /* The zone and object tables (CourseEnvironment_tables.inc) are read
     * through this one pool base: naming each table makes the compiler
     * load every address separately (tried 12-23, Load then differs). */
    char *tables = (char *)g_courseZoneObjectLists;
    CourseEnvironment *slotOwner;
    const char **names;
    int j;
    CourseEnvironment *nextSlot;
    int used;
    int k;
    if (course < 0 || course >= 17) return 0;
    names = GetJointNameTable();
    if (GetCourseModelFilename()) this->models[0] = new clNormal3D(GetCourseModelFilename(), 0);
    ProcessSystemTick(0);
    this->archive = new clRom(GetCollisionBinFilename());
    this->archiveRegistration = SceneDrawList_RegisterArchive(this->archive, 4);
    if (g_cupId == CUP_PC) this->objects = GetCourseObjectTable();
    else if (g_cupId == CUP_RB) this->objects = GetCourseObjectTable();
    else if (g_gameMode != GAMEMODE_VS) this->objects = GetCourseObjectTable();
    else this->objects = (CourseObject *)(tables + 0x1790); /* g_courseObjects_vs */
    if (this->objects) {
        for (int i = 0; this->objects[i].filename; ++i) {
            ProcessSystemTick(0);
            this->objects[i].model = new clNormal3D(this->objects[i].filename, 0);
            this->objects[i].joint = ResolveJointByName(this->models[0], this->objects[i].jointName);
            if (this->objects[i].model && g_gameMode != GAMEMODE_VS)
                clNormal3D_SetAnimLoop(this->objects[i].model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
    }
    ProcessSystemTick(0);
    this->zoneManager = new clMapAnimManager;
    ProcessSystemTick(0);
    if (g_cupId == CUP_YI || g_cupId == CUP_DN || g_cupId == CUP_YI_CHALLENGE) {
        if (g_cupId == CUP_DN) {
            if (!g_longRoundFlag) {
                if (!g_reverseRoundFlag) this->zones = (CourseZone *)(tables + 0x1330); /* g_courseZones_DN_short */
                else this->zones = (CourseZone *)(tables + 0x13D0); /* g_courseZones_DN_short_reverse */
            } else if (g_gameMode != GAMEMODE_VS) {
                if (!g_reverseRoundFlag) this->zones = (CourseZone *)(tables + 0x1470); /* g_courseZones_DN_long */
                else this->zones = (CourseZone *)(tables + 0x1538); /* g_courseZones_DN_long_reverse */
            } else {
                if (!g_reverseRoundFlag) this->zones = (CourseZone *)(tables + 0x1600); /* g_courseZones_DN_long_vs */
                else this->zones = (CourseZone *)(tables + 0x16C8); /* g_courseZones_DN_long_vs_reverse */
            }
        }
        if (g_cupId == CUP_YI) {
            if (!g_longRoundFlag) {
                if (!g_reverseRoundFlag) this->zones = (CourseZone *)(tables + 0x738); /* g_courseZones_YI_short */
                else this->zones = (CourseZone *)(tables + 0x8A0); /* g_courseZones_YI_short_reverse */
            } else {
                if (!g_reverseRoundFlag) this->zones = (CourseZone *)(tables + 0xA08); /* g_courseZones_YI_long */
                else this->zones = (CourseZone *)(tables + 0xC38); /* g_courseZones_YI_long_reverse */
            }
        }
        if (g_cupId == CUP_YI_CHALLENGE) this->zones = (CourseZone *)(tables + 0x738); /* g_courseZones_YI_short */
        used = 0;
        nextSlot = this;
        CourseZone *zone;
        for (j = 0; (zone = (CourseZone *)((char *)this->zones + j))->kind != -1; j += sizeof(CourseZone)) {
            if (!zone->objects) continue;
            o = zone->objects;
            slotOwner = nextSlot;
            for (; o->kind != -1; ++o) {
                for (k = 0; k < used; ++k) {
                    if (o->kind == 0) {
                        if (this->slots[k].filename && !strcmp(o->filename, this->slots[k].filename) &&
                            !strcmp(o->jointName, this->slots[k].jointName)) {
                            o->slot = k; break;
                        }
                    } else if (o->kind == 1) {
                        if (!this->slots[k].filename && !strcmp(o->jointName, this->slots[k].jointName)) {
                            o->slot = k; break;
                        }
                    }
                }
                if (k == used) {
                    CourseZoneSlot *slot = &slotOwner->slots[0];
                    if (o->kind == 0) {
                        slot->filename = o->filename;
                        slot->jointName = o->jointName;
                        slot->model = new clNormal3D(slot->filename, 0);
                        slot->joint = ResolveJointByName(this->models[0], slot->jointName);
                        slot->references = 0;
                        if (slot->model)
                            clNormal3D_SetAnimLoop(slot->model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
                    } else {
                        slot->filename = 0;
                        slot->jointName = o->jointName;
                        slot->model = 0;
                        slot->joint = ResolveJointByName(this->models[0], slot->jointName);
                        slot->references = 0;
                        if (slot->joint) JObj_Hide(this->models[0], slot->joint, JOBJ_HIDDEN);
                    }
                    MapAnim_LoadCupGroup(this->zoneManager, slot->filename, used, slot->model);
                    o->slot = used;
                    slotOwner = (CourseEnvironment *)((char *)slotOwner + 0x14);
                    nextSlot = (CourseEnvironment *)((char *)nextSlot + 0x14);
                    ++used;
                }
            }
        }
    } else this->zones = 0;
    ProcessSystemTick(0);
    this->joint0 = ResolveJointByName(this->models[0], names[0]);
    this->joint4 = ResolveJointByName(this->models[0], names[1]);
    this->joint8 = ResolveJointByName(this->models[0], names[2]);
    this->joint18 = ResolveJointByName(this->models[0], names[3]);
    this->joint1C = ResolveJointByName(this->models[0], names[4]);
    HSD_JObj *shortJoint = ResolveJointByName(this->models[0], names[5]);
    HSD_JObj *longJoint = ResolveJointByName(this->models[0], names[6]);
    this->joint28 = ResolveJointByName(this->models[0], names[9]);
    this->joint2C = ResolveJointByName(this->models[0], names[10]);
    this->joint30 = ResolveJointByName(this->models[0], names[11]);
    this->joint34 = ResolveJointByName(this->models[0], names[12]);
    this->joint38 = ResolveJointByName(this->models[0], names[14]);
    this->joint3C = ResolveJointByName(this->models[0], names[15]);
    this->joint40 = ResolveJointByName(this->models[0], names[16]);
    this->joint44 = ResolveJointByName(this->models[0], names[17]);
    if (names[13]) this->joint48 = ResolveJointByName(this->models[0], names[13]);
    if (!this->secondaryModel) { this->joint20 = 0; this->joint24 = 0; }
    else {
        this->joint20 = ResolveJointByName(this->secondaryModel, names[7]);
        this->joint24 = ResolveJointByName(this->secondaryModel, names[8]);
    }
    ProcessSystemTick(0);
    if (this->models[0]) {
        if (this->joint0) this->models[0]->SetFlags(0x4000000, this->joint0);
        if (!g_longRoundFlag) {
            if (this->joint4) this->models[0]->SetFlags(0x4000000, this->joint4);
            if (this->joint18) JObj_Show(this->models[0], this->joint18, JOBJ_HIDDEN);
            if (this->joint4) JObj_Show(this->models[0], this->joint4, JOBJ_HIDDEN);
            if (this->joint30) JObj_Show(this->models[0], this->joint30, JOBJ_HIDDEN);
            if (this->joint20) JObj_Show(this->secondaryModel, this->joint20, JOBJ_HIDDEN);
            if (this->joint1C) JObj_Hide(this->models[0], this->joint1C, JOBJ_HIDDEN);
            if (this->joint8) JObj_Hide(this->models[0], this->joint8, JOBJ_HIDDEN);
            if (this->joint34) JObj_Hide(this->models[0], this->joint34, JOBJ_HIDDEN);
            if (this->joint24) JObj_Hide(this->secondaryModel, this->joint24, JOBJ_HIDDEN);
            if (!g_reverseRoundFlag) {
                if (this->joint38) JObj_Show(this->models[0], this->joint38, JOBJ_HIDDEN);
                if (this->joint3C) JObj_Hide(this->models[0], this->joint3C, JOBJ_HIDDEN);
                if (this->joint40) JObj_Hide(this->models[0], this->joint40, JOBJ_HIDDEN);
                if (this->joint44) JObj_Hide(this->models[0], this->joint44, JOBJ_HIDDEN);
            } else {
                if (this->joint38) JObj_Hide(this->models[0], this->joint38, JOBJ_HIDDEN);
                if (this->joint3C) JObj_Hide(this->models[0], this->joint3C, JOBJ_HIDDEN);
                if (this->joint40) JObj_Show(this->models[0], this->joint40, JOBJ_HIDDEN);
                if (this->joint44) JObj_Hide(this->models[0], this->joint44, JOBJ_HIDDEN);
            }
        } else {
            if (this->joint8) this->models[0]->SetFlags(0x4000000, this->joint8);
            if (this->joint1C) JObj_Show(this->models[0], this->joint1C, JOBJ_HIDDEN);
            if (this->joint8) JObj_Show(this->models[0], this->joint8, JOBJ_HIDDEN);
            if (this->joint34) JObj_Show(this->models[0], this->joint34, JOBJ_HIDDEN);
            if (this->joint24) JObj_Show(this->secondaryModel, this->joint24, JOBJ_HIDDEN);
            if (this->joint18) JObj_Hide(this->models[0], this->joint18, JOBJ_HIDDEN);
            if (this->joint4) JObj_Hide(this->models[0], this->joint4, JOBJ_HIDDEN);
            if (this->joint30) JObj_Hide(this->models[0], this->joint30, JOBJ_HIDDEN);
            if (this->joint20) JObj_Show(this->secondaryModel, this->joint20, JOBJ_HIDDEN);
            if (!g_reverseRoundFlag) {
                if (this->joint38) JObj_Hide(this->models[0], this->joint38, JOBJ_HIDDEN);
                if (this->joint3C) JObj_Show(this->models[0], this->joint3C, JOBJ_HIDDEN);
                if (this->joint40) JObj_Hide(this->models[0], this->joint40, JOBJ_HIDDEN);
                if (this->joint44) JObj_Hide(this->models[0], this->joint44, JOBJ_HIDDEN);
            } else {
                if (this->joint38) JObj_Hide(this->models[0], this->joint38, JOBJ_HIDDEN);
                if (this->joint3C) JObj_Hide(this->models[0], this->joint3C, JOBJ_HIDDEN);
                if (this->joint40) JObj_Hide(this->models[0], this->joint40, JOBJ_HIDDEN);
                if (this->joint44) JObj_Show(this->models[0], this->joint44, JOBJ_HIDDEN);
            }
        }
    }
    ProcessSystemTick(0);
    this->collision = new CollisionFile(GetCollisionFilename());
    Collision_SetGlobalData(this->collision->collision, 0);
    ProcessSystemTick(0);
    clPlaneHitManager_Create(g_specialFaceGroupsByCup[g_cupId][g_longRoundFlag], 0);
    Collision_RegisterSpecialFaces();
    ProcessSystemTick(0);
    this->zoneVisibility = new ZoneVisibility(this->models[0]);
    this->effects = new clModelMgr(this->models[0]);
    if (this->effects) this->effects->zones = this->zoneVisibility;
    ProcessSystemTick(0);
    this->subsystem = (CourseSubsystem *)clMapEffect_CreateForCup(this->models[0], this->zoneVisibility);
    ProcessSystemTick(0);
    this->objectManager = new SwitchList(this->models[0]);
    if (this->models[0]) {
        if (!g_longRoundFlag) Occluder_CollectFromJObj(shortJoint); else Occluder_CollectFromJObj(longJoint);
        JObj_Hide(this->models[0], shortJoint, JOBJ_HIDDEN);
        JObj_Hide(this->models[0], longJoint, JOBJ_HIDDEN);
    }
    ProcessSystemTick(0);
    OSGetTime();
    if (this->models[0]) this->renderers[0] = new Caster(Archive_GetRootJObj(this->models[0]), 1);
    if (this->secondaryModel) this->secondaryRenderer = new Caster(Archive_GetRootJObj(this->secondaryModel), 1);
    OSGetTime();
    DebugPrintf("Octree\n");
    DebugPrintf(strings + 0x540, g_bboxNodeCount, g_bboxNodeCount * 64);
    DebugPrintf(strings + 0x55C, g_bboxEntryCount, g_bboxEntryCount * 28);
    DebugPrintf(strings + 0x578);
    PrintRendererStatistics(strings + 0x588, this, ShadowTree_GetJObjCount, 0x88);
    PrintRendererStatistics(strings + 0x5A4, this, ShadowTree_GetDObjCount, 0x18);
    WarpDashMgr_GetOrCreate(g_cupId, (unsigned char)!g_longRoundFlag, GetRoundDirection() != ROUND_FORWARD, 0);
    if (g_gameMode == GAMEMODE_TA) WarpDashMgr_GetOrCreate(g_cupId, (unsigned char)!g_longRoundFlag, GetRoundDirection() != ROUND_FORWARD, 1);
    ProcessSystemTick(0);
    ShadowAreaMgr_GetOrCreate(CourseVariantTableLookup());
    return 1;
}

void CourseEnvironment::ZeroInit() {
    this->objects = 0; this->secondaryModel = 0;
    this->joint0 = 0; this->joint4 = 0; this->joint8 = 0;
    this->joint18 = 0; this->joint1C = 0; this->joint20 = 0; this->joint24 = 0;
    this->secondaryRenderer = 0; this->zoneVisibility = 0; this->effects = 0;
    this->subsystem = 0; this->objectManager = 0;
    this->joint28 = 0; this->joint2C = 0; this->joint48 = 0;
    this->unused378 = 0;
    for (int i = 0; i < 8; ++i) { this->models[i] = 0; this->renderers[i] = 0; }
    this->zones = 0;
    for (int j = 0; j < 32; ++j) {
        this->slots[j].references = 0;
        this->slots[j].filename = 0;
        this->slots[j].jointName = 0;
        this->slots[j].model = 0;
        this->slots[j].joint = 0;
    }
}

CourseEnvironment::~CourseEnvironment() {
    Occluder_FreeAll();
    for (int i = 0; i < 8; ++i) {
        if (this->renderers[i]) delete this->renderers[i];
        this->renderers[i] = 0;
    }
    if (this->secondaryRenderer) delete this->secondaryRenderer;
    this->secondaryRenderer = 0;
    if (this->zoneVisibility) delete this->zoneVisibility;
    this->zoneVisibility = 0;
    if (this->effects) delete this->effects;
    this->effects = 0;
    ProcessSystemTick(0);
    if (this->subsystem) { if (this->subsystem) this->subsystem->Destroy(1); }
    this->subsystem = 0;
    if (this->objectManager) delete this->objectManager;
    this->objectManager = 0;
    ProcessSystemTick(0);
    if (this->zoneManager) delete this->zoneManager;
    this->zoneManager = 0;
    for (int j = 0; j < 8; ++j) {
        if (this->models[j]) delete this->models[j];
        this->models[j] = 0;
    }
    if (this->secondaryModel) delete this->secondaryModel;
    this->secondaryModel = 0;
    delete this->collision; this->collision = 0;
    ProcessSystemTick(0);
    if (this->objects) {
        for (int k = 0; this->objects[k].filename; ++k) {
            if (this->objects[k].model) delete this->objects[k].model;
            this->objects[k].model = 0;
        }
    }
    ProcessSystemTick(0);
    TransparentDraw_RemoveByOwner(this->archiveRegistration);
    delete this->archive; this->archive = 0;
    if (g_specialFaceMesh) g_specialFaceMesh->Destroy(1);
    g_specialFaceMesh = 0;
    WarpDashMgr_Cleanup(); ShadowAreaMgr_Destroy();
    ProcessSystemTick(0);
    for (int l = 0; l < 32; ++l) {
        if (this->slots[l].model) delete this->slots[l].model;
        this->slots[l].model = 0;
    }
    ProcessSystemTick(0);
}
}

#include "game/clMapEffect.h"

extern "C" {
CourseEnvironment::CourseEnvironment() {
    ZeroInit();
    if (g_cupId >= 0) Load(g_cupId);
}
}
#pragma pop

