/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x2C];
    u8 f2C;
    u8 pad2D[0x43];
    f32 f70;
    u8 pad74[0x6C];
    vu0_q fE0;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *f3C;
} HitSlot;

extern HitSlot D_0023EEC0[];
extern s32 D_002224A0[2];
extern f32 D_0022250C;

extern void *func_00474DD0(Moby *, s32, s32);
extern vu0_q func_004FE080(vu0_q, f32);
extern vu0_q func_L01_0059EF68(void *, vu0_q, f32, f32, f32);
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_L01_00552B30(void *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_005A07A8(void *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_L01_005A0A30(Moby *, s32, s32);
extern void func_L00_005F08A0(Moby *);
extern void func_0046BDD0(Moby *);

/* Returns the hit this object took, if any. */
static __inline__ void *hit_on(Moby *moby) {
    if (moby->f2C == 0xFF || (&D_0023EEC0[0] + moby->f2C)->f3C != moby) {
        return NULL;
    }
    return func_00474DD0(moby, 0xFFFFFFF, 0);
}

/* When the object is hit: bursts and sparks at a point on each side of it, some debris, and the object is gone. */
void func_L15_003F8B80(Moby *moby) {
    if (hit_on(moby) != NULL) {
        vu0_q left[1], right[1];
        register f32 two __asm__("$f22") = 2.0f; /* FAKEMATCH: a pin; 2.0f and 4.0f live equally long, and the tie of global-alloc goes to the one that is loaded first. */
        vu0_q way = func_004FE080(vu0_neg_xyz(moby->fE0), 0.18333334f);

        left[0] = func_L01_0059EF68(moby, left[0], moby->f70 * 14.0f, 0.0f, moby->f70 * -4.5f);
        func_0041B500(left[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->f70 * 4.0f, 0.0f, 0.0f, two,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080,
                      0x808080, 0x808080, 0x808080, 0, 0, 0, way);
        func_L01_00552B30(D_002224A0, left[0], way, 0.7f, 0.16666667f, 0.0f, 30, 10, 100, 0x50A0A0, 0);
        right[0] = func_L01_0059EF68(moby, right[0], -moby->f70 * 14.0f, 0.0f, moby->f70 * -4.5f);
        func_0041B500(right[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->f70 * 4.0f, 0.0f, 0.0f, two,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080,
                      0x808080, 0x808080, 0x808080, 0, 0, 0, way);
        func_L01_00552B30(D_002224A0, right[0], way, 0.7f, 0.16666667f, 0.0f, 30, 10, 100, 0x50A0A0, 0);
        if (D_0022250C < 0.9f) {
            vu0_q push = vu0_scale_xyz(way, vu0_const_x(0x3E19999A));

            func_L01_005A07A8(moby, left[0], moby->f70 * 11.0f, 0x20, 1, push, 3.0f, moby->f70 * 5.0f,
                              moby->f70 * 10.0f, 0x50404040, NULL, 0xB4);
            func_L01_005A07A8(moby, right[0], moby->f70 * 11.0f, 0x20, 1, push, 3.0f, moby->f70 * 5.0f,
                              moby->f70 * 10.0f, 0x50404040, NULL, 0xB4);
        }
        func_004E1F90(0, 0, moby);
        func_L01_005A0A30(moby, 0x2668, 0);
        func_L00_005F08A0(moby);
        func_0046BDD0(moby);
    }
}
