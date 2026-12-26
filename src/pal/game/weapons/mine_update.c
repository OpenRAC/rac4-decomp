/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x10];
    f32 scale;
    u8 pad28[0x46 - 0x28];
    u8 kind;
} Class;

struct MineVars;

typedef struct Moby {
    u8 pad0[0xC];
    f32 bounding_radius;
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    Class *cls;
    u8 pad28[4];
    u8 hit_slot;
    u8 pad2D[3];
    u8 f30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x60 - 0x36];
    s32 color;
    u8 pad64[3];
    u8 f67;
    u8 pad68[8];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    s32 f9C;
    u8 padA0[0xAC - 0xA0];
    struct MineVars *vars;
    u8 padB0[8];
    struct Moby *parent;
    s16 type;
    u8 padBE[0xF0 - 0xBE];
    f32 rot[3];
} Moby;

typedef struct MineVars {
    u8 pad0[0x30];
    Moby *attached_moby;
    u8 pad34[0xC];
    vu0_q velocity;
    u8 pad50[0x10];
    vu0_q f60;
    u8 pad70[0x10];
    s16 f80;
    s16 f82;
    f32 f84;
    u8 pad88[4];
    Moby *f8C;
    f32 f90;
    u8 f94;
    s16 f96;
    Moby *f98;
    s16 f9C;
    s16 f9E;
    s32 fA0;
    f32 fA4;
    f32 fA8;
    s32 sound_handle;
    f32 fB0;
    f32 fB4;
    s32 fB8;
    u8 padBC[4];
    u16 owner_index;
    s16 fC2;
    u8 fC4;
    u8 fC5;
    s16 fC6;
    u8 padC8[0xC];
    f32 damage;
    f32 splash_damage;
    s32 fuse_timer;
    s32 damage_flags;
    u8 padE4[0x110 - 0xE4];
    vu0_q f110;
    u8 pad120[0x30];
    vu0_q f150;
    u8 pad160[0x1F0 - 0x160];
    u8 f1F0;
    Moby *f1F4;
    s32 f1F8;
    s32 f1FC;
    s32 f200;
} MineVars;

typedef struct {
    u8 pad0[0xF0];
    vu0_q fF0;
    u8 pad100[0x404 - 0x100];
    s16 f404;
    u8 pad406[4];
    s16 damage_boost_timer;
    u8 pad40C[0x22F0 - 0x40C];
    Moby *weapon_moby;
    u8 pad22F4[0x2663 - 0x22F4];
    u8 weapons_disabled;
    u8 pad2664[0x26E4 - 0x2664];
    s32 inventory;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 damage_multiplier;
} Hero;

struct Unit;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(struct Unit *, s32);
} Methods;

typedef struct Unit {
    u32 id;
    u8 pad4[0x10];
    Methods *methods;
    u8 pad18[0x2B8 - 0x18];
    struct Unit *f2B8;
    u8 pad2BC[0x25CC - 0x2BC];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 f2659;
    u8 pad265A[0x266D - 0x265A];
    u8 f266D;
    u8 pad266E[0x2DF0 - 0x266E];
    s32 f2DF0;
} Unit;

typedef struct {
    u8 pad0[0x18];
    Moby *hit;
    s32 count;
    Vector pos;
    Vector f30;
    Vector normal;
} Contact;

typedef struct {
    vu0_q v;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    f32 f1C;
    s32 f20;
    s32 pad24[3];
} DamageRecord;

typedef struct {
    u8 pad0[0x20];
    Moby *f20;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

typedef struct {
    s32 pad0;
    s32 f4;
    u8 pad8[0x54];
    Moby *f5C;
} Link;

typedef struct {
    s32 pad0[9];
    s16 pad24;
    s16 f26;
    s32 pad28[4];
} Item;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} SoundInstance;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Body;

typedef struct {
    u8 pad0[0x2E8];
    f32 f2E8;
} Health;

typedef struct {
    u16 pos[3];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 f18;
} MineMessage;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x218 - 0xC];
    s32 f218;
    u8 pad21C[0x258 - 0x21C];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Net;

typedef struct {
    s16 indices[64];
} List;

extern s32 is_online_game;
extern s32 game_frame_count;
extern f32 mine_damage_scale_per_extra;
extern s32 object_id_type_mask;
extern s32 object_id_type_shift;
extern s32 D_00221380[2];
extern void *D_0022131C;
extern s32 water_areas;
extern s32 water_area_count;
extern Contact coll_hit;
extern HitSlot D_002398C0[];
extern Moby *found_mobys[];
extern s32 mine_team_colors[];
extern Moby *target_mobys[];
extern List mine_lists[];
extern s32 mine_dme_message_type[];
extern s32 current_level;
extern Net online_session_state_pal;

