/* cflags: @divpad */
#include "common.h"
#include "pal/difficulty.h"

typedef struct {
    u8 pad00[0x8];
    f32 divisor;
    u8 pad0C[0x18];
} RateEntry;

extern const RateEntry D_L01_003BD588[];
extern void func_0046D258(u8 *object, s32 bone, u8 *out);
extern u8 *func_L05_0040D048(u8 *object, s32 arg1, u8 *pos, s32 flags, s32 arg4, s32 arg5, s32 arg6, f32 value);

/* Spawn from bone arg3 + 2 with a rate scaled by difficulty, tag the result and toggle vars+0x258. */
void func_L05_004E0F48(u8 *moby, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 tag)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 pos[16];
    f32 rate;
    s32 value;
    s32 flags;
    u8 *spawned;

    *(s32 *)(vars + 0x258) = arg3;
    func_0046D258(moby, arg3 + 2, pos);
    rate = D_L01_003BD588[D_0021DF64].divisor;
    value = (f32)vars[0x99] / rate;
    flags = 0x800;
    if (moby[0x20] == 6) {
        value = vars[0x98];
        flags = 1;
    }
    spawned = func_L05_0040D048(moby, arg1, pos, flags, arg2, 1, arg4, (f32)value);
    if (spawned != 0 && tag != 0xFFFFFFFF) {
        *(s32 *)(spawned + 0x90) = tag;
    }
    *(s32 *)(vars + 0x258) ^= 1;
}
