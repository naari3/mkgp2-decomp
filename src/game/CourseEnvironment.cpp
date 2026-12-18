#pragma cplusplus off
#pragma push
#pragma use_lmw_stmw on
#include "game/ObjectChainRenderPrivate.h"
static inline unsigned char ChainNeedsEval(HSD_JObj *j) {
    unsigned char result;
    if (!j) __assert("jobj.h", 0x25d, "jobj");
    result = 0;
    if (!(j->flags & 0x800000) && (j->flags & 0x40)) result = 1;
    return result;
}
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
 *     HSD_JObj *next = LinkedNode_GetField10_OrFallback(obj, node);
 *     if (next) ObjectChain_RenderInZRange(cam, arg, next, obj, hi, lo);
 * That gives the same 265 instructions and the same inlining depth at every
 * level (assert + dirty test inline, then JObj_NeedsEval, JObj_EvalIfDirty,
 * JObj_EvalIfDirtyAndGetMtxPtr called), with r27 and r28 swapped between
 * `node` and the matrix pointer in the outermost level only (20 lines).
 * Reassigning `node` instead of `next` saves r26 as well (64 lines); the
 * order of the declarations, C or C++, and the accessor's return form do not
 * move the outer pair. Any extra node (`!= 0`, `const`) costs one level. */
