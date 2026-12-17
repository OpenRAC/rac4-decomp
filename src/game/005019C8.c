/* cflags: @divpad */
#include "common.h"

extern void func_004571C0(f32 *a, f32 *b, s32 c);
extern void func_00501988(void);
f32 D_00220ACC = 0.0f;
f32 D_00220AC4 = 1.0f;
f32 D_00220AC8 = 1.0f;
f32 D_00220AD0 = 0.0f;
f32 D_00220AD4 = 0.0f;
f32 D_00220AD8 = 0.0f;
f32 D_00220AEC = 0.0f;
f32 D_00220AF0 = 0.0f;
f32 D_00220AFC = 1.0f;
f32 D_00220B00 = 1.0f;

/* Sets up the screen scale globals for mode 0 or 1, reads a pair of floats and stores them divided by D_00220AF0. */
void func_005019C8(s32 arg0) {
    f32 v[2];

    D_00220ACC = 0.0f;
    D_00220AC4 = 1.0f;
    D_00220AC8 = 1.0f;
    D_00220AD0 = 0.0f;
    switch (arg0) {
    case 0:
        D_00220AD4 = 512.0f;
        D_00220AD8 = 416.0f;
        D_00220AEC = D_00220AD4;
        D_00220AF0 = D_00220AD8;
        break;
    case 1:
        D_00220AD4 = 512.0f;
        D_00220AD8 = 448.0f;
        D_00220AEC = D_00220AD4;
        D_00220AF0 = D_00220AD8;
        break;
    }
    func_00501988();
    v[1] = v[0] = 0.0f;
    func_004571C0(&v[0], &v[1], 1);
    D_00220AFC = v[0] / D_00220AD8;
    D_00220B00 = (v[1] + v[0] * 0.5f) / D_00220AD8;
}