extern void moby_apply_neutral_light(Moby *);
extern s32 color_cycle_get(s32);
extern void moby_delete_pal(Moby *);
extern Hero *hero_get_by_index(s16);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern f32 weapon_level_stat(s32, s32, s32, s32);
extern s16 weapon_get_omega_mod(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_short(s16 *);
extern void moby_emit_burn_effects(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern Hit *func_004756A8(Moby *, s32, s32);
extern Unit *moby_resolve_from_parents(Moby *);
extern void func_00416D80(Moby *, Hero *, Moby *);
extern Link *moby_get_motion_vars_pal(Moby *);
extern void func_00474368(Moby *, u8, s32);
extern Item *omega_mod_def_get(s32);
extern Item *alpha_mod_def_get(s32);
extern void charge_attached_update(Moby *, MineVars *, s16, s32, s32, s32, s32);
extern void moby_timed_attachment_update(Moby *, MineVars *, s16, s32, s32);
extern s32 gravity_apply_magnetic_surface(vu0_q *, vu0_q *, vu0_q *, s32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 water_surface_height(vu0_q, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void particle_spawn_over_floor(vu0_q *, vu0_q *, u32, f32, f32);
extern u8 *weapon_def_get_pal(s32, s32);
extern f32 math_sin(f32);
extern f32 angle_add_pal(f32, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 weapon_can_damage_moby(s32, Moby *, s32);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern s32 collision_hit_material(void);
extern void water_disturb_surface(s32, s32, s32, f32, f32, f32, f32);
extern Moby *water_ripple_spawn(void *, u8, u8, f32, f32);
extern void particle_spawn_gray_speck(vu0_q *, vu0_q *, s32, s32);
extern Unit *moby_get_guber(Moby *);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 mine_probe_ground(vu0_q);
extern vu0_q func_004FF150(vu0_q, vu0_q);
extern vu0_q vector_random_in_box(f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 func_00415788(f32, f32, f32);
extern void mine_link_effects_init_ntsc(Moby *);
extern s32 moby_pvar_header_word08(Moby *);
extern void mine_find_ground_point(Moby *, vu0_q *, vu0_q *);
extern void mine_offset_along_normal(Moby *, vu0_q *, f32);
extern f32 mine_height_of_point(Moby *, vu0_q *);
extern void mine_flatten_velocity(Moby *);
extern s32 coll_sphere_mobys(vu0_q *, s32, Moby *, DamageRecord *, f32);
extern s32 coll_sphere_push(vu0_q *, s32, Moby *, f32);
extern void math_approach(f32 *, f32, f32);
extern void platform_move_pose(Moby *, Moby *, vu0_q, f32 *, vu0_q *, f32 *);
extern SoundInstance *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern Health *func_0053E038(Moby *);
extern s32 func_00513820(Hero *);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 sound_is_playing_on_moby_pal(Moby *, s16);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s16 weapon_get_level_pal(s32, s32);
extern void damage_record_init_pal(DamageRecord *, Moby *, s32, f32, vu0_q);
extern void moby_wobble_pal(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 mine_ignores_moby(Moby *);
extern f32 angle_wrap(f32);
extern Body *moby_get_damage_vars_pal(Moby *);
extern void hero_apply_gravity(f32, Unit *, vu0_q *, vu0_q *);
extern void dme_send_app(s32, s32, s32, s32, s32, MineMessage *);
extern void explosion_small_spawn(Moby *, vu0_q, s32, f32, f32);
extern void moby_index_list_remove(Moby *, List *);
extern void mine_delete(Moby *);
extern void mine_explode(Moby *, Hero *, s32);
extern void mine_draw_link_ntsc(Moby *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void shadow_blob_add(Moby *, f32, f32);

/* The collision flags of a mine. */
s32 mine_ground_test_flags = 2;

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The length of the x and y part of v. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Whether a and b are more than limit and a margin apart. */
static __inline__ s32 is_farther(vu0_q a, vu0_q b, f32 limit) {
    return length(vu0_sub_xyz(a, b)) > limit + 4.0f;
}

/* v with a length of one; a zero vector stays zero. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;
    vu0_q *at = &r;

    r = v;
    vu0_normalize(at);
    return r;
}

static __inline__ void normalize(vu0_q *v) {
    *v = unit(*v);
}

static __inline__ void add_z(vu0_q *p, vu0_q z) {
    *p = vu0_add_z(*p, z);
}

static __inline__ s32 has(u64 bits, s32 mask) {
    return (bits & mask) != 0;
}

static __inline__ void place_z(vu0_q *p, f32 z) {
    *p = vu0_set_z(*p, vu0_float_x(z));
}

static __inline__ void advance(f32 *p, f32 step) {
    *p = angle_add_pal(*p, step);
}

static __inline__ void add_to(vu0_q *p, vu0_q v) {
    *p = vu0_add_xyz(*p, v);
}

/* The z axis. */
static __inline__ vu0_q axis(void) {
    vu0_q saved[1];

    saved[0] = vu0_rotated_axis();
    return saved[0];
}

static __inline__ vu0_q ones(void) {
    vu0_q saved[1];

    saved[0] = vu0_ones_here();
    return saved[0];
}

static __inline__ void store_ones(vu0_q *p) {
    *p = ones();
}

static __inline__ vu0_q load(const vu0_q *v) {
    return *v;
}

/* v turned about the z axis into the frame at an angle. */
static __inline__ vu0_q turn(vu0_q out, vu0_q v, f32 angle) {
    f32 sc[2];
    f32 x, y, z;
    s32 vf15;
    vu0_q r;

    r = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(r);
    sc[1] = vec_x(__builtin_prot3w(r));
    x = vec_x(v);
    y = vec_y(v);
    z = vec_z(v);
    return vu0_set_xyz(out, vu0_join(vu0_quad_floats(x * sc[1] + y * sc[0], y * sc[1] - x * sc[0]), vu0_z_and_zero(z)));
}

/* Tilts the object towards a surface with this normal. */
static __inline__ void tilt(Moby *moby, vu0_q r, f32 step) {
    f32 x = vec_x(r);
    f32 y = vec_y(r);
    f32 z = vec_z(r);

    moby->rot[0] = func_00415788(moby->rot[0], -math_atan2_pal(__builtin_sqrtf(x * x + z * z), y), step);
    moby->rot[1] = func_00415788(moby->rot[1], math_atan2_pal(z, x), step);
}

/* The last hit on the object, if it is in the mask. */
static __inline__ Hit *last_hit(Moby *moby, s32 mask, s32 kind) {
    if (moby->hit_slot == 0xFF || (&D_002398C0[0] + moby->hit_slot)->moby != moby) {
        return 0;
    }
    return func_004756A8(moby, mask, kind);
}

/* The unit of an object when it is a player, else 0. */
static __inline__ Unit *player_of(Moby *moby) {
    Unit *unit = moby_get_guber(moby);
    Unit *player = 0;

    if (unit != 0) {
        player = ((unit->id & object_id_type_mask) >> object_id_type_shift) ? 0 : unit;
    }
    return player;
}

/* Moves a player's position down to its body. */
static __inline__ void lower(Moby *moby, Body *body, vu0_q *out, vu0_q *pos) {
    Unit *player = player_of(moby);

    if (player != 0) {
        hero_apply_gravity(-body->f14, player, out, pos);
    }
}

static __inline__ s32 sound_playing(Moby *moby, s32 id) {
    s32 playing = 0;
    SoundInstance *sound = sound_from_handle(id);

    if (sound != 0 && moby == sound->f1C) {
        playing = sound->f10 != 0;
    }
    return playing;
}

static __inline__ void stop_sound(Moby *moby, MineVars *vars) {
    SoundInstance *sound = sound_from_handle(vars->sound_handle);

    if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
        sound_stop_handle(vars->sound_handle);
        vars->sound_handle = -1;
    }
}

/* Back to the colour of the mine's owner. */
static __inline__ void reset_color(Moby *moby, MineVars *vars) {
    moby->color = vars->f1F8;
    if (vars->f1FC == 2) {
        moby->color = color_cycle_get(0x80);
    }
}

static __inline__ void set_vec(vu0_q *p, vu0_q v) {
    *p = v;
}

/* A direction at an angle, with a random speed upwards. */
static __inline__ vu0_q spray(f32 angle, f32 size) {
    f32 sc[2];
    f32 x, y;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    y = sc[0] * size;
    x = sc[1] * size;
    return vu0_join(vu0_quad_xy(x, y), vu0_z_float(rand_range_pal(0.0600000024f, 0.13000001f)));
}

static __inline__ void copy_vec(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

static __inline__ void set_angle(f32 *p, f32 angle) {
    *p = angle;
}

/* Raises the homing speed up to a limit. */
static __inline__ void speed_up(MineVars *vars, f32 gain, f32 limit) {
    vars->f84 += gain;
    if (vars->f84 > limit) {
        vars->f84 = limit;
    }
}

/* The hero's damage upgrades. */
static __inline__ s32 upgrades(Hero *hero) {
    return hero != 0 ? alpha_mod_installed_count(hero->inventory, 6, 4) : 0;
}

/* Whether a surface material keeps nothing on it. */
static __inline__ s32 is_loose(s32 material) {
    switch (material) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
    case 12:
    case 13:
        return 1;
    }
    return 0;
}

/* How much of a time span has passed, from 0 to 1. */
static __inline__ void fade(f32 *t, s32 time, f32 length) {
    *t = (f32)time / length;
    *t = *t < 1.0f ? *t : 1.0f;
    *t = *t > 0.0f ? *t : 0.0f;
}

/* A coordinate as a 10.6 fixed point number. */
static __inline__ void pack_to(u16 *word, f32 x) {
    u16 fixed;

    x = x < 1024.0f ? x : 1024.0f;
    x = x > 0.0f ? x : 0.0f;
    fixed = (s32)(x * 64.0f);
    *word = fixed;
}

static __inline__ u16 pack_coordinate(f32 x) {
    u16 word;

    pack_to(&word, x);
    return word;
}

static __inline__ void pack_position(u16 *out, vu0_q v) {
    out[0] = pack_coordinate(vec_x(v));
    out[1] = pack_coordinate(vec_y(v));
    out[2] = pack_coordinate(vec_z(v));
}

/*
 * Updates a thrown mine: flight, water, landing or sticking to a surface, arming, homing on the nearest target and going off.
 * The disc reads three slots before anything is written to them, and so does this:
 * - facing_up, whose w lane turn() keeps, in the bounce off another mine (0x250(sp), read at 41852C) and in the landing
 *   (0x270(sp), read at 418E2C);
 * - part, compared with the hit object also when the target has no part (0x2B0(sp), read at 41A05C).
 */
void func_00417038__pal(Moby *moby) {
    MineVars *vars = moby->vars;
    Hero *hero;
    s32 moving;
    s32 line_hit;
    vu0_q dir, prev, hover;
    f32 f, k;

    if (vars->f1FC == 0) {
        if (is_online_game != 1 || moby->state != 0) {
            moby->alpha = 0x80;
        }
    } else {
        moby->alpha = 0x60;
        moby->flags |= 0xA00;
        moby_apply_neutral_light(moby);
        if (vars->f1FC == 2) {
            moby->color = color_cycle_get(0x80);
        }
    }
    f = 0.0f;
    moving = 0;
    if (vars->owner_index >= 10) {
        moby_delete_pal(moby);
        return;
    }
    hero = hero_get_by_index(vars->owner_index);
    if (hero == 0 || hero->moby == 0 || hero->moby->state == 0xFE || hero->moby->state == 0xFD ||
        moby->parent->type != hero->moby->type || moby->parent != hero->moby) {
        mine_explode(moby, hero, 0);
        return;
    }
    if (moby->state == 0) {
        vars->fuse_timer = hero->damage_boost_timer;
        vars->damage = weapon_get_level_value(hero->inventory, 6, 0, (s32)hero->damage_multiplier);
        if (vars->damage == 0.0f) {
            vars->damage = weapon_level_stat(6, 0, 0, 1);
        }
        vars->splash_damage = weapon_get_level_value(hero->inventory, 6, 1, (s32)hero->damage_multiplier);
        if (vars->splash_damage == 0.0f) {
            vars->splash_damage = weapon_level_stat(6, 0, 1, 1);
        }
        vars->damage_flags = 0;
        if (weapon_get_omega_mod(hero->inventory, 6) == 3) {
            vars->damage_flags |= 0x800000;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 7) {
            vars->damage_flags |= 0x80;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 8) {
            vars->damage_flags |= 0x40;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 6) {
            vars->damage_flags |= 0x100;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 5) {
            vars->damage_flags |= 0x400;
        }
        vars->fC6 = 0;
        if (weapon_get_omega_mod(hero->inventory, 6) == 1) {
            vars->fC6 = 2;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 4) {
            vars->fC6 = 0x10;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 2) {
            vars->fC6 = 4;
        }
        if (is_online_game == 1) {
            moby->collision = 0;
        }
    } else {
        if (is_online_game == 1) {
            moby->collision = moby->cls->collision;
        }
        if ((f32)vars->fuse_timer > 0.0f && timer_tick_pal(&vars->fuse_timer) == 2) {
            vars->damage *= 0.25f;
            vars->splash_damage *= 0.25f;
        }
    }
    if ((f32)vars->fuse_timer > 0.0f) {
        moby_emit_burn_effects(D_00221380, moby, pcpyld_asm(0, vu0_z_const(0)), 0xFFFF, 0.6f, moby->color, 0);
    }
    {
        Hit *hit = last_hit(moby, 0x0FFFFFFF, 0);

        if (hit != 0 && (hit->f20 == 0 || (hit->f20->type != 0x268B && hit->f20->type != 0x1099)) && moby->state != 0) {
            s32 ok = 1;

            if (hit->f20 != 0) {
                Unit *unit = moby_resolve_from_parents(hit->f20);

                if (unit != 0 && hit->f20->type != 0x23FA && unit->methods->f1C(unit, hero->team)) {
                    ok = 0;
                }
            }
            if (ok) {
                if (is_online_game == 1) {
                    vars->fC5 = 1;
                }
                func_00416D80(moby, hero, 0);
            }
        }
    }
    moby->hit_slot = 0xFF;
    if (moby->state == 0x20) {
        if (vars->attached_moby == 0 || vars->attached_moby->state == 0xFE || vars->attached_moby->state == 0xFD || moby_get_motion_vars_pal(vars->attached_moby) == 0 ||
            (moby_get_motion_vars_pal(vars->attached_moby)->f4 & 0x100)) {
            func_00474368(moby, 0x80, -1);
        } else {
            Item item = *omega_mod_def_get(2);

            charge_attached_update(moby, vars, (s16)((item.f26 * 5 + 2) / 6), 0x10, 0x40, 0x80, 1);
        }
        if (moby->state == 0x80) {
            mine_explode(moby, hero, 0);
        }
        return;
    }
    if (moby != 0 && hero != 0 && moby->state == 0x40) {
        if (vars->attached_moby == 0 || vars->attached_moby->state == 0xFE || vars->attached_moby->state == 0xFD || moby_get_motion_vars_pal(vars->attached_moby) == 0 ||
            (moby_get_motion_vars_pal(vars->attached_moby)->f4 & 0x100) || (vars->attached_moby->flags & 1)) {
            func_00474368(moby, 0x80, -1);
        } else {
            Item item;

            item = *omega_mod_def_get(2);
            moby_timed_attachment_update(moby, vars, (s16)((item.f26 * 5 + 2) / 6), 0x80, 1);
        }
        if (moby->state == 0x80) {
            mine_explode(moby, hero, 0);
        }
        return;
    }
    dir = unit(vars->f60);
    if (hero != 0 && moby->state == 0 &&
        (hero->weapons_disabled != 0 || hero->moby->alpha < 0x40 || hero->health <= 0.0f || (f32)hero->f404 > 0.0f)) {
        moby->flags |= 0x41;
    } else {
        moby->flags &= ~0x41;
    }
    if (hero == 0 ||
        (!(hero->weapon_moby != 0 && (hero->weapon_moby->type == 0x1098 || hero->weapon_moby->type == 0x2094)) && moby->state == 0)) {
        mine_delete(moby);
        return;
    }
    if (moby->state == 0) {
        if (hero->weapon_moby == 0 || (hero->weapon_moby->type != 0x1098 && hero->weapon_moby->type != 0x2094)) {
            mine_delete(moby);
        }
        return;
    }
    moby->flags &= ~0x100;
    prev = load(&moby->pos);
    if (!(moby->state & 4)) {
        if (vars->f94 == 0) {
            if (gravity_apply_magnetic_surface(&vars->f60, &moby->pos, &vars->velocity, vars->f82 == -1, 0.00472f)) {
                vars->f82 = -1;
            } else {
                vars->f82 = 1;
            }
            {
                vu0_q at = moby->pos;

                moby->pos = vu0_add_xyz(vars->velocity, at);
            }
        } else {
            vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x39CD855A));
            if (rand_below_pal(4) == 0) {
                vu0_q up;
                f32 height = water_surface_height(moby->pos, &up);

                up = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3E800000));
                particle_spawn_over_floor(&moby->pos, &up, 0x88A0A0A0, rand_range_pal(0.05f, 0.1f) * 210000.0f, height);
            }
        }
    }
    {
        DamageRecord damage;
        s32 extra;
        vu0_q up, side;

        damage.f10 = moby;
        damage.f14 = vars->damage_flags | 0x81801;
        damage.f1C = vars->damage;
        damage.f20 = 1;
        damage.v = vars->velocity;
        if (vars->f82 == -1) {
            up = vars->f60;
            up = unit(up);
        } else {
            up = axis();
        }
        unit(damage.v);
        side = unit(vu0_cross_xyz(up, damage.v, up));
        damage.v = unit(vu0_cross_xyz(side, up, side));
        damage.v = vu0_add_xyz(damage.v, up);
        damage.v = vu0_set_w(damage.v, vu0_w_bits(0x45AFDF66));
        damage.f18 = 2;
        damage.f19 = weapon_def_get_pal(6, 0)[0x2F];
        if (is_online_game == 1) {
            damage.f19 = 3;
        }
        damage.f1A = moby->type;
        extra = upgrades(hero);
        if (extra > 0) {
            damage.f14 |= 0x20;
            damage.f19 += extra;
            damage.v = vu0_scale_xyz(damage.v, vu0_float_x(extra * mine_damage_scale_per_extra + 1.0f));
        }

        if ((moby->state & 4) || vars->f80 < 0xD4) {
            vu0_q lift, moved;

            if (vars->f82 == -1) {
                hover = vars->f60;
            } else {
                hover = axis();
            }
            moved = vu0_resize_own(hover, 0.7f);
            set_vec(&lift, moved);
            hover = moved;
            fade(&f, game_frame_count - vars->fB8, 5.33333349f);
            moved = vu0_resize_own(hover, vars->fB0 * math_sin(vars->fB4) * f);
            hover = moved;
            hover = vu0_add_xyz(lift, hover);
            moby->pos = vu0_sub_xyz(moby->pos, hover);
        } else {
            hover = vu0_zero_r();
        }
        line_hit = 0;
        if (is_online_game == 1) {
            player_mobys_restore_collision_except(hero->team);
        }
        if (!(moby->state & 4)) {
            line_hit = coll_test_line(&prev, &moby->pos, 0, moby, 0);
            if (!(coll_hit.hit != 0 &&
                  ((coll_hit.hit->type == moby->type && coll_hit.hit != vars->f1F4) ||
                   weapon_can_damage_moby(hero->team, coll_hit.hit, 0)))) {
                line_hit = coll_test_line(&prev, &moby->pos, mine_ground_test_flags, moby, 0);
            }
            if (line_hit) {
                moby->flags |= 0x4000;
            }
            moby->pos = vu0_add_xyz(moby->pos, hover);
        }
        if (is_online_game == 1) {
            player_mobys_clear_collision();
        }
        if (!(moby->state & 4)) {
            if (line_hit) {
                s32 can;
                vu0_q vel;
                f32 vz;

                can = weapon_can_damage_moby(hero->team, coll_hit.hit, 0) != 0;
                if (can) {
                    f32 far = length(vu0_sub_xyz(coll_hit.hit->pos, moby->pos));
                    f32 reach = 6.0f;

                    damage.f1C = vars->splash_damage + (reach - far) / reach * (vars->damage - vars->splash_damage);
                    if (damage.f1C > 0.0f && weapon_get_omega_mod(hero->inventory, 6) != 2) {
                        moby_damage_queue(coll_hit.hit, &damage);
                    }
                }
                vel = vars->velocity;
                if (collision_hit_material() == 2) {
                    vz = dot(vars->velocity, unit(*(vu0_q *)&coll_hit.normal));
                } else {
                    vz = vec_z(vel);
                }
                if (vars->f94 == 0 && collision_hit_material() == 0 && vz < 0.0f) {
                    vu0_q splash;
                    vu0_q drop;
                    Moby *ring;
                    s32 i;

                    water_disturb_surface(water_areas, water_area_count, 1, vec_x(moby->pos), vec_y(moby->pos), 0.5f, -0.35f);
                    vars->velocity = vu0_zero();
                    vars->f94 = 1;
                    vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0xBCF5C290));
                    splash = moby->pos;
                    splash = vu0_copy_z(splash, *(vu0_q *)&coll_hit.pos);
                    ring = water_ripple_spawn(&splash, 3, 0, 2.0f, 1.025f);
                    if (ring != 0) {
                        ring->alpha = 0x70;
                    }
                    for (i = 0; i < 16; i++) {
                        f32 angle = rand_angle_pal();
                        f32 size = rand_range_pal(0.0f, 0.0600000024f);
                        s32 life;

                        drop = spray(angle, size);
                        life = rand_int_pal(0x5A, 0x78);
                        particle_spawn_gray_speck(&splash, &drop, rand_below_pal(2), life);
                    }
                } else if (vars->f94 != 0 || collision_hit_material() != 0) {
                    if (coll_hit.hit != 0 && can && coll_hit.hit->type != moby->type && hero != 0 &&
                        coll_hit.hit != hero->moby) {
                        func_00416D80(moby, hero, coll_hit.hit);
                        if (moby->state != 1) {
                            Unit *player;

                            moby->pos = *(vu0_q *)&coll_hit.pos;
                            player = player_of(moby);
                            if (player == 0 || player->f2659 == 0) {
                                place_z(&moby->pos, collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f));
                            }
                            moby->pos = vu0_add_xyz(moby->pos, hover);
                        }
                    } else if (coll_hit.hit != 0 && coll_hit.hit->type == moby->type) {
                        vu0_q facing_up;

                        *(vu0_q *)&coll_hit.normal = vu0_sub_xyz(moby->pos, coll_hit.hit->pos);
                        if (is_online_game != 1 && vars->f1F0 != 0 && vars->f1F4 != 0 && vars->f1F4->type == moby->type &&
                            vars->f1F4->state != 0xFE && vars->f1F4->state != 0xFD) {
                            vu0_q away;

                            normalize((vu0_q *)&coll_hit.normal);
                            vars->velocity = func_004FF150(vars->velocity, *(vu0_q *)&coll_hit.normal);
                            vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3ECCCCCD));
                            away = vector_random_in_box(1.0f);
                            away = vu0_set_z(away, vu0_float_x(rand_range_pal(0.3f, 0.5f)));
                            away = vu0_resize_own(away, rand_range_pal(0.0600000024f, 0.100000009f));
                            vars->velocity = vu0_add_xyz(vars->velocity, away);
                        } else {
                            normalize((vu0_q *)&coll_hit.normal);
                            vars->velocity = func_004FF150(vars->velocity, *(vu0_q *)&coll_hit.normal);
                            vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3ECCCCCD));
                        }
                        k = 0.05235988f;
                        facing_up = turn(facing_up, *(vu0_q *)&coll_hit.normal, moby->rot[2]);
                        tilt(moby, facing_up, k);
                        moby->pos = prev;
                        mine_link_effects_init_ntsc(moby);
                        vars->f1F4 = coll_hit.hit;
                        vars->f1F0 = rand_int_pal(10, 25);
                    } else if ((coll_hit.hit != 0 && hero != 0 && coll_hit.hit != hero->moby) || coll_hit.count > 0) {
                        s32 loose = is_loose(collision_hit_material());

                        if (vars->f94 != 0 || loose) {
                            func_00416D80(moby, hero, coll_hit.hit);
                            moby->pos = *(vu0_q *)&coll_hit.pos;
                            moby->pos = vu0_add_xyz(moby->pos, hover);
                            vu0_resize_copy(func_004FF150(vars->velocity, *(vu0_q *)&coll_hit.normal), 0.0400000028f);
                            dir = unit(*(vu0_q *)&coll_hit.normal);
                        } else {
                            vu0_q facing_up, land, push, normal, moved;
                            f32 facing, fall;
                            s32 stick;

                            land = *(vu0_q *)&coll_hit.pos;
                            if (coll_hit.hit != 0) {
                                moving = moby_pvar_header_word08(coll_hit.hit);
                            }
                            moby->pos = *(vu0_q *)&coll_hit.pos;
                            moved = vu0_resize_at((vu0_q *)&coll_hit.normal, 0.00388000021f);
                            push = moved;
                            add_to(&moby->pos, moved);
                            vars->velocity = func_004FF150(vars->velocity, *(vu0_q *)&coll_hit.normal);
                            vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F19999A));
                            normal = unit(*(vu0_q *)&coll_hit.normal);
                            facing = dot(normal, dir);
                            if (collision_hit_material() == 2) {
                                set_vec(&vars->f60, vu0_resize_at((vu0_q *)&coll_hit.normal, 0.00472f));
                                fall = dot(vars->velocity, normal) * 0.5f;
                                moved = vu0_resize_own_ones((vu0_q *)&coll_hit.normal, -fall);
                                add_to(&vars->velocity, moved);
                                if (vars->fB0 == 0.0f) {
                                    vars->fB0 = fall * 4.0f;
                                    vars->fB4 = vz > 0.0f ? 0.7853982f : -2.3561945f;
                                    vars->fB8 = game_frame_count;
                                }
                            } else {
                                vars->velocity = vu0_scale_z(vars->velocity, vu0_const_x(0x3F000000));
                                if (vars->fB0 == 0.0f) {
                                    f32 angle;

                                    vars->fB0 = fabs_asm(vec_z(vel)) * 2.0f;
                                    angle = -2.3561945f;
                                    if (vec_z(vel) > 0.0f) {
                                        angle = 0.7853982f;
                                    }
                                    set_angle(&vars->fB4, angle);
                                    vars->fB8 = game_frame_count;
                                }
                            }
                            stick = 0;
                            if (facing > 0.70700002f && vz < 0.0f) {
                                if (collision_hit_material() == 2) {
                                    vu0_q ground;

                                    mine_find_ground_point(moby, &ground, &moby->pos);
                                    if (dot(vu0_sub_xyz(ground, moby->pos), normal) > 0.0f) {
                                        moby->pos = ground;
                                    }
                                    moved = vu0_resize_at((vu0_q *)&coll_hit.normal, dot(vars->velocity, normal) * -2.0f);
                                    add_to(&vars->velocity, moved);
                                    stick = 1;
                                } else {
                                    f32 z = collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f);

                                    if (current_level == 0x30) {
                                        z = mine_probe_ground(moby->pos);
                                    }
                                    moby->pos = vu0_max_z(moby->pos, vu0_float_x(z));
                                    vars->velocity = vu0_scale_z(vars->velocity, vu0_const_x(0xBF800000));
                                }
                                if (length(vars->velocity) < 0.0100000007f || moving != 0) {
                                    s32 n;
                                    s32 i;

                                    vars->velocity = vu0_zero_r();
                                    moby->f30 = 0x40;
                                    moby->state |= 4;
                                    n = coll_sphere_mobys(&moby->pos, mine_ground_test_flags, moby, 0, 0.35f);
                                    for (i = 0; i < n; i++) {
                                        if (player_of(found_mobys[i]) != 0) {
                                            mine_explode(moby, hero, 0);
                                            return;
                                        }
                                    }
                                    moby->collision = moby->cls->collision;
                                    moby->f9C = 0;
                                    if (coll_hit.hit != 0 && moving != 0) {
                                        vars->f8C = coll_hit.hit;
                                    }
                                    if (stick) {
                                        vars->f82 = -1;
                                    }
                                } else {
                                    moby->pos = vu0_add_xyz(moby->pos, hover);
                                }
                            } else {
                                moby->pos = vu0_add_xyz(moby->pos, hover);
                            }
                            normal = vu0_add_xyz(vu0_resize_at(&push, 0.01f), land);
                            if (coll_test_line(&normal, &moby->pos, mine_ground_test_flags, 0, 0)) {
                                moby->pos = *(vu0_q *)&coll_hit.pos;
                            }
                            k = 0.05235988f;
                            facing_up = turn(facing_up, *(vu0_q *)&coll_hit.normal, moby->rot[2]);
                            tilt(moby, facing_up, k);
                        }
                    }
                }
            }
        } else {
            vu0_q ground;

            if (vars->f1FC == 0) {
                math_approach(&moby->scale, moby->cls->scale * 1.85f, moby->cls->scale * 0.05f);
            }
            mine_find_ground_point(moby, &ground, &moby->pos);
            if (vars->f8C != 0) {
                /* The usual test for an object that is gone; the null check repeats the one above. */
                if (vars->f8C == 0 || vars->f8C->state == 0xFE || vars->f8C->state == 0xFD) {
                    moby->f67 = 1;
                    vars->f8C = 0;
                } else if (coll_hit.hit != 0) {
                    moving = moby_pvar_header_word08(coll_hit.hit);
                    if (moving != 0) {
                        platform_move_pose(moby, vars->f8C, moby->pos, moby->rot, &moby->pos, moby->rot);
                    }
                    if (length(vu0_sub_xyz(moby->pos, ground)) < 0.2f) {
                        moby->pos = ground;
                        vars->f80 = 0;
                        if (coll_hit.hit != 0) {
                            moving = moby_pvar_header_word08(coll_hit.hit);
                            if (moving != 0) {
                                vars->f8C = coll_hit.hit;
                            }
                        }
                    }
                }
                if (moving == 0) {
                    moby->state = 1;
                    stop_sound(moby, vars);
                    mine_flatten_velocity(moby);
                    vars->f8C = 0;
                    vars->f80 = 0xDC;
                }
            } else if (!(moby->state & 0x10)) {
                if (length(vu0_sub_xyz(moby->pos, ground)) < 0.2f) {
                    moby->pos = ground;
                    vars->f80 = 0;
                    if (coll_hit.hit != 0 && moby_pvar_header_word08(coll_hit.hit) != 0) {
                        vars->f8C = coll_hit.hit;
                    }
                } else {
                    moby->state = 1;
                    stop_sound(moby, vars);
                    reset_color(moby, vars);
                    mine_flatten_velocity(moby);
                    vars->f80 = 0xDC;
                }
            }
            {
                s32 lost = 0;

                if (vars->f98 != 0) {
                    Unit *player = player_of(vars->f98);
                    Health *health;

                    if (player != 0 && (player->f25D4 == 0x14 || player->f25CC == 0x7A || player->f2DF0 != 0)) {
                        lost = 1;
                    }
                    health = func_0053E038(vars->f98);
                    if (health != 0 && health->f2E8 <= 0.0f) {
                        lost = 1;
                    }
                }
                if (!(vars->f98 != 0 && vars->f98->state != 0xFE && vars->f98->state != 0xFD && lost == 0 &&
                      (vars->f98->flags & 0x1000))) {
                    if (moby->state & 0x10) {
                        moby->state = 1;
                        stop_sound(moby, vars);
                        reset_color(moby, vars);
                        mine_flatten_velocity(moby);
                        vars->f98 = 0;
                        vars->f80 = 0xDC;
                        store_ones(&vars->f110);
                        store_ones(&vars->f150);
                        vars->fC4 = 0;
                        if (is_online_game == 1) {
                            moby->f67 = 1;
                        }
                    }
                }
            }
            if (vars->f98 != 0 && (moby->state & 0x10)) {
                DamageRecord touch;
                s32 extra;
                vu0_q step, point;
                f32 power;

                advance(&vars->f90, 0.38397247f);
                if (is_online_game == 1) {
                    moby->color = color_mix_pal(mine_team_colors[func_00513820(hero)], 0x80FFFFFF, math_sin(vars->f90) * 0.5f + 0.5f);
                } else if (vars->f1FC == 2) {
                    moby->color = color_cycle_get(0x80);
                } else {
                    moby->color = color_mix_pal(0x8000FFFF, 0x800000FF, math_sin(vars->f90) * 0.5f + 0.5f);
                }
                if (sound_is_playing_on_moby_pal(moby, vars->sound_handle) == 0) {
                    vars->sound_handle = sound_play_moby_pal(1, 4, moby);
                }
                if (is_online_game == 1) {
                    if (weapon_get_level_pal(hero->inventory, 6) == 0) {
                        speed_up(vars, 0.0032000002f, 0.16000001f);
                    } else {
                        speed_up(vars, 0.0096000005f, 0.24000001f);
                    }
                } else {
                    speed_up(vars, 0.016000001f, 0.48000002f);
                }
                if (vars->f96 == 1) {
                    mine_offset_along_normal(moby, &moby->pos, 0.0600000024f);
                    if (timer_tick_short(&vars->f9E)) {
                        vars->f9E = 6;
                        vars->f96 = 2;
                    }
                } else if (vars->f96 == 2) {
                    mine_offset_along_normal(moby, &moby->pos, -0.0600000024f);
                    if (timer_tick_short(&vars->f9E)) {
                        vars->f96 = 0;
                    }
                }
                step = vu0_sub_xyz(vars->f98->pos, moby->pos);
                {
                    vu0_q moved = vu0_resize_own(step, vars->f84);

                    copy_vec(&step, &moved);
                }
                moby->pos = vu0_add_xyz(moby->pos, step);
                touch.f19 = 3;
                power = hero != 0 ? weapon_get_level_value(hero->inventory, 6, 0, (s32)hero->damage_multiplier) : weapon_level_stat(6, 0, 0, 1);
                damage_record_init_pal(&touch, moby, 0x801, power, step);
                touch.f19 = weapon_def_get_pal(6, 0)[0x2F];
                if (is_online_game == 1) {
                    touch.f19 = 3;
                }
                touch.f14 = vars->damage_flags;
                extra = upgrades(hero);
                if (extra > 0) {
                    touch.f14 |= 0x20;
                    touch.f19 += extra;
                    touch.v = vu0_scale_xyz(touch.v, vu0_float_x(extra * mine_damage_scale_per_extra + 1.0f));
                }
                point = moby->pos;
                mine_offset_along_normal(moby, &point, 0.35f);
                if (alpha_mod_installed_count(hero->inventory, 6, 5) > 0) {
                    /* Read and not used: the copy is on the disc (4196EC, 0x90(sp)). */
                    Item item = *alpha_mod_def_get(5);
                }
                if (is_online_game == 1) {
                    player_mobys_restore_collision_except(hero->team);
                }
                if (coll_sphere_mobys(&point, 0x1000, moby, &touch, 0.55f)) {
                    Moby *hit = coll_hit.hit;

                    if (hit != 0 && (hit->flags & 0x1000) && hit->type != 0x363 && hit->type != 0x1099 &&
                        hit->type != 0x458 && hit->type != 0x365 && hit->type != 0x367) {
                        moby->f67 = 1;
                    }
                }
                if (is_online_game == 1) {
                    player_mobys_clear_collision();
                }
                point = moby->pos;
                mine_offset_along_normal(moby, &point, 0.45f);
                if (is_online_game == 1) {
                    player_mobys_restore_collision_except(hero->team);
                }
                if (coll_sphere_push(&point, mine_ground_test_flags, moby, 0.45f)) {
                    moby->pos = vu0_add_xyz(moby->pos, vu0_sub_xyz(*(vu0_q *)&coll_hit.f30, point));
                }
                if (is_online_game == 1) {
                    player_mobys_clear_collision();
                }
                if (timer_tick_short(&vars->f9C)) {
                    moby->f67 = 1;
                }
            }
            {
                moby_wobble_pal(moby, &vars->fA4, &vars->fA8, 0.5235988f, 0.0104719764f, 0.00593411969f);
                if (moby->state & 4) {
                    vars->velocity = vu0_sub_xyz(moby->pos, prev);
                }
            }
        }
        if (vars->f1FC != 0 && vars->f200 > 0 && vars->f80 > 0) {
            moby_emit_burn_effects(D_00221380, moby, 0, 0xFFFF, 1.0f, -1, 0);
        }
        if (!(moby->state & 2) && timer_tick_short(&vars->f80)) {
            moby->state |= 2;
            vars->f98 = 0;
        }
        {
            Hit *hit = last_hit(moby, 0x81800, 0);

            if (hit != 0 && mine_ignores_moby(hit->f20) == 0 && hit->f20->type != moby->type) {
                s32 ok = 1;
                Unit *unit = moby_resolve_from_parents(hit->f20);

                if (unit != 0) {
                    unit->methods->f1C(unit, hero->team);
                    ok = 0;
                }
                if (ok) {
                    moby->f67 = 1;
                }
            }
        }
        moby->hit_slot = 0xFF;
        if (moby->state & 4) {
            if (vars->fB0 > 0.05f) {
                vars->fB0 *= 0.985599995f;
                if (vars->fB0 < 0.05f) {
                    vars->fB0 = 0.05f;
                }
            }
            fade(&f, game_frame_count - vars->fB8, 5.33333349f);
            vars->fB4 = angle_add_pal(vars->fB4, 0.125663713f);
            if (vars->f82 == -1) {
                vu0_q lift;

                lift = vu0_resize_own(vars->f60, 0.7f);
                moby->pos = vu0_add_xyz(moby->pos, lift);
                lift = vu0_resize_own(lift, vars->fB0 * math_sin(vars->fB4) * f);
                moby->pos = vu0_add_xyz(moby->pos, lift);
            } else {
                add_z(&moby->pos, vu0_float_x(vars->fB0 * math_sin(vars->fB4) * f));
                add_z(&moby->pos, vu0_const_x(0x3F333333));
            }
        }
        if (moby->state & 2) {
            moby->rot[0] = angle_wrap(moby->rot[0] + 0.1f);
            moby->rot[2] = angle_wrap(moby->rot[2] + 0.1f);
            if (!(moby->state & 4)) {
                moby->f67 = 1;
                goto done;
            }
            {
                s32 near = 0;

                if (hero != 0 && length_xy(vu0_sub_xyz(hero->fF0, moby->pos)) < 1.4f &&
                    fabs_asm(mine_height_of_point(moby, &hero->fF0)) < 0.9f) {
                    near = has(moby->state, 0x10);
                }
                if ((u8)near) {
                    moby->f67 = 1;
                    goto done;
                }
            }
            if ((game_frame_count & 3) == (((s32)moby >> 8) & 3)) {
                vu0_q point;
                Moby *target;
                s32 i;
                Moby *best = 0;
                f32 best_distance = 0.0f;
                f32 range = 12.0f;

                for (i = 0, target = target_mobys[0]; target != 0; target = target_mobys[++i]) {
                    Body *body;
                    Health *health;
                    f32 distance;

                    if (target->collision == 0) {
                        continue;
                    }
                    if (target->cls->kind != 5 && target->cls->kind != 0xD && target->cls->kind != 1 && target->cls->kind != 0x10) {
                        continue;
                    }
                    if (target->type == 0x20D7) {
                        continue;
                    }
                    body = moby_get_damage_vars_pal(target);
                    if (body != 0) {
                        point = target->pos;
                        lower(target, body, &point, &target->pos);
                    } else {
                        point = target->pos;
                    }
                    if ((u8)is_farther(moby->pos, point, range)) {
                        continue;
                    }
                    if (weapon_can_damage_moby(hero->team, target, 0) == 0) {
                        continue;
                    }
                    if (length(vu0_sub_xyz(moby->pos, point)) < 2.0f) {
                        func_00416D80(moby, hero, target);
                        break;
                    }
                    {
                        vu0_q delta = vu0_sub(moby->pos, point);

                        delta = vu0_set_z(delta, vu0_float_x(vec_z(delta) * 0.5f));
                        distance = length(delta);
                    }
                    health = func_0053E038(target);
                    if (health != 0 && health->f2E8 <= 0.0f) {
                        continue;
                    }
                    if (distance < range && fabs_asm(mine_height_of_point(moby, &point)) - target->bounding_radius * 0.5f < 3.0f &&
                        (vars->f98 == 0 || vars->f98->state == 0xFE || vars->f98->state == 0xFD || vars->fC4 == 0) &&
                        (best == 0 || distance < best_distance)) {
                        best = target;
                        best_distance = distance;
                    }
                }
                if (best != 0) {
                    vu0_q from, to;
                    Link *link;
                    Moby *part;

                    from = moby->pos;
                    mine_offset_along_normal(moby, &from, 1.0f);
                    to = best->pos;
                    mine_offset_along_normal(moby, &to, 2.0f);
                    link = moby_get_motion_vars_pal(best);
                    if (link != 0 && link->f5C != 0) {
                        part = link->f5C;
                    }
                    if (coll_test_line(&from, &to, mine_ground_test_flags, moby, 0) == 0 || coll_hit.hit == best || coll_hit.hit == part) {
                        Unit *unit;

                        moby->state |= 0x10;
                        if (vars->sound_handle != -1) {
                            if (sound_playing(moby, 3)) {
                                stop_sound(moby, vars);
                            }
                            vars->sound_handle = -1;
                        }
                        sound_play_moby_pal(0, 0, moby);
                        vars->f98 = best;
                        vars->f84 = 0.0f;
                        vars->f9C = 500;
                        vars->f96 = 1;
                        vars->f9E = 6;
                        set_vec(&vars->f110, vu0_scale_xyz(ones(), vu0_const_x(0x3FE00000)));
                        set_vec(&vars->f150, vu0_scale_xyz(ones(), vu0_const_x(0x3F400000)));
                        vars->fC4 = 1;
                        if (is_online_game == 1) {
                            moby->color = mine_team_colors[func_00513820(hero)];
                        } else if (vars->f1FC == 2) {
                            moby->color = color_cycle_get(0x80);
                        } else {
                            moby->color = 0x8000FFFF;
                        }
                        unit = moby_get_guber(best);
                        if (unit != 0) {
                            s32 kind = (unit->id & object_id_type_mask) >> object_id_type_shift;

                            if (kind == 0 || kind == 2) {
                                s32 ok = 0;

                                if (kind == 0) {
                                    ok = unit->f266D != 0;
                                } else if (kind == 2 && unit->f2B8 != 0) {
                                    ok = unit->f2B8->f266D != 0;
                                }
                                if (ok) {
                                    MineMessage message;

                                    message.f18 = 0xE;
                                    message.f14 = (hero->player_index << 16) | vars->fC2;
                                    message.fC = 0x20;
                                    message.f10 = unit->id;
                                    message.f8 = online_session_state_pal.f218;
                                    pack_position(message.pos, best->pos);
                                    if (online_session_state_pal.f258 == 0) {
                                        dme_send_app(online_session_state_pal.f7F8 | 0x40, online_session_state_pal.f8, -1, mine_dme_message_type[0], 0x1C, &message);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
done:
        if (vars->fA0 < 0) {
            explosion_small_spawn(moby, moby->pos, -1, 0.33f, 0.0f);
            moby_index_list_remove(moby, &mine_lists[hero->player_index]);
            mine_delete(moby);
            return;
        }
        if (coll_test_line(&prev, &moby->pos, mine_ground_test_flags, moby, 0)) {
            moby->pos = prev;
            if (coll_hit.hit == 0 || mine_ignores_moby(coll_hit.hit) == 0) {
                moby->f67 = 1;
            }
        }
        if (moby->f67 != 0 && hero != 0 && !(moby->state & 0x20)) {
            mine_explode(moby, hero, 0);
            return;
        }
        callback_list_append_pal(&D_0022131C, mine_draw_link_ntsc, moby);
        shadow_blob_add(moby, 0.25f, 0.0f);
    }
}