void ObjectChain_RenderInZRange(ChainCamera *cam, void *arg, HSD_JObj *node, void *obj, float hi, float lo) {
    {
        ChainMtx *mtx;
        ChainVec pos;
        if (!node) __assert("jobj.h", 0x47c, "jobj");
        if (node && ChainNeedsEval(node)) HSD_JObjSetupMatrixSub(node);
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
        node = LinkedNode_GetField10_OrFallback(obj, node);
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
                node = LinkedNode_GetField10_OrFallback(obj, node);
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
                        node = LinkedNode_GetField10_OrFallback(obj, node);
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
                                node = LinkedNode_GetField10_OrFallback(obj, node);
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
#pragma cplusplus reset

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
#include "game/types/text_word.h"
#include "game/types/size_t.h"
#include "game/CourseEnvironmentPrivate.h"
/* --- owned .rodata 0x802EAF10..0x802EB03A (tools/own_data.py) --- */
#pragma force_active on
extern "C" const char lbl_802EAF10[] = "test_course_ph_pos_a_joint";
extern "C" const char lbl_802EAF2C[] = "test_course_ph_pos_b_joint";
extern "C" const char lbl_802EAF48[] = "test_course_ph_pos_c_joint";
extern "C" const char lbl_802EAF64[] = "test_course_p_flower_joint";
extern "C" const char lbl_802EAF80[] = "test_course_kinopio_byebye_joint";
extern "C" const char lbl_802EAFA4[] = "test_course_kinopio_jump_joint";
extern "C" const char lbl_802EAFC4[] = "test_course_kinopio_sit_joint";
extern "C" const char lbl_802EAFE4[] = "test_course_f_ship_joint";
extern "C" const char lbl_802EB000[] = "test_course_start_gate_joint";
extern "C" const char lbl_802EB020[] = "test_course_coconut_joint";
#pragma force_active reset
/* --- owned .data 0x803F5CE8..0x803F60B4 (tools/own_data.py) --- */
#pragma force_active on
/* ZoneObject lists; the first word of a row is its kind and variant bytes
 * and the 16-bit slot (always 0 here). */
extern "C" void *CourseScene_Load_data_803F5CE8[243] = {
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
    (void *)&lbl_802EAF10,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)&lbl_802EAF10,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)&lbl_802EAF10,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)&lbl_802EAF10,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)&lbl_802EAF2C,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)&lbl_802EAF2C,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)&lbl_802EAF2C,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)&lbl_802EAF2C,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)&lbl_802EAF48,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 0, 0, 0),
    (void *)&lbl_802EAF48,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)&lbl_802EAF48,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(1, 1, 0, 0),
    (void *)&lbl_802EAF48,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(2, 0, 0, 0),
    (void *)&lbl_802EAF64,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(0, 1, 0, 0),
    (void *)&lbl_802EAF80,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)&lbl_802EAFA4,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(0, 2, 0, 0),
    (void *)&lbl_802EAFC4,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(4, 0, 0, 0),
    (void *)&lbl_802EAFE4,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(3, 0, 0, 0),
    (void *)&lbl_802EB000,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)TEXT_WORD(5, 0, 0, 0),
    (void *)&lbl_802EB020,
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
void __assert(const char *, int, const char *);
void HSD_JObjSetupMatrixSub(HSD_JObj *);
void *ResolveJointByName(void *, const char *);
void MemoryManager_TimedFree(void *);
extern int g_cupId, g_gameMode, g_longRoundFlag, g_reverseRoundFlag;
extern int g_courseObjectLap;
void Caster_Cull(void *);
void DistanceSwitchList_Update(SwitchList *);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void Object_RenderJObjEx(void *, HSD_JObj *, int);
void Object_RenderJObjTree(void *, int);
void SceneFog_Disable();
void SceneFog_Apply();
HSD_JObj *LinkedNode_GetField10_OrFallback(void *, HSD_JObj *);
void TaskBucket_DrawGroup(void *, int);
void clModelMgr_Draw(clModelMgr *);
void *GetCourseScene3D();
void *CObj_GetViewMatrix_Cached(void *);
void PSMTXCopy(void *, void *);
void CObj_GetEyePosition(void *, void *);
void Object_DriveAnimMatrix(void *);
void clNormal3D_Exec(void *);
void ZoneVisibility_Update(void *);
void clModelMgr_Update(clModelMgr *);
unsigned char TaskBucket_UpdateGroup(void *, int);
void JObj_Show(void *, HSD_JObj *, int);
void JObj_Hide(void *, HSD_JObj *, int);
void Occluder_FreeAll();
void Object_DtorWithGXSync(void *, int);
void ProcessSystemTick(int);
void TransparentDraw_RemoveByOwner(void *);
extern CourseSubsystem *g_specialFaceMesh;
void WarpDashMgr_Cleanup();
void ShadowAreaMgr_Destroy();
int CourseScene_Load(CourseEnvironmentView *, int);
void CourseEnvironment_ZeroInit(CourseEnvironmentView *);
const char **GetJointNameTable();
const char *GetCourseModelFilename();
const char *GetCollisionBinFilename();
const char *GetCollisionFilename();
CourseObject *GetCourseObjectTable();
void *SceneDrawList_RegisterArchive(void *, int);
void clNormal3D_SetScale(void *, float, int, float, float, float);
int strcmp(const char *, const char *);
void MapAnim_LoadCupGroup(void *, const char *, int, void *);
void clNormal3D_SetFlags(void *, unsigned int, HSD_JObj *);
void Collision_SetGlobalData(void *, int);
void clPlaneHitManager_Create(void *, int);
void Collision_RegisterSpecialFaces();
void *clMapEffect_CreateForCup(void *, void *);
void Occluder_CollectFromJObj(HSD_JObj *);
struct HSD_JObj *Archive_GetRootJObj(void *);
unsigned long long OSGetTime();
void DebugPrintf(const char *, ...);
int ShadowTree_GetJObjCount(void *);
int ShadowTree_GetDObjCount(void *);
void WarpDashMgr_GetOrCreate(int, unsigned char, bool, int);
void *CourseVariantTableLookup();
void ShadowAreaMgr_GetOrCreate(void *);
extern void *CourseScene_Load_rodata_80324B10[][2];
extern int g_bboxNodeCount, g_bboxEntryCount;
}
void *operator new(size_t);
void operator delete(void *);

static inline int IsReverseRound() { return g_reverseRoundFlag != 0; }

#include "game/types/ScopedTimer.h"

#include "game/JObjEvalInline.h"

