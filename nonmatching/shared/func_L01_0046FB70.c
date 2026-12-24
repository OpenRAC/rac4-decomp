/* Not matching yet: SIZE ours 280 / disc 296 (tools/try_func.py func_L01_0046FB70 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
#include "vu0.h"
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) vu0_v4;
extern void func_0038D000(void *, void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_00382348(void *);
extern void func_L01_004C7D98_0032F3E0(void *, void *);
extern void func_L01_0040EE50_0032F3E0(void *, void *);

void func_L01_0046FB70(u8 *moby) {
    vu0_v4 aim_point, world_up, muzzle, offset;
    vu0_v4 inverse[3];
    u8 *vars;
    u8 *damage_record;
    u8 *target;

    vars = *(u8 **)(moby + 0x68);
    damage_record = func_00382348(*(void **)(vars + 0x64));
    func_L01_004C7D98_0032F3E0(moby + 0x10, &world_up);
    *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(vars + 0x64) + 0x10);
    if (damage_record != 0) {
        func_0038CE20(&offset, *(u8 **)(vars + 0x64) + 0xE0, *(f32 *)(damage_record + 0x10));
        vec_add_ab(&aim_point, &aim_point, &offset);
    }
    target = *(u8 **)(vars + 0x64);
    if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || !(*(u16 *)(target + 0x34) & 0x1000)) {
        moby[0x20] = 3;
        *(u8 **)(vars + 0x64) = 0;
    } else {
        func_003C2F58(moby, 0, &muzzle);
        vec_sub_ab(&offset, &aim_point, &muzzle);
        func_L01_0040EE50_0032F3E0(inverse, moby + 0xC0);
        func_0038D000(vars + 0x20, &offset, inverse);
    }
}
