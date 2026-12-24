/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xB];
    u8 f2C;
    u8 pad2D[0x43];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

extern s32 D_0021DE10;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 D_0021EBD8;
extern f32 D_00222B8C;
extern Record D_002423C0[];

extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0046BDD0(Moby *);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern u8 *func_00474DD0(Moby *, s32, s32);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_004E1F90(s32, s32, Moby *);
extern void func_L00_005F08A0(Moby *);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void func_L01_005A0A30(Moby *, s32, s32);

/* Waits until the moby is hit, then throws its parts off along its third axis, makes four blasts around it while the
 * frame time allows, and removes it. In some game modes it goes at once or stays as it is. pos[0] is read before it is
 * set, as on the disc: it is an argument of the call that sets it. */
void func_L01_003D1318(Moby *moby) {
    if (D_0021E824 == 0 && D_0021E828 == 1 && D_0021EBD8 < 8) {
        func_0046BDD0(moby);
        return;
    }
    if ((D_0021DE10 == 1 || D_0021DE10 == 21) && (D_0021EBD8 == 8 || D_0021EBD8 == 16 || D_0021EBD8 == 25)) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->f2C = 0xFF;
        func_00473A88(moby, 1, -1);
        break;
    case 1: {
        u8 *hit;

        if (moby->f2C == 0xFF || (&D_002423C0[0] + moby->f2C)->moby != moby) {
            hit = 0;
        } else {
            hit = func_00474DD0(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            func_00473A88(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 speed = func_004725D8(5.0f, 8.0f);
        vu0_q saved[2];
        vu0_q pos[1];
        vu0_q way;
        s32 a;
        s32 b;

        way = vu0_resize_copy_in(moby->fC0, speed * 0.016666668f, saved);
        func_0046C1D8(moby, &a, &b);
        func_0047B320(moby, a, vu0_scale_xyz(way, vu0_const_x(0x3F266666)), 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, 0xB4, 0, 0, 13.0f, -1.0f, 1.0f, 1.0f,
                      0x23, 0, 3, 0, 0);
        func_L00_005F08A0(moby);
        func_L01_005A0A30(moby, 0x2460, 0);
        if (D_00222B8C < 0.9f) {
            pos[0] = func_L01_0059EF68(moby, pos[0], moby->f70 * 3.5f, moby->f70 * 3.7f, 0.0f);
            way = vu0_resize_copy_in(moby->fC0, func_004725D8(3.0f, 6.0f) * 0.016666668f, saved);
            func_0041B500(pos[0], 0, 25, 20, 20, 20, 45, 0, moby->f70 * 0.6f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0, 0, 0, way);
            pos[0] = func_L01_0059EF68(moby, pos[0], moby->f70 * 3.5f, moby->f70 * 10.0f, 0.0f);
            way = vu0_resize_copy_in(moby->fC0, func_004725D8(3.0f, 6.0f) * 0.016666668f, saved);
            func_0041B500(pos[0], 0, 25, 20, 20, 20, 45, 0, moby->f70 * 0.6f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0, 0, 0, way);
            pos[0] = func_L01_0059EF68(moby, pos[0], moby->f70 * 3.5f, moby->f70 * -3.7f, 0.0f);
            way = vu0_resize_copy_in(moby->fC0, func_004725D8(3.0f, 6.0f) * 0.016666668f, saved);
            func_0041B500(pos[0], 0, 25, 20, 20, 20, 45, 0, moby->f70 * 0.6f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0, 0, 0, way);
            pos[0] = func_L01_0059EF68(moby, pos[0], moby->f70 * 3.5f, moby->f70 * -10.0f, 0.0f);
            way = vu0_resize_copy_in(moby->fC0, func_004725D8(3.0f, 6.0f) * 0.016666668f, saved);
            func_0041B500(pos[0], 0, 25, 20, 20, 20, 45, 0, moby->f70 * 0.6f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0, 0, 0, way);
        }
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
        break;
    }
    }
}
