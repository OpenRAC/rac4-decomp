#include "common.h"
/* Ported from rac3-decomp's func_L01_004078B0 (src/levels/shared/L01_004077C8.c, GPL-3.0), the same code in both games. */

extern char D_0023C030[];
extern char D_0023C030[];
extern char D_0023C030[];
typedef struct {
    u8 pad0[16];
    f32 *w16;
    u32 w20;
    u8 pad1[4];
    s32 w28;
    s16 h32;
    s16 h34;
    s16 h36;
    s16 h38;
    u8 pad2[8];
} DepthProbe;
/* Counts the depth values of a probe's rectangle that lie above its threshold and stores the
   fraction that do not, probably how much of a point is visible. */
void func_L00_005B2B30(u32 *depths, s32 probe_index) {
    DepthProbe *probe = &((DepthProbe *)&D_0023C030)[probe_index];
    s32 pixel_count = probe->h36 * probe->h38;
    s32 above_count = 0;
    s32 i;
    for (i = 0; i < pixel_count; i++) {
        if (probe->w20 < (depths[i] & 0xFFFFFF)) {
            above_count++;
        }
    }
    *(&((DepthProbe *)&D_0023C030)[probe_index])->w16 = (f32)(pixel_count - above_count) / (f32)pixel_count;
}
