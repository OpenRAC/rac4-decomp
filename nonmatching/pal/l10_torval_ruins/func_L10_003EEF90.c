/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. BYTES 19/740 (9 words differ).
 * Check: python3 tools/check_func.py --version pal func_L10_003EEF90 nonmatching/pal/l10_torval_ruins/func_L10_003EEF90.c --diff */
#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x2C - 0x20];
    u8 slot;
    u8 pad2D[0x70 - 0x2D];
    f32 size;
    u8 pad74[0xBC - 0x74];
    u16 cls;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[9];
    u8 damage;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot D_0023F180[];
extern f32 D_0022280C[2];
extern void func_0041B550(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0046C6B0(void *);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern f32 func_00472EB8(f32, f32);
extern Hit *func_004756A8__pal(Moby *, s32, s32);
extern void func_0047BC58(Moby *, s32, vu0_q, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_L00_005F32B0(Moby *);
extern vu0_q func_L01_005A32E0(Moby *, vu0_q, f32, f32, f32);

/* Reacts to a hit on the object: pieces fly off ahead of it and a little upwards, and it explodes and is removed. */
void func_L10_003EEF90(Moby *moby) {
    Hit *hit;

    if (moby->slot == 0xFF || (&D_0023F180[0] + moby->slot)->moby != moby) {
        hit = 0;
    } else {
        hit = func_004756A8__pal(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        vu0_q saved[2];
        vu0_q place[1];
        vu0_q direction;
        s32 first, second;
        f32 speed;

        direction = moby->basis[0];
        direction = vu0_add_z(direction, vu0_const_x(0x3E19999A));
        speed = func_00472EB8(15.0f, 25.0f) * 0.020000001f;
        direction = vu0_resize_open_in(direction, speed, saved);
        func_0046CAB8(moby, &first, &second);
        func_0047BC58(moby, first, direction, 0xFF, 0xB4, 0, 0, 0x23, 5.0f, 8.0f, 4.0f, 7.0f, 50.0f, 300.0f, 1.0f, 1.0f, 0, 3, 0, 0);
        if (D_0022280C[0] < 0.9f) {
            place[0] = func_L01_005A32E0(moby, place[0], moby->size * -15.0f, moby->size * 0.0f, moby->size * 0.0f);
            direction = vu0_scale_xyz(direction, vu0_scalar(0x3F000000));
            func_0041B550(place[0], 0, 25, 20, 20, 20, 45, 0, moby->size * 10.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                          direction);
        }
        func_L00_005F32B0(moby);
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
    }
}
