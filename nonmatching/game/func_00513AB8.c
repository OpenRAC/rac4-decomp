/* Not matching yet: BYTES 44/208 (11 words differ) (tools/try_func.py func_00513AB8 --diff). Not part of the build. */
/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2E0 - 0xB0];
    f32 height;
    u8 pad2E4[0x1E44 - 0x2E4];
    u16 counter;
} Obj;

extern vu0_q func_L00_005EC250(f32, f32);
extern f32 func_004725D8(f32, f32);
extern void func_00493040(f32 *, s32, s32, f32, f32);
extern s32 func_00472560(s32);

/* Counts frames and past the threshold spawns a ripple near the object, then restarts the count at random. */
void func_00513AB8(Obj *obj, s32 period, s32 threshold) {
    vu0_q pos;
    vu0_q jitter;

    obj->counter++;
    if (threshold < (s16)obj->counter) {
        jitter = func_L00_005EC250(-0.05f, 0.05f);
        pos = vu0_add_xyz(obj->position, jitter);
        pos = vu0_set_zf(pos, obj->height);
        func_00493040((f32 *)&pos, 0, -1, func_004725D8(0.4f, 0.6f), 5250.0f);
        obj->counter = func_00472560(period);
    }
}
