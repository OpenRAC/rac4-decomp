/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xB];
    u8 hit;
    u8 pad2D[0x43];
    f32 size;
    u8 pad74[0x6C];
    vu0_q dir;
} Moby;

typedef struct Slot {
    u8 pad0[0x3C];
    Moby *owner;
} Slot;

extern Slot D_002424C0[];
extern s32 D_00222C20[2];
extern s32 D_L00_00222390[2];
extern f32 D_00222C8C;
extern void func_0046C6B0(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern u8 *func_004756A8__pal(Moby *, s32, s32);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L00_005F32B0(Moby *);
extern void func_L01_005A4B20(Moby *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);
extern vu0_q func_004FF0F0(vu0_q, f32);
extern s32 func_0041B550(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_L01_00555640(void *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_005A4DB0(Moby *, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);

/* Turns a direction round, leaving its w. */
static __inline__ vu0_q reversed(vu0_q v) {
    f32 x = -vec_x(v);
    f32 y = -vec_y(v);
    f32 z = -vec_z(v);

    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, 0.0f)));
}

/* Runs a breakable fixture: waits to be hit, then bursts into pieces, sparks and smoke along its back and removes itself. */
void func_L01_003D1EB8(Moby *moby) {
    s32 kind;
    s32 color;
    u8 *hit;
    vu0_q away;

    switch (moby->state) {
    case 0:
        moby->hit = 0xFF;
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (moby->hit == 0xFF || (&D_002424C0[0] + moby->hit)->owner != moby) {
            hit = 0;
        } else {
            hit = func_004756A8__pal(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        func_0046CAB8(moby, &kind, &color);
        func_0047BC58(moby, kind, *(vu0_q *)D_L00_00222390, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        func_L00_005F32B0(moby);
        if (D_00222C8C < 0.9f) {
            func_L01_005A4B20(moby, moby->pos, moby->size * 8.0f, 8, 1, *(vu0_q *)D_L00_00222390, 3.0f, moby->size * 20.0f, moby->size * 30.0f, 0x50404040, 0, 0xB4);
            away = func_004FF0F0(reversed(moby->dir), 0.14000002f);
            func_0041B550(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->size * 6.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800,
                          0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0, 0, 0, away);
            func_L01_00555640(D_00222C20, moby->pos, away, 0.7f, 0.120000005f, 0.0f, 0x3C, 0xA, 0x64, 0x50A0A0, 0);
        }
        func_L01_005A4DB0(moby, 0x2465, 0);
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
        break;
    }
}
