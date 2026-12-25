/* cflags: -O2 -G8 */
#include "common.h"
#include "names/resident_data.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 *f10;
    u128 *f14;
} Struct1D3F40;

typedef struct {
    u8 *f0;
    u8 pad4[0xC];
    s16 f10;
    u8 pad12[0x2];
    u8 f14;
} Arg4EE248;

extern Struct1D3F40 screen_info;

void func_004EE370(void *, s32, u128 *, u128 *);
void func_004EE3F0(void *, s32, u128 *, u128 *, f32, f32);
void func_004EE4A8(void *, s32, u128 *, u128 *, f32, f32, f32);
void func_004EE5C0(Arg4EE248 *, u32, u8);

/* Applies one frame of animated 4-byte data to two qword arrays at the given offsets: a plain
   copy, a scaled copy, or a blend with the next frame. Does nothing when the top byte of the
   third argument is 0. */
void func_004EE248(Arg4EE248 *anim, u32 arg1, u32 arg2, u32 arg3, f32 scale_a, f32 scale_b, f32 arg6, f32 time) {
    if ((arg3 >> 24) != 0) {
        s32 frame = (s32)time;
        s32 count = anim->f10;
        f32 fraction = time - (f32)frame;
        void *frame_data;

        arg1 = (arg1 << 4) + (u32)screen_info.f10;
        arg2 = (arg2 << 4) + (u32)screen_info.f14;
        frame_data = anim->f0 + frame * (count << 2);

        if (fraction < 0.001f) {
            if (scale_a == 1.0f && scale_b == 1.0f) {
                func_004EE370(frame_data, count, (u128 *)arg1, (u128 *)arg2);
            } else {
                func_004EE3F0(frame_data, anim->f10, (u128 *)arg1, (u128 *)arg2, scale_a, scale_b);
            }
        } else {
            func_004EE4A8(frame_data, count, (u128 *)arg1, (u128 *)arg2, scale_a, scale_b, fraction);
        }
        func_004EE5C0(anim, arg3, anim->f14);
    }
}
