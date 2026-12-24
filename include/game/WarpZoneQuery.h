#ifndef GAME_WARPZONEQUERY_H
#define GAME_WARPZONEQUERY_H

/* The C-linkage warp zone manager getter and queries of WarpDashMgr.cpp, as defined there,
 * for callers that cannot include the C++ WarpDashMgr.h. */

struct WarpDashMgr;

#ifdef __cplusplus
extern "C" {
#endif

struct WarpDashMgr *WarpDashMgr_GetInstance(unsigned char id);
int WarpZone_FindContaining(struct WarpDashMgr *mgr, float x, float y, float z);
void WarpZone_CalcExitPosition(struct WarpDashMgr *mgr, int zone, float *ox, float *oy, float *oz,
                               float *speed, float x, float y, float z);
int WarpZone_FindContainingOBB(struct WarpDashMgr *mgr, float x, float y, float z);

#ifdef __cplusplus
}
#endif

#endif /* GAME_WARPZONEQUERY_H */
