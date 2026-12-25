/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
typedef unsigned int u128_t __attribute__((mode(TI)));

typedef struct { u8 pad0[0x3C]; u8 f3C; } Rec;
extern Rec *func_00476690(void *);
extern void func_0047B320(void *, s32, u128_t, f32, f32, f32, f32, u8, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);

void func_0047B6A8(void *moby, s32 mask, u128_t vel, s32 c, s32 d, f32 x0, f32 x1, f32 x2, f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 life, s32 g, s32 h) STACK_ARGS;

/* Spawns particles on the moby (func_0047B320) with the default scale 1, unless its record is of type 2. */
void func_0047B6A8(void *moby, s32 mask, u128_t vel, s32 c, s32 d, f32 x0, f32 x1, f32 x2, f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 life, s32 g, s32 h) {
    Rec *rec = func_00476690(moby);

    if (rec != 0 && rec->f3C == 2) {
        return;
    }
    func_0047B320(moby, mask, vel, x1, x2, x3, x4, e, x5, x6, life, g, c, d, x0, 1.0f, 0, 0, h, 0);
}
