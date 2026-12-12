/* cflags: @divpad */
#include "common.h"
#include "pal/difficulty.h"

typedef struct {
    u8 pad00[0x8];
    f32 divisor;
    u8 pad0C[0x18];
} RateEntry;

extern const RateEntry D_003B74C8[];
extern void func_0055EA58(u8 *object, s32 bone, u8 *out);
extern u8 *func_L05_0040C548(u8 *object, s32 arg1, u8 *pos, s32 flags, s32 arg4, s32 arg5, s32 arg6, f32 value);

/* Spawn from bone arg3 + 2 with a rate scaled by difficulty, tag the result and toggle vars+0x258. */
void func_L05_004DF3B8(u8 *moby, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 tag)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 pos[16];
    f32 rate;
    s32 value;
    s32 flags;
    u8 *spawned;

    *(s32 *)(vars + 0x258) = arg3;
    func_0055EA58(moby, arg3 + 2, pos);
    rate = D_003B74C8[D_0021DF64].divisor;
    value = (f32)vars[0x99] / rate;
    flags = 0x800;
    if (moby[0x20] == 6) {
        value = vars[0x98];
        flags = 1;
    }
    spawned = func_L05_0040C548(moby, arg1, pos, flags, arg2, 1, arg4, (f32)value);
    if (spawned != 0 && tag != 0xFFFFFFFF) {
        *(s32 *)(spawned + 0x90) = tag;
    }
    *(s32 *)(vars + 0x258) ^= 1;
}
