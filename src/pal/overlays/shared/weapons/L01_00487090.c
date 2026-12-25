/* cflags: @divpad -ffast-math */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Point;

extern f32 D_0039D368[];
extern Point D_003A9D08[];
f32 D_00221BEC = 5.0f;

extern float sqrtf(float);

/* Fills D_0039D368 with the running length of the 23-point path D_003A9D08 (xy distance, divided by D_00221BEC) */
void func_L01_00487090(void *object)
{
    s32 i;
    f32 dx;
    f32 dy;
    f32 sq;
    f32 len;
    f32 step;

    D_0039D368[0] = 0.0f;
    for (i = 1; i < 23; i++) {
        dx = D_003A9D08[i].x - D_003A9D08[i - 1].x;
        dy = D_003A9D08[i].y - D_003A9D08[i - 1].y;
        sq = dx * dx + dy * dy;
        len = sqrtf(sq);
        step = len / D_00221BEC;
        D_0039D368[i] = D_0039D368[i - 1] + step;
    }
}
