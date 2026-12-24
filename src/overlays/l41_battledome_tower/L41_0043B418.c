/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x24];
    f32 scale;
} Shape;

typedef struct Moby Moby;

typedef struct {
    s32 item;
    Moby *model;
    s32 f8;
    s32 delay;
    s32 taken;
    s32 taker;
    u8 p18[0x20 - 0x18];
    Moby *extra;
    f32 up[3];
    s32 f30[4];
    f32 scale;
} Vars;

struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[3];
    Shape *shape;
    u8 p28[0x31 - 0x28];
    u8 f31;
    u8 p32[2];
    u16 flags;
    u8 p36[0x6A - 0x36];
    u16 frames;
    u8 p6C[0x70 - 0x6C];
    f32 scale;
    u8 p74[0x98 - 0x74];
    s32 f98;
    u8 p9C[0xAC - 0x9C];
    Vars *vars;
    u8 pB0[0xBC - 0xB0];
    s16 class;
    u8 marks;
};

typedef struct {
    s32 id;
    u8 p4[0xA0 - 4];
    vu0_q pos;
    u8 pB0[0x266D - 0xB0];
    u8 local;
} Player;

typedef struct {
    vu0_q pos;
    vu0_q f10;
    vu0_q normal;
} Contact;

extern s32 D_00172378[];
extern s32 *D_0021DDA4;
extern s32 D_0021DE10;
extern s32 D_0022251C;
extern Contact D_0023F920;
extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern s32 func_00445488(void);
extern void func_004493E8(void *, void (*)(void), void *);
extern void func_00473A88(Moby *, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern f32 func_004757A0(f32 *, f32, f32);
extern void func_004E1A58(Moby *, s32);
extern Player *func_00510BE8(s32);
extern Player *func_00510C58(u32);
extern s32 func_00546A20(s32);
extern void func_L00_006A96C0(Moby *, s32);
extern s32 func_L01_006B3D48(Moby *, s32, s32);
extern s32 func_L41_0043A5A8(s32);
extern s32 func_L41_0043A718(Player *, Moby *);
extern void func_L41_0043A960(Moby *);
extern void func_L41_0043AC98(Moby *);
extern void func_L41_0043AE70(void);
extern void func_L41_0043B330(Moby *);
extern s32 func_L41_0043BB28(Moby *, Player *);
extern void func_L41_0043BE08(Moby *);
extern void func_L41_0043C088(Moby *);

/* Writes the x, y and z of a vector. */
static __inline__ void unpack(f32 *out, const vu0_q *v) {
    vec_unpack(out, *v);
}

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->marks ^ 1) & 1) {
        moby->marks |= 1;
        return 1;
    }
    return 0;
}

/* True when a is below b. */
static __inline__ s64 below(f32 a, f32 b) {
    s64 r = 1;

    if (!(a < b)) {
        r = 0;
    }
    return r;
}

/* The squared distance between two points. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    saved[0] = v;
    return vu0_read_x(v);
}

/* Updates an item pickup: sets it up on the ground, waits for a player to touch it, hands it over and then waits to come back. */
void func_L41_0043B418(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i, n, mode, found;
    f32 z;
    Player *player, *taker;
    f32 *up;

    moby->f98 = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    func_004E1A58(moby, 1);
    if ((moby->flags & 0x80) && D_0021DE10 == 4) {
        return;
    }
    switch (moby->state) {
    case 0:
        if (entered(moby)) {
            mode = func_L41_0043A5A8(vars->item);
            if (mode != 0) {
                func_00546A20(mode);
            }
            func_L01_006B3D48(moby, -1, 1);
            found = 0;
            up = vars->up;
            vars->delay *= 1000;
            *(vu0_q *)up = 0;
            if (func_004420A0(&moby->pos, 2.0f, 0x1026, moby) && func_00445488() == 2) {
                found = 1;
                unpack(up, &D_0023F920.normal);
                moby->pos = D_0023F920.pos;
            }
            if (!found) {
                z = func_00473FE8(moby->pos, 0, 0, 1.0f, 32.0f);
                if (below(vec_z(moby->pos), z) & 0xFF) {
                    moby->pos = vu0_set_z(moby->pos, vu0_float_x(z));
                }
            }
        }
        func_L41_0043A960(moby);
        func_L00_006A96C0(moby, -1);
        moby->marks &= 0xE7;
        for (n = 3; n >= 0; n--) {
            vars->f30[n] = 0;
        }
        vars->scale = 1.0f;
        break;
    case 1:
        func_L41_0043AC98(moby);
        func_L41_0043BE08(moby);
        for (i = 0; i < D_0021DDA4[0]; i++) {
            player = func_00510BE8(i);
            if (player != 0 && distance_squared(player->pos, moby->pos) < 4.0f && func_L41_0043A718(player, moby)) {
                if (vars->model != 0) {
                    vars->model->flags |= 0x41;
                    vars->model->flags &= 0xEFFF;
                    vars->model->f98 = 0;
                    func_004E1A58(vars->model, 1);
                    if (vars->model->class == 0x2106) {
                        vars->extra->flags |= 0x41;
                        vars->extra->flags &= 0xEFFF;
                        vars->extra->f98 = 0;
                        func_004E1A58(vars->extra, 1);
                    }
                }
                vars->taker = player->id;
                func_00473A88(moby, 2, -1);
                break;
            }
        }
        break;
    case 2:
        moby->frames++;
        if (vars->model != 0 && vars->model->f31 != 0) {
            func_L41_0043BE08(moby);
        }
        if (moby->frames > 90) {
            taker = func_00510C58(vars->taker);
            if (taker != 0 && taker->local != 0 && func_L41_0043BB28(moby, taker)) {
                func_L41_0043B330(moby);
                func_L41_0043C088(moby);
                vars->taken = D_00172378[0];
                func_00473A88(moby, 3, -1);
            } else {
                func_00473A88(moby, 1, -1);
            }
        }
        break;
    case 3:
        if (vars->model != 0 && vars->model->f31 != 0) {
            func_L41_0043BE08(moby);
        }
        func_004493E8(&D_0022251C, func_L41_0043AE70, moby);
        break;
    }
    if (vars->model != 0 && vars->model->f31 == 0) {
        func_L41_0043C088(moby);
    }
    func_004757A0(&vars->scale, 1.0f, 0.1f);
    if (vars->model != 0) {
        vars->model->scale = vars->model->shape->scale * 2.0f * vars->scale;
        if (vars->model->class == 0x2106 && vars->extra != 0) {
            vars->extra->scale = vars->extra->shape->scale * (vars->scale * 2.0f * 1.375f);
        }
    }
}
