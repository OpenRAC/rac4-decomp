/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
} Message;

typedef struct {
    vu0_q rows[3];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 f24;
    f32 f28;
    u8 pad2C[2];
    u8 f2E;
    u8 pad2F;
    s32 f30;
    s32 f34;
} Area;

typedef struct {
    u8 pad0[0x50];
    Area f50;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
} Object;

typedef struct {
    u8 f;
} Flag;

extern s32 *D_00220710;
extern Cuboid *D_00222820;
extern void func_0053CB20(void *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_L41_00625C70(s32, s32);
extern void func_L41_00625CC0(s32, s32);

static __inline__ s32 is_own(Message *message) {
    Flag own;

    own.f = 0;
    if (message) {
        own.f = message->f8 == *D_00220710;
    }
    return own.f;
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void change_state(Object *o, s32 state) {
    if (o->f20 != state) {
        moby_set_state(o, state, -1);
    }
}

/* Follows another player's message about the object: which cuboid it stands on, its state, and two times. */
void func_L41_00443F20(Object *moby, Message *message) {
    Vars *vars = moby->fAC;
    Area *area = &vars->f50;

    if (is_own(message)) {
        return;
    }
    switch (message->f0 & 0xF) {
    case 0: {
        Cuboid *box;

        func_0053CB20(message, &vars->f50.f30, 4);
        func_0053CB20(message, &vars->f50.f34, 4);
        box = &D_00222820[vars->f50.f30];
        moby->f10 = *(vu0_q *)&box->f30;
        if (box->f3C == 1.0f) {
            vars->f50.f2E = 1;
        } else {
            vars->f50.f2E = 0;
        }
        vu0_store_x(&vars->f50.f24, length(box->rows[1]));
        vu0_store_x(&vars->f50.f28,
                    length(vu0_turn(join(vu0_xy_const(0x3F800000, 0x3F800000), vu0_z_const(0x3F800000)), box->rows)));
        area->f4 = message->f4;
        change_state(moby, 2);
        break;
    }
    case 1:
        change_state(moby, 3);
        break;
    case 2: {
        s32 player;
        s32 time;

        func_0053CB20(message, &player, 4);
        func_0053CB20(message, &time, 4);
        func_L41_00625C70(player, time);
        break;
    }
    case 3: {
        s32 player;
        s32 time;

        func_0053CB20(message, &player, 4);
        func_0053CB20(message, &time, 4);
        func_L41_00625CC0(player, time);
        break;
    }
    }
}
