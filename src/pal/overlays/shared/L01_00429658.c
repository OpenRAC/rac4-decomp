/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    s32 f20;
    s32 f24;
    s32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s16 f48;
    u8 f4A;
    u8 f4B;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    f32 f5C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    u16 f32_;
    u16 f34;
    u8 pad36[0xAC - 0x36];
    Vars *fAC;
    u8 padB0[8];
    s32 fB8;
} Object;

extern Object *func_0046C1F0(s32, s32);

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);
    vu0_q sum = vu0_sum_xyz(product, vu0_ones());

    product = vu0_sqrt_into(sum, saved, product);
    return product;
}

/* Spawns a projectile with a position and a velocity, and the number of steps to test per frame. */
Object *func_L01_00429658(vu0_q *pos, vu0_q *velocity, s32 owner, s32 a3, s32 a4, s32 a5, s32 a6, f32 step, f32 damage) {
    Object *o = func_0046C1F0(0x1B35, 0xC0);
    Vars *vars;
    f32 len;
    s32 n, most;

    if (o != 0) {
        o->f30 = 0xFF;
        o->f32_ = 0xFF;
        o->f31 = 1;
        o->fB8 = owner;
        o->f34 |= 0x41;
        o->f20 = 0;
        vars = o->fAC;
        o->f10 = *pos;
        vars->f20 = a5;
        vars->f24 = a6;
        vars->f54 = -1;
        vars->f48 = 17;
        vars->f34 = step;
        vu0_store_x(&vars->f30, length(*velocity));
        vars->f0 = *velocity;
        len = vu0_read_x(length(*velocity));
        n = (s32)(step / len);
        vars->f28 = 0x801;
        vars->f10 = 0;
        vars->f5C = len;
        vars->f2C = damage;
        vars->f40 = a3;
        vars->f4C = a4;
        vars->f4A = 0;
        vars->f4B = 0;
        vars->f3C = 0;
        most = n < 4 ? n : 3;
        vars->f58 = most > 0 ? most : 1;
    }
    return o;
}
