#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_004078B0 (src/levels/shared/L01_004077C8.c, GPL-3.0), the same code in both games. */

extern char depth_probes[];
extern char depth_probes[];
extern char depth_probes[];
typedef struct {
    u8 pad0[16];
    f32 *ratio_out;
    u32 depth_threshold;
    u8 pad1[4];
    s32 w28;
    s16 h32;
    s16 h34;
    s16 width;
    s16 height;
    u8 pad2[8];
} DepthProbe;
/* Counts the depth values of a probe's rectangle that lie above its threshold and stores the
   fraction that do not, probably how much of a point is visible. */
void depth_probe_store_ratio(u32 *depths, s32 probe_index) {
    DepthProbe *probe = &((DepthProbe *)&depth_probes)[probe_index];
    s32 pixel_count = probe->width * probe->height;
    s32 above_count = 0;
    s32 i;
    for (i = 0; i < pixel_count; i++) {
        if (probe->depth_threshold < (depths[i] & 0xFFFFFF)) {
            above_count++;
        }
    }
    *(&((DepthProbe *)&depth_probes)[probe_index])->ratio_out = (f32)(pixel_count - above_count) / (f32)pixel_count;
}
