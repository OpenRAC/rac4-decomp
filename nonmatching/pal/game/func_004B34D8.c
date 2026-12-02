/* Not matching yet. BYTES 38/220 (16 words differ).
 * Differing instruction offsets include 0x4, 0x8, 0xC, 0x10 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_004B34D8 nonmatching/pal/game/func_004B34D8.c --diff
 */
#include "common.h"

typedef struct {
    u32 state;
    u8 pad4[0x78];
    s32 timer;
    u8 pad80[4];
    s32 entryCount;
    u8 entries[0xD8];
    u8 started;
    u8 pad161[3];
    s32 gate;
} PalMenuFlow34D8;

extern s32 D_00221848;
extern PalMenuFlow34D8 D_003097A8;
extern f32 func_004760C0(f32 *value, f32 target, f32 fraction, f32 minimum);
extern s32 func_004A2798(s32 *group, s32 id);
extern s32 func_005052D0(s32 handle, f32 x, f32 y);
extern s32 func_005055E8(s32 handle, f32 *x, f32 *y);

/* Slide item 7's Y toward 0.23 while gate is set, then clear started and advance. */
void func_004B34D8(void) {
    f32 x;
    f32 y;

    if (D_003097A8.gate != 0) {
        func_005055E8(func_004A2798(&D_00221848, 7), &x, &y);
        if (func_004760C0(&y, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
            func_005052D0(func_004A2798(&D_00221848, 7), x, y);
            return;
        }
    }
    D_003097A8.started = 0;
    D_003097A8.state++;
}
