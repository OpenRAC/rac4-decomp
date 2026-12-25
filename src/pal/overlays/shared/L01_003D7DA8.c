/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q speed;
    vu0_q spin;
    u8 pad20[0x48 - 0x20];
    f32 radius;
    u8 pad4C[0x5C - 0x4C];
    u8 contact;
    u8 pad5D[0x70 - 0x5D];
    s32 item;
    s32 player;
    f32 pull;
    u8 pad7C[0x81 - 0x7C];
    u8 rest;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    Class *class_;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x40];
    vu0_q f40;
    u8 pad50[0x60 - 0x50];
    vu0_q f60[4];
    vu0_q fA0;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
    u8 pad100[0x190 - 0x100];
    vu0_q f190;
    u8 pad1A0[0x26E4 - 0x1A0];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    s32 f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 index;
} Player;

typedef struct {
    u8 pad0[0x38];
    s16 f38;
} Item;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x2A0 - 0xC];
} Stats;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
    u8 pad18[0x24 - 0x18];
} Rate;

extern s32 D_0021DE3C;
extern s32 D_0021DE40;
extern s32 D_0021DFEC;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern Player *D_003367B8[];
extern Stats D_0020B500[];
extern Rate D_L01_003BD588[];
extern s32 D_L01_00223BEC;

