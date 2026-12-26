/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    f32 axis_scales[3];
    u8 pad2C[0xC];
    f32 size_scale;
} SplashScaleVars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *class_data;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0x38];
    SplashScaleVars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

/* Stretches the three axes of an object by its own factors, the largest of which goes into the size. */
void splash_scale_axes(Moby *moby) {
    f32 scale[3];
    SplashScaleVars *vars = moby->pvars;
    f32 x = vars->axis_scales[0];
    f32 y = vars->axis_scales[1];
    f32 z = vars->axis_scales[2];
    f32 most;
    s32 i;

    most = x < y ? y : x;
    most = most < z ? z : most;
    for (i = 0; i < 3; i++) {
        f32 size = vars->axis_scales[i] / most;
        vu0_q *axis = &moby->basis[i];

        scale[i] = size;
        *axis = vu0_resize_at(axis, size);
    }
    moby->scale = moby->class_data->scale * vars->size_scale * most;
}
