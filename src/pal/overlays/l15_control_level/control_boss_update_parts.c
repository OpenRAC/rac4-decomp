/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct Vars Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 mode_flags;
    u8 pad36[0x54 - 0x36];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x69 - 0x56];
    u8 state_type;
    u8 pad6A[0xAC - 0x6A];
    Vars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
    union {
        vu0_q q;
        f32 f[4];
    } fF0;
} Moby;

struct Vars {
    u8 pad0[0x100];
    s32 body_cuboid;
    Moby *f104;
    Moby *body_moby;
    Moby *f10C;
    Moby *carrier_moby;
    u8 pad114[0x218 - 0x114];
    s32 message_index;
};

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x30];
    vu0_q rotation;
} Place;

typedef struct {
    u8 pad0[0xC];
    u16 fC;
    u8 padE[2];
} Message;

typedef struct {
    u8 pad0[0x420];
    s16 invulnerable_timer;
    u8 pad422[0x25CC - 0x422];
    s32 state;
} Player;

extern Place *level_cuboids;
extern s32 D_00222824;
extern s32 message_voice_stream;
extern s32 message_playback_voice_handle_l15[];
extern Message *message_table;
extern Player *hero_list[10];
extern s32 message_is_pending(s16 id);
extern s32 message_index_find(s32);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern void moby_get_rgb(Moby *, s32 *, s32 *, s32 *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_attach_to_joint(Moby *, Moby *, s32, s32);
extern s32 voice_stream_get_sound_id(s32 *, s32, s32 *);
extern void control_boss_clear_preview(Moby *, s32);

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
    Vars *vars = moby->pvars;
    s32 r, g, b;

    moby_get_rgb(moby, &r, &g, &b);
    if (moby->state_type == 1) {
        if (vars->body_moby && vars->body_cuboid >= 0 && vars->body_cuboid < D_00222824) {
            put(&vars->body_moby->position, level_cuboids[vars->body_cuboid].position);
            put(&vars->body_moby->fF0.q, level_cuboids[vars->body_cuboid].rotation);
            vars->body_moby->position = vu0_add_z(vars->body_moby->position, vu0_const_x(0x40A00000));
        }
    } else if (moby->state_type >= 3) {
        vu0_q length;

        moby_attach_to_joint(vars->body_moby, moby, 0, 0);
        moby_set_rgb_pal(vars->body_moby, r, g, b);
        moby_set_rgb_pal(moby, r, g, b);
        length = vu0_const_x(0);
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->body_moby->basis[2], length));
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->body_moby->basis[0], length));
        moby->mode_flags &= ~2;
        vars->body_moby->mode_flags &= ~4;
        moby->fF0.q = vars->body_moby->fF0.q;
    }
    if (vars->f104) {
        s32 playing;
        s32 found;
        s32 i;
        Player *player;

        if (vars->f104->anim_id == 2) {
            if (moby->state_type == 3) {
                control_boss_clear_preview(moby, 1);
            }
            if (vars->f104->anim_flags & 2) {
                moby_set_anim(vars->f104, 0, 7, 0.0f);
            }
        } else if (vars->f104->anim_id == 1) {
            control_boss_clear_preview(moby, moby->state_type == 3 ? 3 : 1);
        } else {
            control_boss_clear_preview(moby, moby->state_type == 3 ? 2 : 1);
        }
        playing = 0;
        if (vars->message_index != -1) {
            s32 index = message_index_find(vars->message_index);

            if (index >= 0) {
                s32 id;

                voice_stream_get_sound_id(&message_voice_stream, message_playback_voice_handle_l15[0], &id);
                if (id == (message_table[index].fC & 0x7FFF)) {
                    playing = 1;
                } else if (message_is_pending(vars->message_index) == 0) {
                    vars->message_index = -1;
                }
            } else {
                vars->message_index = -1;
            }
        }
        found = 0;
        for (i = 0, player = hero_list[0]; i < 10; i++, player = hero_list[i]) {
            if (player && player->state == 0x7B) {
                found = 1;
            }
        }
        if (playing) {
            if (!found) {
                hero_list[0]->invulnerable_timer = 3;
            }
            if (moby->state_type == 3) {
                control_boss_clear_preview(moby, 3);
            }
        }
        moby_attach_to_joint(moby, vars->f104, 7, 0);
        vars->f104->fF0.f[2] = moby->fF0.f[2];
        vars->f104->mode_flags &= 0xFFF9;
    }
    if (vars->body_moby && vars->f10C) {
        vu0_q length;

        moby_attach_to_joint(vars->body_moby, vars->f10C, 1, 0);
        if (moby->state_type == 3) {
            moby_set_rgb_pal(vars->f10C, r, g, b);
        }
        length = vu0_const_x(0x3FCCCCCD);
        vars->f10C->position = vu0_add_xyz(vars->f10C->position, vu0_scale_xyz(vars->f10C->basis[2], length));
        vars->f10C->position = vu0_add_xyz(vars->f10C->position, vu0_scale_xyz(vars->f10C->basis[0], length));
    }
    if (vars->carrier_moby) {
        vu0_q angle, offset, xy, zw;
        vu0_q m[3];

        moby_attach_to_joint(moby, vars->carrier_moby, 5, 0);
        xy = vu0_xy_const(0x3F000000, 0xBFC8F5C3);
        zw = vu0_z_const(0);
        angle = vu0_join(xy, zw);
        xy = vu0_pair_const_q(0xBF000000, 0);
        zw = vu0_pair_const_q(0xBE4CCCCD, 0);
        offset = vu0_join(xy, zw);
        euler_basis(m, (f32 *)&angle);
        turn_axes(vars->carrier_moby->basis, m);
        vars->carrier_moby->position = vu0_add_xyz(vars->carrier_moby->position, vu0_turn(offset, vars->carrier_moby->basis));
    }
}
