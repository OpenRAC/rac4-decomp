/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
    f32 scale;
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
    u16 mode_flags;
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
    vu0_q position;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
    u8 pad100[0x190 - 0x100];
    vu0_q f190;
    u8 pad1A0[0x26E4 - 0x1A0];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    s32 moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 index;
} Player;

typedef struct {
    u8 pad0[0x38];
    s16 f38;
} WeaponDef;

typedef struct {
    u8 pad0[8];
    s32 ammo_collected;
    u8 padC[0x2A0 - 0xC];
} HeroStats;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
    u8 pad18[0x24 - 0x18];
} DifficultyRow;

extern s32 game_state;
extern s32 game_frame_count;
extern s32 game_difficulty;
extern s32 multiplayer_match_mode;
extern s32 D_0021EE58;
extern Player *hero_pointers_pal[];
extern HeroStats hero_stats[];
extern DifficultyRow D_L01_003BD588[];
extern s32 ammo_pickup_sound_frame;

extern s32 game_mode_in_cutscene(void);
extern s32 moby_debris_update(Moby *);
extern s32 ammo_pickup_find_collector(Moby *, s32);
extern Player *local_hero_get_pal(s32);
extern s32 weapon_get_ammo_pal(s32, s32);
extern s32 weapon_get_max_ammo_pal(s32, s32);
extern void weapon_add_ammo(s32, s32, s32);
extern WeaponDef *func_0054A290__pal(s32, s32);
extern void hud_popup_show_time_default_mp_menu(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern f32 math_approach(f32 *, f32, f32);
extern void moby_delete_pal(Moby *);
extern s32 spheres_intersect(Moby *, s32);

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
void ammo_pickup_update(Moby *moby) {
    Vars *pvars = moby->vars;
    s32 found, i;
    vu0_q before, offset;

    if (game_state == 2) {
        moby->f31 = 0;
        moby->mode_flags |= 1;
    } else if (game_mode_in_cutscene() == 0) {
        moby->f31 = 1;
        moby->mode_flags &= 0xFFFE;
    }
    switch (moby->state) {
    case 0:
        moby->state = 1;
        break;
    case 1: {
        s32 moved;

        moved = 0;

        if (pvars->rest < 8 || (game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF)) {
            f32 limit;

            if (pvars->contact == 3 && (game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF)) {
                pvars->speed = vu0_zero_q();
                vu0_store_unit(&pvars->spin);
                pvars->contact = 0;
            }
            before = pvars->speed;
            moby_debris_update(moby);
            limit = pvars->radius;
            limit = limit + limit;
            limit = limit * limit;
            moved = limit < length_sq(vu0_sub_xyz(before, pvars->speed));
            if ((u8)at_rest(pvars)) {
                pvars->rest++;
            } else {
                pvars->rest = 0;
            }
        }
        if (ammo_pickup_find_collector(moby, moved) != 0 && pvars->player != -1 && local_hero_get_pal(pvars->player) != 0) {
            Player *player = local_hero_get_pal(pvars->player);
            s32 ammo_before = weapon_get_ammo_pal(player->inventory, pvars->item);
            f32 rate = D_L01_003BD588[game_difficulty].f14;
            f32 amount;
            s32 ammo_added;

            if (pvars->item == 2 || pvars->item == 7) {
                rate *= 0.5f;
            }
            amount = rate * weapon_get_max_ammo_pal(player->inventory, pvars->item);
            if (multiplayer_match_mode == 0 && D_0021EE58 == 1) {
                ammo_added = amount * 2.4000001f;
            } else {
                ammo_added = amount;
            }
            if (pvars->item == 7) {
                ammo_added = ammo_added > 0 ? ammo_added : 1;
            } else {
                ammo_added = ammo_added > 1 ? ammo_added : 2;
            }
            weapon_add_ammo(player->inventory, pvars->item, ammo_added);
            if (multiplayer_match_mode != 1 && player->index < 2) {
                hero_stats[player->index].ammo_collected += ammo_added;
            }
            if (ammo_before < weapon_get_ammo_pal(player->inventory, pvars->item)) {
                ammo_added = weapon_get_ammo_pal(player->inventory, pvars->item) - ammo_before;
                hud_popup_show_time_default_mp_menu(pvars->player, func_0054A290__pal(pvars->item, 0)->f38, ammo_added);
            }
            func_00474368(moby, 2, -1);
            qzero_r(&pvars->speed);
            set_f(&pvars->pull, 0.16000001f);
            if (abs_asm(game_frame_count - ammo_pickup_sound_frame) > 8) {
                sound_play_moby_pal(0, 0, moby);
                ammo_pickup_sound_frame = game_frame_count;
            }
        }
        break;
    }
    case 2: {
        f32 speed, target, time, pull;
        vu0_q place, step, axis, way, flight;
        s32 acc;

        offset = between(&local_hero_get_pal(pvars->player)->position, &moby->pos);
        target = 0.0f < height(offset, local_hero_get_pal(pvars->player)->f60) ? 0.0f : 8.0f;
        math_approach(&pvars->pull, target, 0.0096f);
        pull = pvars->pull;
        step = vu0_resize_copy(local_hero_get_pal(pvars->player)->f40, pull);
        moby->pos = vu0_add_xyz(moby->pos, step);
        move_by(&moby->pos, &local_hero_get_pal(pvars->player)->f190);
        vu0_store_x(&speed, length_over(pvars->speed));
        math_approach(&speed, 1.2800001f, 0.0096f);
        place = moby->pos;
        way = vu0_sub_xyz(local_hero_get_pal(pvars->player)->fF0, place);
        time = vu0_read_x(length(way)) / speed;
        if (time < 25.0f) {
            math_approach(&moby->scale, 0.0f, moby->class_->scale / 25.0f);
        }
        if (moby->scale == 0.0f || time <= 1.0f) {
            moby_delete_pal(moby);
            return;
        }
        flight = resized(way, speed);
        pvars->speed = flight;
        moby->pos = vu0_add_xyz(moby->pos, flight);
        step = pvars->speed;
        axis = local_hero_get_pal(pvars->player)->f40;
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

        for (i = 0, player = hero_pointers_pal[0]; i < 10; player = hero_pointers_pal[++i]) {
            if (player != 0 && spheres_intersect(moby, player->moby)) {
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
        moby->mode_flags |= 0x2000;
    } else {
        moby->mode_flags &= 0xDFFF;
    }
}
