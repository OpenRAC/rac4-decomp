/* cflags: -fno-gcse */
#include "common.h"
#include "names/resident_data.h"
typedef struct {
    u8 pad0[0xC8];
    s32 fC8;
    u8 padCC[0x470 - 0xCC];
} Type1;
extern s32 *hero_count_ptr;
extern char D_222A50;
extern u8 D_2302E0[];

// Count down each timer by the step, clearing the slot's field; return 1 once all reached zero.
s32 func_L01_0054D320(f32 step) {
    s32 done = 1;
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        f32 t;
        ((Type1 *)D_2302E0)[i].fC8 = 0;
        t = ((f32 *)&D_222A50)[i] - step;
        ((f32 *)&D_222A50)[i] = t;
        if (t <= 0.0f) {
            ((f32 *)&D_222A50)[i] = 0.0f;
        } else {
            done = 0;
        }
    }
    return done;
}