extern s32 func_L01_00636CA0(void);
extern s32 func_0043E758(Moby *);
extern s32 func_L01_003D8690(Moby *, s32);
extern Player *func_00511CC0(s32);
extern s32 func_00549368(s32, s32);
extern s32 func_00549398(s32, s32);
extern void func_005494C0(s32, s32, s32);
extern Item *func_0054A290__pal(s32, s32);
extern void func_L00_006216D8(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern f32 func_00476080(f32 *, f32, f32);
extern void func_0046C6B0(Moby *);
extern s32 func_L01_00560150(Moby *, s32);

/* The square of the length of v. */
static __inline__ f32 length_sq(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    v = vu0_mul(v, v);
    v = vu0_sum_acc(v, vu0_ones(), acc);
    saved[0] = v;
    return vu0_read_x(v);
}

/* The length of v. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum;
    s32 acc;

    v = vu0_mul(v, v);
    sum = vu0_sum_acc(v, vu0_ones(), acc);
    return vu0_sqrt(sum, saved);
}

/* Two halves of a vector joined. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* v with another length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q r, out, scale, sum;
    vu0_q saved[2];
    s32 state;

    out = v;
    scale = vu0_move_x(length);
    r = out;
    sum = vu0_sum_lo_xyz(vu0_mul(r, r), vu0_ones());
    vu0_rsqrt_by(scale, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        vu0_resize_product(r, out, state);
    } else {
        r = vu0_clear_xyz(r);
    }
    return r;
}

/* The way from one place to another. */
static __inline__ vu0_q between(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;

    return vu0_sub_xyz(*to, start);
}

/* Moves a place by one step. */
static __inline__ void move_by(vu0_q *place, const vu0_q *step) {
    vu0_q by = *step;

    *place = vu0_add_xyz(*place, by);
}

/* v turned by the rows of m. */
#define turned(v, m, acc)                                         \
    __extension__({                                               \
        const vu0_q *m_ = (m);                                    \
        vu0_turn4_row(v, m_[0], m_[1], m_[2], vu0_unit_r(), acc); \
    })

/* The height of v in the frame of m. */
static __inline__ f32 height(vu0_q v, const vu0_q *m) {
    s32 acc;

    return vec_z(turned(v, m, acc));
}

/* The length of v, in the register of its squares. */
static __inline__ vu0_q length_over(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    v = vu0_mul(v, v);
    v = vu0_sum_acc(v, vu0_ones(), acc);
    return vu0_sqrt_into(v, saved, v);
}

/* Tells if the item has come to rest. */
static __inline__ s32 at_rest(Vars *vars) {
    s32 rest = 0;

    if (length_sq(vars->speed) < 4.00000044e-06f && length_sq(vars->spin) < 9.00000032e-06f) {
        rest = 1;
    }
    return rest;
}

/* The quaternion of a turn about an axis, given the sine of half the angle. */
static __inline__ vu0_q quat_of_sine(vu0_q axis, f32 sine) {
    vu0_q unit, sum, root, r;
    s32 word, acc;

    unit = axis;
    word = vu0_word(sine);
    sum = vu0_sum4_own(vu0_mul(unit, unit), acc);
    root = vu0_w_float(sqrt_asm(1.0f - sine * sine));
    r = vu0_resize4_word(unit, word, sum);
    return vu0_set_w(r, vu0_w_float(vec_w_r(root)));
}

/* Turns the three rows of m by the quaternion q. */
#define spin_basis(m, q, acc)                        \
    {                                                \
        vu0_q rows[3];                               \
        s32 state;                                   \
        vu0_q x, y, z;                               \
        x = m[0];                                    \
        vu0_quat_rows(rows, q, state, acc);          \
        y = m[1];                                    \
        z = m[2];                                    \
        m[0] = vu0_quat_turn_row(x, state, acc);     \
        m[1] = vu0_quat_turn_row(y, state, acc);     \
        m[2] = vu0_quat_turn_row(z, state, acc);     \
    }

/* Sets a float by its address. */
static __inline__ void set_f(f32 *p, f32 v) {
    *p = v;
}

/* Updates an ammo pickup: it falls and bounces until a player collects it, then flies to the player while it shrinks,
   and is removed. */
void func_L01_003D7DA8(Moby *moby) {
    Vars *vars = moby->vars;
    s32 found, i;
    vu0_q before, offset;

    if (D_0021DE3C == 2) {
        moby->f31 = 0;
        moby->f34 |= 1;
    } else if (func_L01_00636CA0() == 0) {
        moby->f31 = 1;
        moby->f34 &= 0xFFFE;
    }
    switch (moby->state) {
    case 0:
        moby->state = 1;
        break;
    case 1: {
        s32 moved;

        moved = 0;

        if (vars->rest < 8 || (D_0021DE40 & 0xF) == (((s32)moby >> 8) & 0xF)) {
            f32 limit;

            if (vars->contact == 3 && (D_0021DE40 & 0xF) == (((s32)moby >> 8) & 0xF)) {
                vars->speed = vu0_zero_q();
                vu0_store_unit(&vars->spin);
                vars->contact = 0;
            }
            before = vars->speed;
            func_0043E758(moby);
            limit = vars->radius;
            limit = limit + limit;
            limit = limit * limit;
            moved = limit < length_sq(vu0_sub_xyz(before, vars->speed));
            if ((u8)at_rest(vars)) {
                vars->rest++;
            } else {
                vars->rest = 0;
            }
        }
        if (func_L01_003D8690(moby, moved) != 0 && vars->player != -1 && func_00511CC0(vars->player) != 0) {
            Player *player = func_00511CC0(vars->player);
            s32 had = func_00549368(player->inventory, vars->item);
            f32 rate = D_L01_003BD588[D_0021DFEC].f14;
            f32 amount;
            s32 rounds;

            if (vars->item == 2 || vars->item == 7) {
                rate *= 0.5f;
            }
            amount = rate * func_00549398(player->inventory, vars->item);
            if (D_0021EE54 == 0 && D_0021EE58 == 1) {
                rounds = amount * 2.4000001f;
            } else {
                rounds = amount;
            }
            if (vars->item == 7) {
                rounds = rounds > 0 ? rounds : 1;
            } else {
                rounds = rounds > 1 ? rounds : 2;
            }
            func_005494C0(player->inventory, vars->item, rounds);
            if (D_0021EE54 != 1 && player->index < 2) {
                D_0020B500[player->index].f8 += rounds;
            }
            if (had < func_00549368(player->inventory, vars->item)) {
                rounds = func_00549368(player->inventory, vars->item) - had;
                func_L00_006216D8(vars->player, func_0054A290__pal(vars->item, 0)->f38, rounds);
            }
            func_00474368(moby, 2, -1);
            qzero_r(&vars->speed);
            set_f(&vars->pull, 0.16000001f);
            if (abs_asm(D_0021DE40 - D_L01_00223BEC) > 8) {
                func_004E2EF0(0, 0, moby);
                D_L01_00223BEC = D_0021DE40;
            }
        }
        break;
    }
    case 2: {
        f32 speed, target, time, pull;
        vu0_q place, step, axis, way, flight;
        s32 acc;

        offset = between(&func_00511CC0(vars->player)->fA0, &moby->pos);
        target = 0.0f < height(offset, func_00511CC0(vars->player)->f60) ? 0.0f : 8.0f;
        func_00476080(&vars->pull, target, 0.0096f);
        pull = vars->pull;
        step = vu0_resize_copy(func_00511CC0(vars->player)->f40, pull);
        moby->pos = vu0_add_xyz(moby->pos, step);
        move_by(&moby->pos, &func_00511CC0(vars->player)->f190);
        vu0_store_x(&speed, length_over(vars->speed));
        func_00476080(&speed, 1.2800001f, 0.0096f);
        place = moby->pos;
        way = vu0_sub_xyz(func_00511CC0(vars->player)->fF0, place);
        time = vu0_read_x(length(way)) / speed;
        if (time < 25.0f) {
            func_00476080(&moby->scale, 0.0f, moby->class_->f24 / 25.0f);
        }
        if (moby->scale == 0.0f || time <= 1.0f) {
            func_0046C6B0(moby);
            return;
        }
        flight = resized(way, speed);
        vars->speed = flight;
        moby->pos = vu0_add_xyz(moby->pos, flight);
        step = vars->speed;
        axis = func_00511CC0(vars->player)->f40;
        vu0_cross_onto(&axis, step);
        {
            vu0_q turn, up, from;
            vu0_q *basis;
            u32 where;
            s32 acc;

            turn = quat_of_sine(axis, 0.10471976f);
            where = (u32)moby->basis;
            basis = (vu0_q *)where;
            up = join(vu0_xy_const(0, 0), vu0_z_const(0x3E99999A));
            from = turned(up, basis, acc);
            spin_basis(basis, turn, acc);
            moby->pos = vu0_sub_xyz(moby->pos, vu0_sub_xyz(turned(up, basis, acc), from));
        }
        break;
    }
    }
    found = 0;
    if (moby->state == 1) {
        Player *player;

        for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
            if (player != 0 && func_L01_00560150(moby, player->f2EF0)) {
                found = 1;
            }
        }
    }
    if (found) {
        moby->alpha = moby->alpha < 0x25 ? 0x24 : moby->alpha - 4;
    } else {
        moby->alpha = moby->alpha < 0x7C ? moby->alpha + 4 : 0x80;
    }
    if ((s8)moby->alpha >= 0) {
        moby->f34 |= 0x2000;
    } else {
        moby->f34 &= 0xDFFF;
    }
}
