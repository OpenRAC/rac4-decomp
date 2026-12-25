/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 b31;
    s16 h32;
    u16 mode_flags;
    u8 pad36[0x67 - 0x36];
    u8 b67;
    u8 pad68[0x70 - 0x68];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    u8 *pvars;
    u8 padB0[0xD0 - 0xB0];
    vu0_q vD0;
    u8 padE0[0xF0 - 0xE0];
    f32 roll;
    f32 pitch;
    f32 yaw;
} Obj1;

typedef struct {
    vu0_q velocity;
    f32 f10;
    f32 f14;
    u8 pad18[4];
    s32 f1C;
    f32 f20;
    s32 f24;
    f32 f28;
    f32 f2C;
} Vars1;

typedef struct { s32 v; } S1;
typedef struct { f32 v; } F1;
S1 D_0021E9BC = {0xF0};
F1 D_0021E9B8 = {9.0f};
extern u8 *func_0046C1F0(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472F70(void);
extern s32 func_00472E70(s32, s32);
extern s32 func_001633D8(void);
extern void moby_update_bounds(void *);
extern void func_00470990(void *, s32, s32, s32);

static __inline__ vu0_q vu0_add_xy1(vu0_q a, vu0_q b) {
    __asm__("vadd.xy %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

/* Spawns a small piece a little above pos, thrown along vel, with random tilt, spin and lifetime. */
u8 *func_00432398(s32 unused, vu0_q *pos, vu0_q *vel) {
    Obj1 *moby;
    Vars1 *pvars;
    f32 random_value;

    moby = (Obj1 *)func_0046C1F0(0x1AC, 0x80);
    if (moby != 0) {
        moby->b30 = 0xFF;
        moby->h32 = 0x20;
        moby->b31 = 1;
        moby->mode_flags |= 0x1000;
        moby->state = 0;
        moby->b67 = 0;
        moby->pos = *pos;
        pvars = (Vars1 *)moby->pvars;
        random_value = func_00472EB8(0.2f, 0.7f);
        moby->pos = vu0_add_z(moby->pos, vu0_float_x(random_value));
        moby->pos = vu0_add_xy1(moby->pos, vu0_scale_xyz(*vel, vu0_const_x(0x40400000)));
        pvars->velocity = *vel;
        moby->pitch = func_00472F10(0.17453292f, 0.523598790f);
        moby->roll = func_00472EB8(0.17453292f, 0.785398185f);
        random_value = func_00472EB8(200.0f, 370.0f) * 0.0174532924f;
        pvars->f2C = random_value * 0.020000001f;
        pvars->f24 = -1;
        if (func_001633D8() & 1) {
            pvars->f24 = 1;
            moby->pitch = -moby->pitch;
        }
        moby->yaw = func_00472F70();
        random_value = func_00472EB8(200.0f, 550.0f) * 0.0174532924f;
        pvars->f28 = -(random_value * 0.020000001f);
        pvars->f10 = func_00472F70();
        pvars->f14 = func_00472F70();
        pvars->f1C = (func_00472E70((s32)((f32)D_0021E9BC.v * 0.7f), (s32)((f32)D_0021E9BC.v * 1.2f)) * 5 + 2) / 6;
        moby->f70 = moby->f70 * D_0021E9B8.v;
        pvars->f20 = func_00472EB8(-1.2f, -0.4f) * 0.020000001f;
        moby->vD0 = vu0_scale_xyz(moby->vD0, vu0_const_x(0x3F000000));
        moby_update_bounds(moby);
        func_00470990(moby, 0x90, 0x90, 0);
    }
    return (u8 *)moby;
}
