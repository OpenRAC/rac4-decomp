/* Not matching yet: SIZE ours 416 / disc 424 (tools/try_func.py func_L04_00401EA8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    vu0_q dir;
    u8 pad20[9];
    u8 speed;
    u8 pad2A[0x12];
    u8 *moby;
} HitRecord;

extern HitRecord D_0023EEC0[];
extern u8 *func_00474DD0(u8 *, s32, s32);
extern f32 func_004725D8(f32, f32);
extern u128 func_004FE080(u128, f32);
extern void func_0047B320(u8 *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32,
                          s32, s32, s32, s32);
extern void func_L04_00402050(u8 *);
extern void func_004E1F90(s32, s32, u8 *);
extern void func_0046BDD0(u8 *);



/* Bursts the moby with debris along the hit direction when a hit record points back at it. */
void func_L04_00401EA8(u8 *moby) {
    HitRecord *hit;
    f32 speed;

    if (moby[0x2C] == 0xFF || (&D_0023EEC0[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = (HitRecord *)func_00474DD0(moby, 0x0FFFFFFF, 0);
    }
    if (hit != NULL) {
        speed = hit->speed * 15.0f;
        speed = func_004725D8(speed - speed * 0.25f, speed + speed * 0.25f);
        {
            vu0_q vec = vu0_resize(hit->dir, speed * (1.0f / 60.0f));
        func_0047B320(moby, 0xF, func_004FE080((u128)vec, 17.0f * 0.016666668f), 0xFF, 0xB4, 0, 0, 0x23, 5.0f, 9.0f,
                      5.0f, 9.0f, 30.0f, -1.0f, 1.0f, 1.0f, 0, 3, 0, 0);
        }
        func_L04_00402050(moby);
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
    }
}
