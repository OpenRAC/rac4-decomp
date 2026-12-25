/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Vars Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x34 - 0x20];
    u16 f34;
    u8 pad36[0x54 - 0x36];
    u8 f54;
    u8 f55;
    u8 pad56[0x69 - 0x56];
    u8 f69;
    u8 pad6A[0xAC - 0x6A];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
    union {
        vu0_q q;
        f32 f[4];
    } fF0;
} Moby;

struct Vars {
    u8 pad0[0x100];
    s32 f100;
    Moby *f104;
    Moby *f108;
    Moby *f10C;
    Moby *f110;
    u8 pad114[0x218 - 0x114];
    s32 f218;
};

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x30];
    vu0_q f70;
} Place;

typedef struct {
    u8 pad0[0xC];
    u16 fC;
    u8 padE[2];
} Message;

typedef struct {
    u8 pad0[0x420];
    s16 f420;
    u8 pad422[0x25CC - 0x422];
    s32 f25CC;
} Player;

extern Place *D_00222820;
extern s32 D_00222824;
extern s32 D_00222878;
extern s32 D_0024797C[];
extern Message *D_002226A4;
extern Player *D_00362C38[10];
extern s32 func_0045E0A0(s16 id);
extern s32 message_index_find(s32);
extern void func_00470990(Moby *, s32, s32, s32);
extern void func_004709A8(Moby *, s32 *, s32 *, s32 *);
extern void func_00474148(Moby *, s32, s32, f32);
extern void moby_attach_to_joint(Moby *, Moby *, s32, s32);
extern s32 func_L01_005BB5A0(s32 *, s32, s32 *);
extern void func_L15_004E5878(Moby *, s32);

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Turns the axes of an object by a matrix. */
static __inline__ void turn_axes(vu0_q *axes, const vu0_q *m) {
    vu0_q x = m[0], y = m[1], z = m[2];
    s32 acc;

    vu0_q a = axes[0], b = axes[1], c = axes[2];

    axes[0] = vu0_turn_row(a, x, y, z, acc);
    axes[1] = vu0_turn_row(b, x, y, z, acc);
    axes[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Writes a vector. */
static __inline__ void put(vu0_q *to, vu0_q v) {
    *to = v;
}

/* Holds the boss's parts together each frame: hangs them on their joints, copies colors and
   angles, and picks the boss's view mode from the carrying part and the line being spoken. */
void control_boss_update_parts(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 r, g, b;

    func_004709A8(moby, &r, &g, &b);
    if (moby->f69 == 1) {
        if (vars->f108 && vars->f100 >= 0 && vars->f100 < D_00222824) {
            put(&vars->f108->f10, D_00222820[vars->f100].f30);
            put(&vars->f108->fF0.q, D_00222820[vars->f100].f70);
            vars->f108->f10 = vu0_add_z(vars->f108->f10, vu0_const_x(0x40A00000));
        }
    } else if (moby->f69 >= 3) {
        vu0_q length;

        moby_attach_to_joint(vars->f108, moby, 0, 0);
        func_00470990(vars->f108, r, g, b);
        func_00470990(moby, r, g, b);
        length = vu0_const_x(0);
        moby->f10 = vu0_add_xyz(moby->f10, vu0_scale_xyz(vars->f108->fC0[2], length));
        moby->f10 = vu0_add_xyz(moby->f10, vu0_scale_xyz(vars->f108->fC0[0], length));
        moby->f34 &= ~2;
        vars->f108->f34 &= ~4;
        moby->fF0.q = vars->f108->fF0.q;
    }
    if (vars->f104) {
        s32 playing;
        s32 found;
        s32 i;
        Player *player;

        if (vars->f104->f54 == 2) {
            if (moby->f69 == 3) {
                func_L15_004E5878(moby, 1);
            }
            if (vars->f104->f55 & 2) {
                func_00474148(vars->f104, 0, 7, 0.0f);
            }
        } else if (vars->f104->f54 == 1) {
            func_L15_004E5878(moby, moby->f69 == 3 ? 3 : 1);
        } else {
            func_L15_004E5878(moby, moby->f69 == 3 ? 2 : 1);
        }
        playing = 0;
        if (vars->f218 != -1) {
            s32 index = message_index_find(vars->f218);

            if (index >= 0) {
                s32 id;

                func_L01_005BB5A0(&D_00222878, D_0024797C[0], &id);
                if (id == (D_002226A4[index].fC & 0x7FFF)) {
                    playing = 1;
                } else if (func_0045E0A0(vars->f218) == 0) {
                    vars->f218 = -1;
                }
            } else {
                vars->f218 = -1;
            }
        }
        found = 0;
        for (i = 0, player = D_00362C38[0]; i < 10; i++, player = D_00362C38[i]) {
            if (player && player->f25CC == 0x7B) {
                found = 1;
            }
        }
        if (playing) {
            if (!found) {
                D_00362C38[0]->f420 = 3;
            }
            if (moby->f69 == 3) {
                func_L15_004E5878(moby, 3);
            }
        }
        moby_attach_to_joint(moby, vars->f104, 7, 0);
        vars->f104->fF0.f[2] = moby->fF0.f[2];
        vars->f104->f34 &= 0xFFF9;
    }
    if (vars->f108 && vars->f10C) {
        vu0_q length;

        moby_attach_to_joint(vars->f108, vars->f10C, 1, 0);
        if (moby->f69 == 3) {
            func_00470990(vars->f10C, r, g, b);
        }
        length = vu0_const_x(0x3FCCCCCD);
        vars->f10C->f10 = vu0_add_xyz(vars->f10C->f10, vu0_scale_xyz(vars->f10C->fC0[2], length));
        vars->f10C->f10 = vu0_add_xyz(vars->f10C->f10, vu0_scale_xyz(vars->f10C->fC0[0], length));
    }
    if (vars->f110) {
        vu0_q angle, offset, xy, zw;
        vu0_q m[3];

        moby_attach_to_joint(moby, vars->f110, 5, 0);
        xy = vu0_xy_const(0x3F000000, 0xBFC8F5C3);
        zw = vu0_z_const(0);
        angle = vu0_join(xy, zw);
        xy = vu0_pair_const_q(0xBF000000, 0);
        zw = vu0_pair_const_q(0xBE4CCCCD, 0);
        offset = vu0_join(xy, zw);
        euler_basis(m, (f32 *)&angle);
        turn_axes(vars->f110->fC0, m);
        vars->f110->f10 = vu0_add_xyz(vars->f110->f10, vu0_turn(offset, vars->f110->fC0));
    }
}
