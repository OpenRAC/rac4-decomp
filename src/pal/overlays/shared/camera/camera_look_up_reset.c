#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct { s32 w0; s32 w4; f32 distance; s32 weight; void *apply; } CameraLookUp;
typedef struct { u8 p0[0x400]; CameraLookUp p; u8 pad[0x470 - 0x400 - 0x14]; } E_524888;
extern E_524888 cameras[];
void camera_look_up_apply(s32 a0);

/* PAL: from rac3-decomp's func_L03_003DA010 */
void camera_look_up_reset(s32 i) {
    E_524888 *e = &cameras[i];
    CameraLookUp *p = &e->p;
    p->w4 = 0;
    e->p.w0 = 0;
    p->distance = 10000.0f;
    p->weight = 0;
    p->apply = ((void (*)(void))camera_look_up_apply);
}
