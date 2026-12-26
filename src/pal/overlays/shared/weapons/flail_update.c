/* cflags: @divpad -mvu0-use-vf0-vf7 -ffast-math */
/* PAL counterpart of func_L01_0044ECC0. */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;            /* 0x10 */
    u8 state;             /* 0x20 */
    u8 pad21[2];
    u8 alpha;
    MobyClass *cls;       /* 0x24 */
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 flags;            /* 0x34 */
    u8 pad36[0x44 - 0x36];
    f32 frame;            /* 0x44 */
    u8 pad48[0x54 - 0x48];
    u8 seq;               /* 0x54 */
    u8 pad55[0x15];
    u16 timer;            /* 0x6A */
    u8 pad6C[4];
    f32 scale;            /* 0x70 */
    u8 pad74[0x38];
    void *vars;           /* 0xAC */
    u8 padB0[8];
    Moby *parent;         /* 0xB8 */
    u8 padBC[2];
    u8 once;              /* 0xBE */
    u8 padBF;
    vu0_q rows[3];        /* 0xC0 */
    Vec rot;              /* 0xF0 */
};

typedef struct {
    u8 pad0[0x20];
    vu0_q m20[3];
    u8 pad50[0x10];
    vu0_q m60[3];
    u8 pad90[0x10];
    vu0_q pos;            /* 0xA0 */
    u8 padB0[0x50];
    Vec scale;            /* 0x100 */
    u8 pad110[0x25CC - 0x110];
    s32 state;            /* 0x25CC */
    u8 pad25D0[0x266D - 0x25D0];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 inventory;
    u8 pad26E8[0x2E34 - 0x26E8];
    s16 f2E34;
    u8 pad2E36[0x2EF0 - 0x2E36];
    Moby *moby;           /* 0x2EF0 */
    u8 pad2EF4[0xC];
    u8 *f2F00;          /* 0x2F00 */
    u8 pad2F04[0xC];
    s32 index;            /* 0x2F10 */
    u8 pad2F14[0x9C];
    f32 damage_multiplier;
} Hero;

typedef struct {
    u8 pad0[0xD0];
    vu0_q fD0;            /* 0xD0 */
    u8 padE0[0x20];
    vu0_q f100;           /* 0x100 */
    u8 pad110[0x20];
    vu0_q f130;           /* 0x130 */
    u8 pad140[0x1D0];
    vu0_q f310;           /* 0x310 */
    void *anim;           /* 0x320 */
    void *nextAnim;       /* 0x324 */
    u8 f328;
    u8 f329;
    u8 pad32A;
    u8 f32B;
    f32 f32C;
    u8 pad330[4];
    s32 swing_sound_handle;
    f32 f338;
    Moby *tip_moby;          /* 0x33C */
    f32 tip_scale;
    Hero *owner;          /* 0x344 */
    s32 f348;
    u8 pad34C[0x28];
    s32 rumble_handle;
    s32 f378;
    u16 f37C;
    s16 f37E;
    u8 f380[0x50];
    u8 f3D0[0x200];
    u8 f5D0[0x10];
} FlailVars;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    f32 f14;
    u32 f18;
    f32 f1C;
} TrailStyle;

typedef struct {
    u8 pad0[0xB4];
    s32 fB4[20];
    s32 f104[20];
    s32 f154[20];
    u8 pad1A4[0x218 - 0x1A4];
    s32 f218[0x22];
} HeroStats;

/* A point in memory of its own. */
typedef struct {
    vu0_q q;
} Place;

