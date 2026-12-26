#include "common.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));
extern void func_L00_005E8188(s32, u128, s32, s32, s32, s32, f32, f32, f32);
/* Calls a shared routine at the moby's position for the owner in moby+0xB8, with a quarter of
   one pvar size times the average of two pvar values. Probably applies the shot's blast. */
void splash_apply_blast(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    f32 y = *(f32 *)(vars + 0x24);
    f32 x = *(f32 *)(vars + 0x20);
    f32 quarter_size = *(f32 *)(vars + 0x38) * 0.25f;
    f32 average = (x + y) * 0.5f;
    func_L00_005E8188(*(s32 *)((u8 *)moby + 0xB8), *(u128 *)((u8 *)moby + 0x10),
                      1, 0, 1, 0, quarter_size * average,
                      *(f32 *)(vars + 0x3C), 1.0f);
}
