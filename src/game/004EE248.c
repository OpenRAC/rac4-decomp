/* cflags: -O2 -G8 */
#include "common.h"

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

extern Struct1D3F40 D_001D3F40;

void func_004EE370(void *, s32, u128 *, u128 *);
void func_004EE3F0(void *, s32, u128 *, u128 *, f32, f32);
void func_004EE4A8(void *, s32, u128 *, u128 *, f32, f32, f32);
void func_004EE5C0(Arg4EE248 *, u32, u8);

void func_004EE248(Arg4EE248 *arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    if ((arg3 >> 24) != 0) {
        s32 frame = (s32)arg7;
        s32 count = arg0->f10;
        f32 frac = arg7 - (f32)frame;
        void *p;

        arg1 = (arg1 << 4) + (u32)D_001D3F40.f10;
        arg2 = (arg2 << 4) + (u32)D_001D3F40.f14;
        p = arg0->f0 + frame * (count << 2);

        if (frac < 0.001f) {
            if (arg4 == 1.0f && arg5 == 1.0f) {
                func_004EE370(p, count, (u128 *)arg1, (u128 *)arg2);
            } else {
                func_004EE3F0(p, arg0->f10, (u128 *)arg1, (u128 *)arg2, arg4, arg5);
            }
        } else {
            func_004EE4A8(p, count, (u128 *)arg1, (u128 *)arg2, arg4, arg5, frac);
        }
        func_004EE5C0(arg0, arg3, arg0->f14);
    }
}
