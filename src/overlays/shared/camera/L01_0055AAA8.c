#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 f0;
    u8 f10[0x380];
    u8 f390[0xA8];
    f32 f438;
    u8 f43C[0x34];
} Type1;

typedef struct {
    u8 f0[0x2EFC];
    Type1 *f2EFC;
    u8 f2F00[0x2F0];
} Type2;

extern u8 func_L00_005B5030(void *arg0);
extern s32 segment_test_cone(u128 arg0, u128 arg1, f32 arg2, f32 arg3, u128 arg4, void *arg5);
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 current_view;
extern s32 *hero_count_ptr;
extern Type1 D_230280[];
extern u128 D_2301C0[];
extern s32 D_242140[];
extern Type2 D_368F60[];

/* Tests a line against the view cone of the current view, of the first camera, or of each hero's
   camera in split screen, and returns the first result other than -1 (-1 when it passes all of
   them by). */
s32 func_L01_0055AAA8(s32 unused_context, u128 from, u128 to, f32 arg3, f32 radius) {
    s32 i;
    s32 rv;
    Type2 *ptr;
    Type1 *p;

    if (func_L00_005B5030(D_242140)) {
        return segment_test_cone(from, to, radius, D_230280[current_view].f438, D_2301C0[0], &D_2301C0[2]);
    }
    if (D_0021E824 == 0 && D_0021E828 == 0) {
        return segment_test_cone(from, to, radius, D_230280[0].f438, D_230280[0].f0, D_230280[0].f390);
    }
    ptr = D_368F60;
    for (i = 0; i < *hero_count_ptr; i++, ptr = &D_368F60[i]) {
        p = ptr->f2EFC;
        rv = segment_test_cone(from, to, radius, p->f438, p->f0, p->f390);
        if (rv != -1) {
            return rv;
        }
    }
    return -1;
}
