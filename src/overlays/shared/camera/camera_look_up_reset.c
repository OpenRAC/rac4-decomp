#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { s32 w0; s32 w4; f32 distance; s32 weight; void *apply; } CameraLookUp;
typedef struct { u8 p0[0x400]; CameraLookUp p; u8 pad[0x470 - 0x400 - 0x14]; } PlayerCameraRecord;
extern PlayerCameraRecord cameras[];
extern void camera_look_up_apply(s32 a0);

/* from rac3-decomp's func_L03_003DA010 */
void camera_look_up_reset(s32 i) {
    PlayerCameraRecord *e = &cameras[i];
    CameraLookUp *p = &e->p;
    p->w4 = 0;
    p->w0 = 0;
    p->distance = 10000.0f;
    p->weight = 0;
    p->apply = camera_look_up_apply;
}