extern s32 game_frame_count;
extern s32 D_L01_0021E8A4;
extern s32 coop_campaign_active_l01;
s32 flail_first_transition_frames = 0x19;
s32 flail_second_transition_frames = 0x12;
s32 flail_transition_frames = 0x19;
s32 flail_last_draw_frame = 0;
u8 flail_swing_hit = 0;
extern HeroStats hero_stats[];
extern s32 D_L01_00222B98;
extern s32 D_L01_00222B9C;
extern s32 draw_camera_l01;
extern Vec D_L01_00242460;
extern Vec D_L01_00242480;
extern TrailStyle flail_trail_style;
extern u8 D_L01_003A6850[];
extern u8 D_L01_003A6870[];
extern u8 flail_sequence_30_motion[];
extern u8 flail_sequence_33_motion[];
extern u8 flail_owner_state_14_motion[];
extern u8 flail_sequence_32_motion[];
extern void rumble_stop_hero(s32, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void func_004534E0(s32 a0, vu0_q v, u8 *p, TrailStyle *q, u8 *r, s32 b, u8 *c);
extern f32 math_atan2_pal(f32 x, f32 y);
extern void moby_joint_world_position_pal(void *, s32, void *);
extern void moby_update_bounds(void *);
extern void func_L01_00591BD8(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 float_move_toward(f32 *, f32, f32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern s32 color_cycle_get(s32);
extern void sound_keep_playing_on_moby(s32 *, void *, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void hero_find_moby_owner(void *, Hero **);
extern s32 hero_take_weapon_message(Hero *, s32, s32, u8 *);
extern s32 weapon_get_level_pal(s32, s32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern s32 omega_mod_allows_weapon_pal(s32, s32);
extern u8 weapon_get_omega_mod(s32, s32);
extern s32 coll_line_if_near(vu0_q *, vu0_q *, s32, void *, s32);
extern void flail_spawn_hit_glow(vu0_q, vu0_q);
extern void flail_draw_trail(void *);
extern void flail_chain_init(void *);
extern void flail_chain_simulate(void *);
extern void flail_update_strikes(void *);
extern void flail_chain_draw(void *);
extern void trail_update(void *, vu0_q, void *);
extern s32 path_is_at_least_length_ntsc(void *, void *, f32);
extern void flail_trail_set_duration_ntsc(void *, void *, s32);
extern s32 sound_voice_is_active_ntsc(s32, void *);

/* Whether this is the first frame of the moby's state; marks it as seen. */
static __inline__ s32 once(Moby *moby) {
    if ((moby->once ^ 1) & 1) {
        moby->once |= 1;
        return 1;
    }
    return 0;
}

/* The larger of two floats. */
static __inline__ f32 at_least(f32 a, f32 b) {
    return a < b ? b : a;
}

/* The matrix by turned by m; one ACC for all rows. */
static __inline__ void multiply(vu0_q *out, const vu0_q *m, const vu0_q *by) {
    vu0_q a = by[0], b = by[1], c = by[2];
    vu0_q x = m[0], y = m[1], z = m[2];
    s32 acc;

    out[0] = vu0_turn_row(a, x, y, z, acc);
    out[1] = vu0_turn_row(b, x, y, z, acc);
    out[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Sets a moby's rows from its angles. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes, xy;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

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
    xy = vu0_quad_floats(cy * cz, cy * sz);
    part->rows[0] = vu0_join(xy, vu0_z_and_zero(-sy));
    xy = vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz);
    part->rows[1] = vu0_join(xy, vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    part->rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* A vector written through its address. */
static __inline__ void set_vec(vu0_q *out, vu0_q v) {
    *out = v;
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_vec(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The length of v on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Whether a changed flag is set. */
static __inline__ u8 is_other(s32 changed) {
    return changed != 0;
}

/* Adds one to the hero's count of uses. */
static __inline__ void count_use(s32 i, s32 kind) {
    if (i < 2) {
        hero_stats[i].fB4[kind]++;
    }
}

/* Adds one to the hero's count of uses of a weapon of level n. */
static __inline__ void count_level(s32 i, s32 n) {
    if (i < 2) {
        hero_stats[i].f218[n]++;
    }
}

/* Scales the second part of the weapon about its hero by the hero's size, along the axes of his hand. */
static __inline__ void squeeze(FlailVars *v, Hero *hero) {
    vu0_q rows[3];
    f32 size[4];

    rows[2] = vu0_rotated_axis();
    rows[1] = vu0_rotate_lanes(rows[2]);
    rows[0] = vu0_rotate_lanes(rows[1]);
    *(vu0_q *)size = hero->scale.q;
    size[0] = at_least(size[0], 0.0001f);
    size[1] = at_least(size[1], 0.0001f);
    size[2] = at_least(size[2], 0.0001f);
    rows[0] = vu0_resize_at(&rows[0], size[0]);
    rows[1] = vu0_resize_at_slot(&rows[1], size[1]);
    rows[2] = vu0_resize_at_slot(&rows[2], size[2]);
    {
        vu0_q turn[3];

        multiply(turn, rows, hero->m60);
        multiply(turn, hero->m20, turn);
        multiply(v->tip_moby->rows, turn, v->tip_moby->rows);
        v->tip_moby->pos = vu0_add_xyz(vu0_turn(vu0_sub_xyz(v->tip_moby->pos, hero->pos), turn), hero->pos);
    }
}

/* Counts a use of the weapon, and one at its level. */
static __inline__ void count_stats(FlailVars *v) {
    count_use(v->owner->index, 0xF);
    if (weapon_get_omega_mod(v->owner->inventory, 0xF) != 0) {
        Hero *owner = v->owner;

        count_level(owner->index, weapon_get_omega_mod(owner->inventory, 0xF));
    }
}

/* Adds one to the hero's count of swings in the air. */
static __inline__ void count_air(s32 i, s32 kind) {
    if (i < 2) {
        hero_stats[i].f104[kind]++;
    }
}

/* Adds one to the hero's count of swings. */
static __inline__ void count_swing(s32 i, s32 kind) {
    if (i < 2) {
        hero_stats[i].f154[kind]++;
    }
}

/* Updates the hero's melee weapon for a frame: sets it up, runs its two states (held and swung), turns its tip, throws
   sparks where the tip touches something, and draws its trail. */
void flail_update(Moby *moby) {
    FlailVars *v = moby->vars;
    Hero *owner;
    s32 fired = 0;
    s32 result;
    s32 slam;
    u8 info[0x50];
    vu0_q quad;

    if (v->tip_moby != 0) {
        v->tip_moby->alpha = moby->alpha;
        if (moby->flags & 1) {
            v->tip_moby->flags |= 0x41;
        } else {
            v->tip_moby->flags &= 0xFFBE;
        }
    }
    if (v->owner != 0) {
        s32 n = weapon_get_level_pal(v->owner->inventory, 0xF);

        if (n >= 98) {
            v->f37E = 2;
        } else if (n >= 9) {
            v->f37E = 1;
        }
    }
    if (moby->state == 0) {
        moby->scale = moby->cls->scale * 1.75f;
        moby->f32 = moby->f30 = 0xFF;
        moby->flags |= 0x100;
        func_L01_00591BD8(moby, 1, 1);
        hero_find_moby_owner(moby, &v->owner);
        moby->parent = v->owner->moby;
        moby_attach_to_joint(v->owner->moby, moby, 0, 0);
        moby->flags &= 0xFFFD;
        v->f32C = weapon_get_level_value(v->owner->inventory, 0xF, 0, v->owner->damage_multiplier);
        v->f328 = 0;
        moby_update_bounds(moby);
        flail_chain_init(moby);
        v->swing_sound_handle = -1;
        func_004534E0((s32)&draw_camera_l01, v->tip_moby->pos, v->f380, &flail_trail_style, v->f3D0, 0x20, v->f5D0);
        v->f310 = v->tip_moby->pos;
    }
    v->f338 = collision_ground_height(moby->parent->pos, 2, 0, 0.5f, 32.0f);
    owner = v->owner;
    result = hero_take_weapon_message(owner, 0, 1, info);
    if (result == 4 && !sound_voice_is_active_ntsc(6, moby)) {
        v->swing_sound_handle = sound_play_moby_pal(6, 0, moby);
    }
    if (result == 8) {
        s32 changed = owner->is_local != 0;

        if (changed) {
            if (D_L01_0021E8A4 == 1 && !is_other(changed)) {
                u8 level = info[0x28] / 10;

                if (level != 0 && weapon_get_omega_mod(owner->inventory, 0xF) != level && omega_mod_allows_weapon_pal(0xF, level) != 0) {
                    omega_mod_unlock(owner->inventory, level, -1, 0xF);
                }
            } else {
                count_stats(v);
            }
        }
    }

    switch (moby->state) {
    case 1:
        if (once(moby)) {
            v->nextAnim = D_L01_003A6850;
            if (v->rumble_handle >= 0) {
                rumble_stop_hero(v->rumble_handle, v->owner->f2F00);
                v->rumble_handle = -1;
            }
            if (D_L01_0021E8A4 != 1) {
                if (flail_swing_hit) {
                    count_air(v->owner->index, 0xF);
                } else {
                    count_swing(v->owner->index, 0xF);
                }
            }
            flail_swing_hit = 0;
        }
        if ((flail_transition_frames * 5 + 2) / 6 < moby->timer) {
            v->anim = D_L01_003A6850;
        }
        if (1.75f < v->tip_scale) {
            float_move_toward(&v->tip_scale, 1.75f, 0.16000001f);
            v->tip_moby->scale = v->tip_moby->cls->scale * v->tip_scale;
        }
        if (v->owner->state == 0x91 || v->owner->state == 0x14) {
            flail_transition_frames = flail_first_transition_frames;
            func_L01_00591BD8(moby, 2, -1);
        }
        break;
    case 2:
        if (once(moby)) {
            v->nextAnim = D_L01_003A6870;
            if (v->owner->state == 0x14) {
                v->nextAnim = flail_owner_state_14_motion;
            }
            v->f329 = 0;
        }
        slam = 0x91;
        if (v->tip_scale < 5.5f) {
            float_move_toward(&v->tip_scale, 5.5f, 0.14000002f);
            v->tip_moby->scale = v->tip_moby->cls->scale * v->tip_scale;
        }
        if (v->owner->state == slam) {
            void *p = v->nextAnim;

            if (p != D_L01_003A6870 && p != flail_sequence_30_motion && p != flail_sequence_33_motion) {
                v->nextAnim = D_L01_003A6870;
                moby->timer = 0;
            }
        }
        if (v->owner->moby->seq == 0x30 && v->anim != flail_sequence_30_motion) {
            v->anim = flail_sequence_30_motion;
            v->nextAnim = flail_sequence_30_motion;
        }
        if (v->owner->moby->seq == 0x32) {
            v->anim = flail_sequence_32_motion;
            v->nextAnim = flail_sequence_32_motion;
            sound_keep_playing_on_moby(&v->swing_sound_handle, moby, 3);
        } else {
            sound_stop_handle(v->swing_sound_handle);
        }
        if (v->owner->moby->seq == 0x33) {
            v->anim = flail_sequence_33_motion;
            v->nextAnim = flail_sequence_33_motion;
        } else {
            v->f329 = 0;
        }
        if (v->owner->moby->seq == 0x33 && v->owner->moby->frame < 8.0f) {
            v->f329 = 0;
        }
        if ((flail_transition_frames * 5 + 2) / 6 < moby->timer) {
            v->anim = v->nextAnim;
        }
        if (v->owner->state != 0x91 && v->owner->state != 0x14) {
            flail_transition_frames = flail_second_transition_frames;
            func_L01_00591BD8(moby, 1, -1);
        }
        break;
    }

    flail_chain_simulate(moby);
    if (path_is_at_least_length_ntsc(&draw_camera_l01, v->f380, 0.1f) != 0) {
        if (D_L01_0021E8A4 != 0 || coop_campaign_active_l01 != 1 || moby->state == 2) {
            callback_list_append_pal(&D_L01_00222B98, flail_chain_draw, moby);
        }
    }
    if (moby->state == 1 && (flail_transition_frames * 5 + 2) / 6 < moby->timer) {
        moby_attach_to_joint(moby, v->tip_moby, 1, 0);
        if (D_L01_0021E8A4 == 1 && v->owner != 0 && v->owner->f2E34 != 0) {
            squeeze(v, v->owner);
        }
        moby_joint_world_position_pal(v->tip_moby, 0, &quad);
        if ((u32)(v->owner->moby->seq - 7) < 2 || v->owner->state == 0x7D) {
            if (game_frame_count > v->f348) {
                if (coll_sphere_push(&quad, 0.3f, 0, (s32)moby->parent) != 0) {
                    vu0_q up, away, sparks;

                    up = unit_of(D_L01_00242480.q);
                    away = unit_of(vu0_sub_xyz(D_L01_00242460.q, v->f310));
                    sparks = unit_of(vu0_add_xyz(vu0_scale_xyz(away, vu0_const_x(0x40400000)), up));
                    flail_spawn_hit_glow(D_L01_00242460.q, sparks);
                    fired = 1;
                    v->f310 = D_L01_00242460.q;
                }
            }
        }
    } else {
        vu0_q d;

        v->tip_moby->flags &= 0xFFBE;
        d = vu0_sub_xyz(v->tip_moby->pos, v->f100);
        if (v->owner->moby->seq == 0x2F) {
            d = vu0_sub_xyz(v->f100, v->fD0);
        }
        v->tip_moby->rot.f[1] = -math_atan2_pal(length_xy(d), vec_z(d));
        v->tip_moby->rot.f[2] = math_atan2_pal(vec_x(d), vec_y(d));
        euler_basis(v->tip_moby, v->tip_moby->rot.f);
        if (coll_line_if_near(&v->tip_moby->pos, &v->f130, 2, moby, 0) != 0) {
            Place pos, hit;
            vu0_q up;

            pos.q = owner->moby->pos;
            hit.q = D_L01_00242460.q;
            up = vu0_resize_at(&owner->moby->rows[2], 1.15f);
            pos.q = vu0_add_xyz(pos.q, up);
            if (coll_test_line(&pos.q, &v->f130, 2, moby, 0) != 0) {
                vu0_q diff = vu0_sub_xyz(v->tip_moby->pos, hit.q);

                if (0.1f < length_of(diff)) {
                    diff = vu0_resize_at(&diff, 0.1f);
                    v->tip_moby->pos = hit.q;
                    v->tip_moby->pos = vu0_add_xyz(v->tip_moby->pos, diff);
                }
            } else {
                v->tip_moby->pos = v->f130;
            }
        } else {
            v->tip_moby->pos = v->f130;
        }
        moby_update_bounds(v->tip_moby);
    }
    if (moby->state == 2) {
        v->f37C++;
        flail_update_strikes(moby);
    } else {
        v->f37C = 0;
        v->f32B = 0;
    }
    if (moby->state == 2) {
        flail_trail_set_duration_ntsc(&draw_camera_l01, v->f380, 0x25);
    } else {
        flail_trail_set_duration_ntsc(&draw_camera_l01, v->f380, 0x11);
    }
    flail_trail_style.f14 = v->tip_scale * 0.3f;
    flail_trail_style.f1C = v->tip_scale * 0.1f;
    if (v->f37E == 2) {
        u32 c = color_cycle_get(0x30);

        flail_trail_style.f10 = c;
        flail_trail_style.f18 = c & 0xFFFFFF;
    }
    if (moby->state == 2 && game_frame_count != flail_last_draw_frame) {
        trail_update(&draw_camera_l01, v->tip_moby->pos, v->f380);
        flail_last_draw_frame = game_frame_count;
        if (path_is_at_least_length_ntsc(&draw_camera_l01, v->f380, 0.1f) != 0) {
            if (D_L01_0021E8A4 != 0 || coop_campaign_active_l01 != 1) {
                callback_list_append_pal(&D_L01_00222B9C, flail_draw_trail, moby);
            }
        }
    }
    if (fired) {
        if (v->f378 == -1) {
            v->f378 = sound_play_moby_pal(7, 4, moby);
        }
    } else if (v->f378 != -1 && v->f348 < game_frame_count) {
        sound_stop_handle(v->f378);
        v->f378 = -1;
    }
    if (moby->timer <= 0xFFFE) {
        moby->timer++;
    }
    v->f348 = game_frame_count;
}
