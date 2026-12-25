/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x200 - 0x78];
    Moby *f200;
    u8 pad204[0x20C - 0x204];
    Moby *f20C;
    Moby *f210;
    Moby *f214;
} Arena;

extern Arena D_0023C100;
extern s32 D_0022241C[2];
extern vu0_q D_0022C950[];

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void func_L15_00500148(Moby *);
extern void ship_draw_engine_flames(Moby *);
extern void func_L15_005004F8(vu0_q, const vu0_q *, f32);
extern void func_L15_00501440(vu0_q, vu0_q, f32, f32, s32, s32, s32, s32, s32, s32);

/* Puts two half vectors together, the low one first. */
static __inline__ vu0_q join(vu0_q lo, vu0_q hi) { return pcpyld_asm(hi, lo); }

/* A place beside the ship, turned by its matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q r[1];

    r[0] = vu0_turn4_acc(v, m, acc);
    return r[0];
}

/* The same with the result in the register of v. */
static __inline__ vu0_q turned_self(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q r[1];

    r[0] = vu0_turn4_self_acc(v, m, acc);
    return r[0];
}

/* Moves a place from the ship to the world. */
static __inline__ void add_position(vu0_q *place, const Moby *moby) {
    vu0_q v = *place;

    v = vu0_add_xyz(v, moby->position);
    *place = v;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Starts the ship's trails and blows exhaust out of its nozzles: at full strength at certain times and from 0xDAD on,
 * else weakly. The place turned first is not used. */
void func_L15_00501770(void) {
    vu0_q m[4];
    vu0_q first, nozzle, low;
    Moby *left = D_0023C100.f20C, *right = D_0023C100.f210;
    Moby *moby = D_0023C100.f200;
    s32 i, k, timer, acc;

    callback_list_append(D_0022241C, func_L15_00500148, left);
    callback_list_append(D_0022241C, func_L15_00500148, right);
    if (D_0023C100.f74 == 1) {
        Moby *from = D_0023C100.f214;

        for (i = 0; i < 5; i++) {
            D_0022C950[i] = from->position;
        }
    }
    for (k = 0; k < 1; k++) {
        func_L15_00501440(D_0022C950[k], 0, 0.75f, -5.0f, 0x1E, 7, 5, 1, 0xFF, 0);
    }
    moby_joint_world_matrix(moby, 0, m);
    low = vu0_z_const(0xBFA00000);
    turned_self(join(vu0_pair_const_q(0xBF000000, 0xBE800000), vu0_pair_const_q(0x40200000, 0)), m, &acc);
    nozzle = turned(join(vu0_xy_const(0xC0000000, 0xBFB9999A), low), m, &acc);
    add_position(&nozzle, moby);
    set_vec(&first, &nozzle);
    timer = D_0023C100.f74;
    if ((timer >= 0xA8D && timer < 0xB54) || (timer >= 0xB5A && timer < 0xB66) || (timer >= 0xB6E && timer < 0xB72) || timer >= 0xDAD) {
        func_L15_005004F8(first, m, 1.0f);
        nozzle = turned(join(vu0_xy_const(0xC0000000, 0x3FB9999A), vu0_z_const(0xBFA00000)), m, &acc);
        nozzle = vu0_add_xyz(nozzle, moby->position);
        func_L15_005004F8(nozzle, m, 1.0f);
        nozzle = turned(join(vu0_xy_const(0xC0000000, 0), vu0_z_const(0x40900000)), m, &acc);
        nozzle = vu0_add_xyz(nozzle, moby->position);
        func_L15_005004F8(nozzle, m, 1.0f);
        callback_list_append(D_0022241C, ship_draw_engine_flames, moby);
    } else {
        func_L15_005004F8(first, m, 0.3f);
        nozzle = turned(join(vu0_xy_const(0xC0000000, 0x3FB9999A), low), m, &acc);
        nozzle = vu0_add_xyz(nozzle, moby->position);
        func_L15_005004F8(nozzle, m, 0.3f);
        nozzle = turned(join(vu0_xy_const(0xC0000000, 0), vu0_z_const(0x40900000)), m, &acc);
        nozzle = vu0_add_xyz(nozzle, moby->position);
        func_L15_005004F8(nozzle, m, 0.3f);
    }
}