extern "C" {
void Subsystem36c_DispatchPass4_Timed(CourseEnvironmentView *self) {
    ScopedTimer timer(0x21);
    if (self->subsystem) self->subsystem->Render(4);
}
void Subsystem36c_DispatchPass2_Timed(CourseEnvironmentView *self) {
    ScopedTimer timer(0x21);
    if (self->subsystem) self->subsystem->Render(2);
}

void CourseEnvironment_RenderObjects(CourseEnvironmentView *self) {
    int i;
    for (i = 0; i < 8; ++i) {
        if (self->renderers[i]) Caster_Cull(self->renderers[i]);
    }
    if (self->objectManager) DistanceSwitchList_Update(self->objectManager);
    if (self->joint48) HSD_JObjSetFlags(self->joint48, 0x10);
    if (self->models[0]) {
        if (self->joint28 && self->joint2C) {
            Object_RenderJObjEx(self->models[0], self->joint28, 7);
            if (self->subsystem) self->subsystem->Render(1);
            Object_RenderJObjEx(self->models[0], self->joint2C, 7);
        } else {
            Object_RenderJObjTree(self->models[0], 7);
            if (self->subsystem) self->subsystem->Render(1);
        }
    }
    if (self->joint48) {
        SceneFog_Disable();
        HSD_JObjClearFlags(self->joint48, 0x10);
        Object_RenderJObjEx(self->models[0], self->joint48, 7);
        SceneFog_Apply();
    }
    if (self->objects) {
        for (int j = 0; self->objects[j].filename; ++j) {
            CourseObject *o = &self->objects[j];
            if (o->model && o->joint) {
                HSD_JObj *joint = LinkedNode_GetField10_OrFallback(o->model, o->joint);
                if (joint) {
                    o = &self->objects[j];
                    ObjectChain_RenderInZRange((ChainCamera *)self, (void *)o->mode, joint, o->model, o->nearZ, o->farZ);
                }
            }
        }
    }
    if (self->zones) {
        for (i = 0; i < 32; ++i) {
            CourseZoneSlot *s = &self->slots[i];
            if (s->references && s->model) {
                HSD_JObj *joint = LinkedNode_GetField10_OrFallback(s->model, s->joint);
                if (joint) ObjectChain_RenderInZRange((ChainCamera *)self, 0, joint, s->model, -1.0f, -1.0f);
                TaskBucket_DrawGroup(self->zoneManager, i);
            }
        }
    }
    if (self->effects) clModelMgr_Draw(self->effects);
}

void CourseEnvironment_RenderObjects_Timed(CourseEnvironmentView *self) {
    ScopedTimer timer(0x20);
    CourseEnvironment_RenderObjects(self);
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
void CourseEnvironment_UpdateAndCullZones(CourseEnvironmentView *self) {
    int i;
    PSMTXCopy(CObj_GetViewMatrix_Cached(GetCourseScene3D()), self->view);
    self->view[2][3] = 0.0f;
    self->view[1][3] = 0.0f;
    self->view[0][3] = 0.0f;
    CObj_GetEyePosition(GetCourseScene3D(), self->projection);
    for (i = 0; i < 8; ++i) if (self->models[i]) Object_DriveAnimMatrix(self->models[i]);
    if (self->secondaryModel) Object_DriveAnimMatrix(self->secondaryModel);
    if (g_gameMode != 2 && self->objects) {
        for (int j = 0; self->objects[j].filename; ++j) {
            if (self->objects[j].model) clNormal3D_Exec(self->objects[j].model);
        }
    }
    if (self->zoneVisibility) ZoneVisibility_Update(self->zoneVisibility);
    if (self->effects) clModelMgr_Update(self->effects);
    if (self->subsystem) self->subsystem->Update();
    if (self->zones) {
        float camera[3];
        CObj_GetEyePosition(GetCourseScene3D(), camera);
        for (int reset = 0; reset < 32; ++reset) {
            CourseZoneSlot *s = &self->slots[reset];
            if (!s->filename && s->model) {
                if (s->references == 100) s->references = 0;
                else if (s->references > 100) s->references = 100;
            }
            s->references = 0;
        }
        ZoneObject *objects;
        int zoneOffset;
        CourseZone *z;
        for (zoneOffset = 0; (z = (CourseZone *)((char *)self->zones + zoneOffset))->kind != -1; zoneOffset += sizeof(CourseZone)) {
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
                        ++self->slots[objects->slot].references;
                }
            }
        }
        for (i = 0; i < 32; ++i) {
            CourseZoneSlot *s = &self->slots[i];
            if (s->references) {
                if (s->filename) {
                    if (s->model && !TaskBucket_UpdateGroup(self->zoneManager, i)) clNormal3D_Exec(s->model);
                } else if (s->joint) {
                    if (s->references == 100) JObj_Hide(self->models[0], s->joint, 0x10);
                    else if (s->references < 100) JObj_Show(self->models[0], s->joint, 0x10);
                }
            }
        }
    }
}
void CourseEnvironment_UpdateAndCullZones_Timed(CourseEnvironmentView *self) {
    ScopedTimer timer(0x1F);
    CourseEnvironment_UpdateAndCullZones(self);
}
void *CourseEnvironment_ResolveJointInSlot0(CourseEnvironmentView *self, const char *name) {
    if (self->models[0]) return ResolveJointByName(self->models[0], name);
    return 0;
}

