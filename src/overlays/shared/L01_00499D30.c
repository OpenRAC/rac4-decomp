/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    f32 f20[3];
    u8 pad2C[0xC];
    f32 f38;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *f24;
    u8 pad28[0x48];
    f32 f70;
    u8 pad74[0x38];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

/* Stretches the three axes of an object by its own factors, the largest of which goes into the size. */
void func_L01_00499D30(Moby *moby) {
    f32 scale[3];
    Vars *vars = moby->fAC;
    f32 x = vars->f20[0];
    f32 y = vars->f20[1];
    f32 z = vars->f20[2];
    f32 most;
    s32 i;

    most = x < y ? y : x;
    most = most < z ? z : most;
    for (i = 0; i < 3; i++) {
        f32 size = vars->f20[i] / most;
        vu0_q *axis = &moby->fC0[i];

        scale[i] = size;
        *axis = vu0_resize_at(axis, size);
    }
    moby->f70 = moby->f24->f24 * vars->f38 * most;
}
