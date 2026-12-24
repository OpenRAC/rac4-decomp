/* Not matching yet: SIZE ours 328 / disc 340 (tools/try_func.py func_0041CD18 --diff). Not part of the build. */
#include "vu0.h"

s32 D_0021E488 = 0;
extern s32 func_00472560(s32);
extern u8 *func_004932F0(vu0_q *, s32, s32, s32, s32, vu0_q, s32, f32, f32, f32);
extern void func_0046C978(void *, s32, void *);
extern void func_0041CB98(void *, s32, vu0_q, vu0_q, f32, f32);

/* Sets two end points of a beam record, spawns a particle at each and updates its two segments. */
void func_0041CD18(void *entity, u8 *out, vu0_q a, vu0_q b, vu0_q c, vu0_q d) {
    vu0_q buf;
    vu0_q zero = 0;
    *(vu0_q *)(out + 0x10) = a;
    *(vu0_q *)(out + 0x50) = c;
    func_004932F0(&a, 2, D_0021E488, 0, func_00472560(5), zero, 0, 0.4f, 0.4f, 0.0f);
    func_004932F0(&c, 2, D_0021E488, 0, func_00472560(5), zero, 0, 0.4f, 0.4f, 0.0f);
    func_0046C978(entity, 0, &buf);
    func_0041CB98(out, 0, a, b, 1.4f, 0.0f);
    func_0041CB98(out, 1, c, d, 1.4f, -0.25f);
}
