/* cflags: -fno-gcse */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct {
    u8 pad0[0xC8];
    s32 fC8;
    u8 padCC[0x470 - 0xCC];
} CameraView;
extern s32 *hero_count_ptr;
extern char camera_blend_weights_short;
extern u8 D_2302E0[];

// Count down each timer by the step, clearing the slot's field; return 1 once all reached zero.
s32 view_blend_weights_fade_out(f32 step) {
    s32 done = 1;
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        f32 t;
        ((CameraView *)D_2302E0)[i].fC8 = 0;
        t = ((f32 *)&camera_blend_weights_short)[i] - step;
        ((f32 *)&camera_blend_weights_short)[i] = t;
        if (t <= 0.0f) {
            ((f32 *)&camera_blend_weights_short)[i] = 0.0f;
        } else {
            done = 0;
        }
    }
    return done;
}
