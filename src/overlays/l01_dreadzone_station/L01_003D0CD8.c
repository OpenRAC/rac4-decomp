/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xB];
    u8 hit;
    u8 pad2D[0x43];
    f32 size;
    u8 pad74[0x4C];
    vu0_q dir;
} Moby;

typedef struct Slot {
    u8 pad0[0x3C];
    Moby *owner;
} Slot;

extern Slot D_002423C0[];
extern s32 D_0021DE10;
extern s32 D_0021EBD8;
extern s32 D_00222B20[2];
extern f32 D_00222B8C;

extern void func_0046BDD0(Moby *);
extern void func_00473A88(Moby *, s32, s32);
extern u8 *func_00474DD0(Moby *, s32, s32);
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void func_L01_005A07A8(Moby *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_L01_00552B30(void *, vu0_q, vu0_q, s32, f32, f32, s32, f32, s32, s32, s32);
extern void func_L01_0055B290(vu0_q, vu0_q, s32, f32, f32, f32, s32, s32);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_L00_005F08A0(Moby *);
extern void func_L01_005A0A30(Moby *, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);

/* A breakable pipe: waits to be hit, then bursts from both ends into pieces, smoke and sparks along its axis and removes
 * itself. point is read before it is set, as on the disc, and so is dir where nothing is drawn. */

void func_L01_003D0CD8(Moby *moby)
{
    vu0_q point[1];
    vu0_q vector;
    s32 kind;
    s32 color;
    vu0_q dir;
    vu0_q drift;
    vu0_q away;
    u8 *hit;

    if (D_0021DE10 == 1 || D_0021DE10 == 0x15) {
        if (D_0021EBD8 == 8 || D_0021EBD8 == 0x10 || D_0021EBD8 == 0x19) return;
    }
    switch (moby->state) {
    case 0:
        func_00473A88(moby, 1, -1);
        break;
    case 1:
        if (moby->hit == 0xFF || (&D_002423C0[0] + moby->hit)->owner != moby) {
            hit = 0;
        } else {
            hit = func_00474DD0(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2:
        func_0046C1D8(moby, &kind, &color);
        if (D_00222B8C < 0.9f) {
            dir = moby->dir;
            dir = vu0_scale_xyz(dir, vu0_float_x(func_004725D8(4.0f, 6.0f) * 0.016666668f));
            drift = dir;
            vector = func_L01_0059EF68(moby, point[0], moby->size * 8.0f, moby->size * 8.0f, 0.0f);
            point[0] = vector;
            drift = vu0_scale_xyz(drift, vu0_const_x(0x3F400000));
            /* FAKEMATCH: vector is set again only so that cse1 takes point[0] below from $v0, where the call left it, and not from vector: the disc
             * schedules the arguments that way. */
            vector = drift;
            func_L01_005A07A8(moby, point[0], moby->size * 3.0f, 4, 1, vector, 3.0f, moby->size * 4.0f, moby->size * 6.0f, 0x50404040, 0, 0xB4);
            away = dir;
            func_0041B500(point[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->size * 3.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800,
                          0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0, 0, 0, dir);
            func_L01_00552B30(D_00222B20, point[0], dir, 0x1E, 0.7f, func_004725D8(3.0f, 6.0f) * 0.016666668f, 0xA, 0.0f, 0x64, 0x50A0A0, 0);
            away = vu0_scale_xyz(away, vu0_const_x(0x3E800000));
            func_L01_0055B290(point[0], away, 10, 0.0066666673f, 1.0f, 1.03f, 0x80808080, 0);

            vector = func_L01_0059EF68(moby, point[0], moby->size * 8.0f, moby->size * -8.0f, 0.0f);
            point[0] = vector;
            func_L01_005A07A8(moby, point[0], moby->size * 3.0f, 4, 1, drift, 3.0f, moby->size * 4.0f, moby->size * 6.0f, 0x50404040, 0, 0xB4);
            func_0041B500(point[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->size * 3.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800,
                          0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0, 0, 0, dir);
            func_L01_00552B30(D_00222B20, point[0], dir, 0x1E, 0.7f, func_004725D8(3.0f, 6.0f) * 0.016666668f, 0xA, 0.0f, 0x64, 0x50A0A0, 0);
            func_L01_0055B290(point[0], away, 10, 0.0066666673f, 1.0f, 1.03f, 0x80808080, 0);
            func_0047B320(moby, kind, dir, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        } else {
            func_0047B320(moby, kind, dir, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
        func_L00_005F08A0(moby);
        func_L01_005A0A30(moby, 0x245F, 0);
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
        break;
    }
}