static inline void PrintRendererStatistics(const char *format, CourseEnvironmentView *self, int (*count)(void *), int elementSize) {
    DebugPrintf(format, count(self->renderers[0]), count(self->renderers[0]) * elementSize);
}

#pragma push
#pragma opt_dead_assignments off
int CourseScene_Load(CourseEnvironmentView *self, int course) {
    const char *strings = lbl_802EAF10;
    ZoneObject *o;
    char *tables = (char *)CourseScene_Load_data_803F5CE8;
    CourseEnvironmentView *slotOwner;
    const char **names;
    int j;
    CourseEnvironmentView *nextSlot;
    int used;
    int k;
    if (course < 0 || course >= 17) return 0;
    names = GetJointNameTable();
    if (GetCourseModelFilename()) self->models[0] = new clNormal3D(GetCourseModelFilename(), 0);
    ProcessSystemTick(0);
    self->archive = new clRom(GetCollisionBinFilename());
    self->archiveRegistration = SceneDrawList_RegisterArchive(self->archive, 4);
    if (g_cupId == 4) self->objects = GetCourseObjectTable();
    else if (g_cupId == 6) self->objects = GetCourseObjectTable();
    else if (g_gameMode != 2) self->objects = GetCourseObjectTable();
    else self->objects = (CourseObject *)(tables + 0x1790);
    if (self->objects) {
        for (int i = 0; self->objects[i].filename; ++i) {
            ProcessSystemTick(0);
            self->objects[i].model = new clNormal3D(self->objects[i].filename, 0);
            self->objects[i].joint = (HSD_JObj *)ResolveJointByName(self->models[0], self->objects[i].jointName);
            if (self->objects[i].model && g_gameMode != 2)
                clNormal3D_SetScale(self->objects[i].model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
    }
    ProcessSystemTick(0);
    self->zoneManager = new clMapAnimManager;
    ProcessSystemTick(0);
    if (g_cupId == 7 || g_cupId == 8 || g_cupId == 15) {
        if (g_cupId == 8) {
            if (!g_longRoundFlag) {
                if (!g_reverseRoundFlag) self->zones = (CourseZone *)(tables + 0x1330);
                else self->zones = (CourseZone *)(tables + 0x13D0);
            } else if (g_gameMode != 2) {
                if (!g_reverseRoundFlag) self->zones = (CourseZone *)(tables + 0x1470);
                else self->zones = (CourseZone *)(tables + 0x1538);
            } else {
                if (!g_reverseRoundFlag) self->zones = (CourseZone *)(tables + 0x1600);
                else self->zones = (CourseZone *)(tables + 0x16C8);
            }
        }
        if (g_cupId == 7) {
            if (!g_longRoundFlag) {
                if (!g_reverseRoundFlag) self->zones = (CourseZone *)(tables + 0x738);
                else self->zones = (CourseZone *)(tables + 0x8A0);
            } else {
                if (!g_reverseRoundFlag) self->zones = (CourseZone *)(tables + 0xA08);
                else self->zones = (CourseZone *)(tables + 0xC38);
            }
        }
        if (g_cupId == 15) self->zones = (CourseZone *)(tables + 0x738);
        used = 0;
        nextSlot = self;
        CourseZone *zone;
        for (j = 0; (zone = (CourseZone *)((char *)self->zones + j))->kind != -1; j += sizeof(CourseZone)) {
            if (!zone->objects) continue;
            o = zone->objects;
            slotOwner = nextSlot;
            for (; o->kind != -1; ++o) {
                for (k = 0; k < used; ++k) {
                    if (o->kind == 0) {
                        if (self->slots[k].filename && !strcmp(o->filename, self->slots[k].filename) &&
                            !strcmp(o->jointName, self->slots[k].jointName)) {
                            o->slot = k; break;
                        }
                    } else if (o->kind == 1) {
                        if (!self->slots[k].filename && !strcmp(o->jointName, self->slots[k].jointName)) {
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
                        slot->joint = (HSD_JObj *)ResolveJointByName(self->models[0], slot->jointName);
                        slot->references = 0;
                        if (slot->model)
                            clNormal3D_SetScale(slot->model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
                    } else {
                        slot->filename = 0;
                        slot->jointName = o->jointName;
                        slot->model = 0;
                        slot->joint = (HSD_JObj *)ResolveJointByName(self->models[0], slot->jointName);
                        slot->references = 0;
                        if (slot->joint) JObj_Hide(self->models[0], slot->joint, 0x10);
                    }
                    MapAnim_LoadCupGroup(self->zoneManager, slot->filename, used, slot->model);
                    o->slot = used;
                    slotOwner = (CourseEnvironmentView *)((char *)slotOwner + 0x14);
                    nextSlot = (CourseEnvironmentView *)((char *)nextSlot + 0x14);
                    ++used;
                }
            }
        }
    } else self->zones = 0;
    ProcessSystemTick(0);
    self->joint0 = (HSD_JObj *)ResolveJointByName(self->models[0], names[0]);
    self->joint4 = (HSD_JObj *)ResolveJointByName(self->models[0], names[1]);
    self->joint8 = (HSD_JObj *)ResolveJointByName(self->models[0], names[2]);
    self->joint18 = (HSD_JObj *)ResolveJointByName(self->models[0], names[3]);
    self->joint1C = (HSD_JObj *)ResolveJointByName(self->models[0], names[4]);
    HSD_JObj *shortJoint = (HSD_JObj *)ResolveJointByName(self->models[0], names[5]);
    HSD_JObj *longJoint = (HSD_JObj *)ResolveJointByName(self->models[0], names[6]);
    self->joint28 = (HSD_JObj *)ResolveJointByName(self->models[0], names[9]);
    self->joint2C = (HSD_JObj *)ResolveJointByName(self->models[0], names[10]);
    self->joint30 = (HSD_JObj *)ResolveJointByName(self->models[0], names[11]);
    self->joint34 = (HSD_JObj *)ResolveJointByName(self->models[0], names[12]);
    self->joint38 = (HSD_JObj *)ResolveJointByName(self->models[0], names[14]);
    self->joint3C = (HSD_JObj *)ResolveJointByName(self->models[0], names[15]);
    self->joint40 = (HSD_JObj *)ResolveJointByName(self->models[0], names[16]);
    self->joint44 = (HSD_JObj *)ResolveJointByName(self->models[0], names[17]);
    if (names[13]) self->joint48 = (HSD_JObj *)ResolveJointByName(self->models[0], names[13]);
    if (!self->secondaryModel) { self->joint20 = 0; self->joint24 = 0; }
    else {
        self->joint20 = (HSD_JObj *)ResolveJointByName(self->secondaryModel, names[7]);
        self->joint24 = (HSD_JObj *)ResolveJointByName(self->secondaryModel, names[8]);
    }
    ProcessSystemTick(0);
    if (self->models[0]) {
        if (self->joint0) clNormal3D_SetFlags(self->models[0], 0x4000000, self->joint0);
        if (!g_longRoundFlag) {
            if (self->joint4) clNormal3D_SetFlags(self->models[0], 0x4000000, self->joint4);
            if (self->joint18) JObj_Show(self->models[0], self->joint18, 0x10);
            if (self->joint4) JObj_Show(self->models[0], self->joint4, 0x10);
            if (self->joint30) JObj_Show(self->models[0], self->joint30, 0x10);
            if (self->joint20) JObj_Show(self->secondaryModel, self->joint20, 0x10);
            if (self->joint1C) JObj_Hide(self->models[0], self->joint1C, 0x10);
            if (self->joint8) JObj_Hide(self->models[0], self->joint8, 0x10);
            if (self->joint34) JObj_Hide(self->models[0], self->joint34, 0x10);
            if (self->joint24) JObj_Hide(self->secondaryModel, self->joint24, 0x10);
            if (!g_reverseRoundFlag) {
                if (self->joint38) JObj_Show(self->models[0], self->joint38, 0x10);
                if (self->joint3C) JObj_Hide(self->models[0], self->joint3C, 0x10);
                if (self->joint40) JObj_Hide(self->models[0], self->joint40, 0x10);
                if (self->joint44) JObj_Hide(self->models[0], self->joint44, 0x10);
            } else {
                if (self->joint38) JObj_Hide(self->models[0], self->joint38, 0x10);
                if (self->joint3C) JObj_Hide(self->models[0], self->joint3C, 0x10);
                if (self->joint40) JObj_Show(self->models[0], self->joint40, 0x10);
                if (self->joint44) JObj_Hide(self->models[0], self->joint44, 0x10);
            }
        } else {
            if (self->joint8) clNormal3D_SetFlags(self->models[0], 0x4000000, self->joint8);
            if (self->joint1C) JObj_Show(self->models[0], self->joint1C, 0x10);
            if (self->joint8) JObj_Show(self->models[0], self->joint8, 0x10);
            if (self->joint34) JObj_Show(self->models[0], self->joint34, 0x10);
            if (self->joint24) JObj_Show(self->secondaryModel, self->joint24, 0x10);
            if (self->joint18) JObj_Hide(self->models[0], self->joint18, 0x10);
            if (self->joint4) JObj_Hide(self->models[0], self->joint4, 0x10);
            if (self->joint30) JObj_Hide(self->models[0], self->joint30, 0x10);
            if (self->joint20) JObj_Show(self->secondaryModel, self->joint20, 0x10);
            if (!g_reverseRoundFlag) {
                if (self->joint38) JObj_Hide(self->models[0], self->joint38, 0x10);
                if (self->joint3C) JObj_Show(self->models[0], self->joint3C, 0x10);
                if (self->joint40) JObj_Hide(self->models[0], self->joint40, 0x10);
                if (self->joint44) JObj_Hide(self->models[0], self->joint44, 0x10);
            } else {
                if (self->joint38) JObj_Hide(self->models[0], self->joint38, 0x10);
                if (self->joint3C) JObj_Hide(self->models[0], self->joint3C, 0x10);
                if (self->joint40) JObj_Hide(self->models[0], self->joint40, 0x10);
                if (self->joint44) JObj_Show(self->models[0], self->joint44, 0x10);
            }
        }
    }
    ProcessSystemTick(0);
    self->collision = new CollisionFile(GetCollisionFilename());
    Collision_SetGlobalData(self->collision->collision, 0);
    ProcessSystemTick(0);
    clPlaneHitManager_Create(CourseScene_Load_rodata_80324B10[g_cupId][g_longRoundFlag], 0);
    Collision_RegisterSpecialFaces();
    ProcessSystemTick(0);
    self->zoneVisibility = new ZoneVisibility(self->models[0]);
    self->effects = new clModelMgr(self->models[0]);
    if (self->effects) self->effects->zones = self->zoneVisibility;
    ProcessSystemTick(0);
    self->subsystem = (CourseSubsystem *)clMapEffect_CreateForCup(self->models[0], self->zoneVisibility);
    ProcessSystemTick(0);
    self->objectManager = new SwitchList(self->models[0]);
    if (self->models[0]) {
        if (!g_longRoundFlag) Occluder_CollectFromJObj(shortJoint); else Occluder_CollectFromJObj(longJoint);
        JObj_Hide(self->models[0], shortJoint, 0x10);
        JObj_Hide(self->models[0], longJoint, 0x10);
    }
    ProcessSystemTick(0);
    OSGetTime();
    if (self->models[0]) self->renderers[0] = new Caster(Archive_GetRootJObj(self->models[0]), 1);
    if (self->secondaryModel) self->secondaryRenderer = new Caster(Archive_GetRootJObj(self->secondaryModel), 1);
    OSGetTime();
    DebugPrintf("Octree\n");
    DebugPrintf(strings + 0x540, g_bboxNodeCount, g_bboxNodeCount * 64);
    DebugPrintf(strings + 0x55C, g_bboxEntryCount, g_bboxEntryCount * 28);
    DebugPrintf(strings + 0x578);
    PrintRendererStatistics(strings + 0x588, self, ShadowTree_GetJObjCount, 0x88);
    PrintRendererStatistics(strings + 0x5A4, self, ShadowTree_GetDObjCount, 0x18);
    WarpDashMgr_GetOrCreate(g_cupId, (unsigned char)!g_longRoundFlag, (unsigned char)IsReverseRound() > 0, 0);
    if (g_gameMode == 1) WarpDashMgr_GetOrCreate(g_cupId, (unsigned char)!g_longRoundFlag, (unsigned char)IsReverseRound() > 0, 1);
    ProcessSystemTick(0);
    ShadowAreaMgr_GetOrCreate(CourseVariantTableLookup());
    return 1;
}
#pragma pop

void CourseEnvironment_ZeroInit(CourseEnvironmentView *self) {
    self->objects = 0; self->secondaryModel = 0;
    self->joint0 = 0; self->joint4 = 0; self->joint8 = 0;
    self->joint18 = 0; self->joint1C = 0; self->joint20 = 0; self->joint24 = 0;
    self->secondaryRenderer = 0; self->zoneVisibility = 0; self->effects = 0;
    self->subsystem = 0; self->objectManager = 0;
    self->joint28 = 0; self->joint2C = 0; self->joint48 = 0;
    self->field378 = 0;
    for (int i = 0; i < 8; ++i) { self->models[i] = 0; self->renderers[i] = 0; }
    self->zones = 0;
    for (int j = 0; j < 32; ++j) {
        self->slots[j].references = 0;
        self->slots[j].filename = 0;
        self->slots[j].jointName = 0;
        self->slots[j].model = 0;
        self->slots[j].joint = 0;
    }
}

CourseEnvironmentView *CourseEnvironment_Dtor(CourseEnvironmentView *self, short flag) {
    if (self) {
        Occluder_FreeAll();
        for (int i = 0; i < 8; ++i) {
            if (self->renderers[i]) delete self->renderers[i];
            self->renderers[i] = 0;
        }
        if (self->secondaryRenderer) delete self->secondaryRenderer;
        self->secondaryRenderer = 0;
        if (self->zoneVisibility) delete self->zoneVisibility;
        self->zoneVisibility = 0;
        if (self->effects) delete self->effects;
        self->effects = 0;
        ProcessSystemTick(0);
        if (self->subsystem) { if (self->subsystem) self->subsystem->Destroy(1); }
        self->subsystem = 0;
        if (self->objectManager) delete self->objectManager;
        self->objectManager = 0;
        ProcessSystemTick(0);
        if (self->zoneManager) delete self->zoneManager;
        self->zoneManager = 0;
        for (int j = 0; j < 8; ++j) {
            if (self->models[j]) delete self->models[j];
            self->models[j] = 0;
        }
        if (self->secondaryModel) delete self->secondaryModel;
        self->secondaryModel = 0;
        delete self->collision; self->collision = 0;
        ProcessSystemTick(0);
        if (self->objects) {
            for (int k = 0; self->objects[k].filename; ++k) {
                if (self->objects[k].model) delete self->objects[k].model;
                self->objects[k].model = 0;
            }
        }
        ProcessSystemTick(0);
        TransparentDraw_RemoveByOwner(self->archiveRegistration);
        delete self->archive; self->archive = 0;
        if (g_specialFaceMesh) g_specialFaceMesh->Destroy(1);
        g_specialFaceMesh = 0;
        WarpDashMgr_Cleanup(); ShadowAreaMgr_Destroy();
        ProcessSystemTick(0);
        for (int l = 0; l < 32; ++l) {
            if (self->slots[l].model) delete self->slots[l].model;
            self->slots[l].model = 0;
        }
        ProcessSystemTick(0);
        if (flag > 0) MemoryManager_TimedFree(self);
    }
    return self;
}
}

#include "game/clMapEffect.h"

extern "C" {
CourseEnvironmentView *CourseEnvironment_Ctor(CourseEnvironmentView *self) {
    CourseEnvironment_ZeroInit(self);
    if (g_cupId >= 0) CourseScene_Load(self, g_cupId);
    return self;
}
}
#pragma pop

