/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 130/276 (47 words differ). Quadword spills and scalar loads replace the register extraction,
 * and the stack frame, load scheduling, and handle-check delay slots differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004A15B8 nonmatching/pal/l15_control_level/func_L15_004A15B8.c --diff
 */
#include "overlay_asset_entry.h"

typedef union { OverlayAssetVector q; f32 f[4]; } Vec;

typedef struct Obj Obj;
extern void func_0046BDD0(Obj *);
extern f32 func_00454208(f32, f32);
extern void func_00473A88(Obj *, u8, s32);
extern u8 *D_L15_00222794;
extern u8 *D_L15_002942C0[];

/* If both handles are live, initialize timing and set the heading from their positions. */
void func_L15_004A15B8(u8 *obj) {
    u8 *state;
    s32 slot;
    s32 which;
    u8 *here;
    u8 *there;
    Vec a;
    Vec b;
    u8 *timing;
    u8 *flag;
    s32 i;

    state = *(u8 **)(obj + 0xAC);
    timing = state + 0x50;
    if (*(s32 *)(state + 0x194) == -1 || *(s32 *)(state + 0x190) == -1) {
        func_0046BDD0((Obj *)obj);
        return;
    }
    if (*(s32 *)(timing + 4) < 2) {
        *(s32 *)(timing + 4) = 20;
        *(f32 *)(state + 0x50) = (f32)*(s32 *)(state + 0x54);
    }
    /* Retail starts the countdown at zero, so the loop runs once. */
    flag = state + 0x58;
    for (i = 0; i >= 0; i--, flag++) {
        if (*flag == 0)
            *flag = 1;
    }
    which = *(s32 *)(state + 0x190);
    slot = *(s32 *)(state + 0x194);
    there = D_L15_002942C0[which];
    here = (u8 *)((u32)D_L15_00222794 + ((u32)slot << 8));
    a.q = *(OverlayAssetVector *)(here + 0x10);
    b.q = *(OverlayAssetVector *)(there + 0x10);
    *(f32 *)(state + 0x198) = func_00454208(b.f[0] - a.f[0], b.f[1] - a.f[1]);
    *(u32 *)(state + 0x1A8) = 0xFFFFFFFF;
    func_00473A88((Obj *)obj, 1, -1);
}
