/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x24 - 0x14];
    f32 scale;
    u8 pad28[0x44 - 0x28];
    u16 flags;
} MobyClass;

typedef struct {
    s32 timer;
    f32 damage;
    f32 speed;
    u8 pad0C[4];
    vu0_q velocity;
    vu0_q target;
    u8 trail[8];
    s16 trail_start;
    s16 trail_end;
    u8 pad3C[4];
    f32 marker_alpha;
    f32 marker_size;
} Orb;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Orb *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *owner;
    s16 classId;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    vu0_q push;
    u8 pad10[8];
    u8 f18;
    u8 pad19;
    s16 classId;
    u8 pad1C[4];
    s32 flags;
    u8 pad24[0x30 - 0x24];
} Damage;

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} Hit;

typedef struct {
    u8 pad0[0x2EF0];
    s32 moby;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 team;
} Player;

typedef struct {
    s32 value;
} IntSetting;

typedef struct {
    s16 value;
} ShortSetting;

typedef struct {
    f32 value;
} FloatSetting;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Damage *);
extern s32 coll_sphere_push(vu0_q *, s32, f32, Moby *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 timer_tick(s32 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_delete(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern void damage_record_init(Damage *, Moby *, s32, vu0_q, f32);
extern vu0_q direction_turn_towards(vu0_q, vu0_q, s32, f32);
extern void sound_stop_moby_voices(void *, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, Damage *);
extern s32 artillery_shell_pick_target_l05(Moby *, Orb *);
extern void artillery_shell_emit_exhaust_l05(Moby *, Orb *);
extern void artillery_marker_draw_l05(void *);

s32 artillery_shell_rise_frames = 0x50;
IntSetting artillery_shell_hidden_frames = {0xa};
IntSetting artillery_marker_frames = {0x3c};
IntSetting artillery_shell_warning_frames = {5};
IntSetting artillery_shell_fall_frames = {0xc8};
FloatSetting artillery_shell_size_scale = {2.0f};
FloatSetting artillery_shell_trigger_radius = {0.2f};
FloatSetting artillery_shell_blast_radius = {1.5f};
FloatSetting artillery_shell_turn_rate = {0.008f};
FloatSetting artillery_shell_spin_speed = {0.09308423f};
FloatSetting artillery_shell_drop_height = {20.0f};
FloatSetting artillery_shell_regrow_rate = {0.03f};
FloatSetting artillery_shell_gravity = {10.0f};
IntSetting D_0022218C = {0x3c};
extern ShortSetting artillery_shell_trail_start_size;
extern ShortSetting artillery_shell_trail_end_size;
extern s32 D_00222898;
extern s32 zero_vector[2];
extern Player *current_hero;
extern Hit collision_hit;
extern s32 coll_sphere_hits[];
extern Player *hero_list[];

/* Returns the length of a vector's x, y, z. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Returns the horizontal length of a vector. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Returns the vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Sets the z of a vector. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Subtracts `z` from a vector's z. */
static __inline__ void sink(vu0_q *v, f32 z) {
    *v = vu0_sub_z(*v, vu0_float_x(z));
}

/* Builds the moby's three axes from three Euler angles. */
static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Hides the moby and switches off its collision, probably. */
static __inline__ void hide(Moby *moby) {
    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    sound_stop_moby_voices(moby, 1);
}

/* Undoes hide: restores the flags and the class's collision value. */
static __inline__ void show(Moby *moby) {
    moby->flags &= 0xFFBE;
    moby->flags |= moby->class_data->flags & 0x1000;
    moby->collision = moby->class_data->collision;
}

/* Returns 1 the first time after the state flag bit is cleared, and sets it. */
static __inline__ s32 first_run(Moby *moby) {
    u8 f = moby->fBE;

    if ((f ^ 1) & 1) {
        moby->fBE = f | 1;
        return 1;
    }
    return 0;
}

/* Returns 1 when the hit moby is a live one of class 0x186D or 0x10A9. */
static __inline__ s32 hit_shot(Hit *hit) {
    Moby *moby = hit->moby;
    s32 found = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->classId == 0x186D || moby->classId == 0x10A9)) {
        found = 1;
    }
    return (u8)found;
}

/* Returns the vector (0, 0, 1, 0). */
static __inline__ vu0_q up(void) {
    vu0_q v;

    v = vu0_set_x(v, vu0_const_x(0));
    v = vu0_set_y(v, vu0_const_x(0));
    v = vu0_set_z(v, vu0_const_x(0x3F800000));
    return vu0_set_w(v, vu0_w_bits(0));
}

/* Returns 1 when the hit moby is in state 3. */
static __inline__ s32 is_marking(Hit *hit) {
    return hit->moby->state == 3;
}

/* Stores the sum of two vectors. */
static __inline__ void add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Tests a path for a hit; an enemy's shot that waits in its third state goes on to the fourth when it is hit. */
static __inline__ s32 trace(Damage *damage, vu0_q *to, vu0_q *from, Moby *owner) {
    s32 hit;

    player_mobys_restore_collision_except(hero_list[0] ? hero_list[0]->team : -1);
    hit = coll_test_line(from, to, 0, owner, damage);
    if (hit) {
        if (hit_shot(&collision_hit) && is_marking(&collision_hit)) {
            moby_set_state(collision_hit.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Updates a falling shell: it climbs, waits while a spot near the hero is picked and marked, then drops onto the spot from
 * above and explodes on whatever it hits or when its time runs out. v in up() is read before it is set, as on the disc: all
 * four of its lanes are set there one by one. */
void artillery_shell_update_l05(Moby *moby) {
    Damage damage;
    vu0_q next;
    Orb *shell = moby->vars;
    f32 t;
    s32 hit;
    s32 count;
    s32 i;

    switch (moby->state) {
    case 1: {
        vu0_q heading = up();

        t = (f32)shell->timer / (f32)artillery_shell_rise_frames;
        moby->scale = moby->class_data->scale * artillery_shell_size_scale.value * t;
        shell->trail_start = (f32)artillery_shell_trail_start_size.value * t;
        shell->trail_end = (f32)artillery_shell_trail_end_size.value * t;
        heading = direction_turn_towards(unit_of(shell->velocity), heading, 1, artillery_shell_turn_rate.value);
        shell->velocity = vu0_resize_at(&heading, length_xyz(shell->velocity));
        moby->angle[2] = math_atan2(vec_x(shell->velocity), vec_y(shell->velocity));
        moby->angle[1] = -math_atan2(length_xy(shell->velocity), vu0_lane_z(shell->velocity));
        add(&next, &moby->position, &shell->velocity);
        moby->angle[0] = angle_add(moby->angle[0], artillery_shell_spin_speed.value);
        euler_basis(moby, moby->angle);
        moby->position = next;
        artillery_shell_emit_exhaust_l05(moby, shell);
        if (timer_tick(&shell->timer)) {
            moby_set_state(moby, 2, -1);
            hide(moby);
            shell->timer = artillery_shell_hidden_frames.value;
        }
        break;
    }
    case 2:
        if (timer_tick(&shell->timer)) {
            moby_set_state(moby, 3, -1);
            if (artillery_shell_pick_target_l05(moby, shell) == 0) {
                moby_delete(moby);
                return;
            }
            shell->timer = artillery_marker_frames.value;
            sound_play_moby(1, 0, moby);
        }
        break;
    case 3:
        callback_list_append(&D_00222898, artillery_marker_draw_l05, moby);
        if (timer_tick(&shell->timer)) {
            moby_set_state(moby, 4, -1);
            shell->timer = artillery_shell_warning_frames.value;
        }
        break;
    case 4:
        callback_list_append(&D_00222898, artillery_marker_draw_l05, moby);
        if (timer_tick(&shell->timer)) {
            moby_set_state(moby, 5, -1);
            show(moby);
            shell->velocity = vu0_zero();
            set_z(&shell->velocity, -shell->speed);
            moby->angle[2] = math_atan2(vec_x(shell->velocity), vec_y(shell->velocity));
            moby->angle[1] = -math_atan2(length_xy(shell->velocity), vu0_lane_z(shell->velocity));
            euler_basis(moby, moby->angle);
            moby->position = shell->target;
            moby->position = vu0_add_z(moby->position, vu0_load_x(artillery_shell_drop_height.value));
            shell->timer = artillery_shell_fall_frames.value;
        }
        break;
    case 5:
        if (first_run(moby)) {
            shell->marker_alpha = 0.0f;
            shell->marker_size = 0.0f;
        }
        if (shell->timer < 0x14) {
            shell->marker_alpha -= 0.05f;
            shell->marker_alpha = shell->marker_alpha < 0.0f ? 0.0f : shell->marker_alpha;
            shell->marker_size = shell->marker_size < 2.5f ? shell->marker_size : 2.5f;
        } else {
            shell->marker_alpha += 0.05f;
            shell->marker_size += 0.15f;
            shell->marker_alpha = shell->marker_alpha < 1.0f ? shell->marker_alpha : 1.0f;
            shell->marker_size = shell->marker_size < 2.5f ? shell->marker_size : 2.5f;
        }
        callback_list_append(&D_00222898, artillery_marker_draw_l05, moby);
        t = moby->scale / moby->class_data->scale + artillery_shell_regrow_rate.value * artillery_shell_size_scale.value;
        t = t > artillery_shell_size_scale.value ? artillery_shell_size_scale.value : t;
        moby->scale = moby->class_data->scale * t;
        t *= 1.0f / artillery_shell_size_scale.value;
        shell->trail_start = (f32)artillery_shell_trail_start_size.value * t;
        shell->trail_end = (f32)artillery_shell_trail_end_size.value * t;
        add(&next, &moby->position, &shell->velocity);
        sink(&shell->velocity, artillery_shell_gravity.value * 0.00027777777f);
        damage_record_init(&damage, moby->owner, 0x400001, shell->velocity, *(f32 *)((u8 *)shell + 4));
        damage.classId = moby->classId;
        damage.push = vu0_sub_xyz(moby->position, moby->owner->position);
        damage.push = vu0_set_z(damage.push, vu0_const_x(0));
        damage.push = vu0_resize_at(&damage.push, 1.6666667f);
        damage.push = vu0_set_w(damage.push, vu0_w_bits(0x45AFDF66));
        damage.flags |= 1;
        damage.f18 = 3;
        hit = trace(&damage, &next, &moby->position, moby->owner);
        if (hit || coll_sphere_push(&moby->position, 1, artillery_shell_trigger_radius.value, moby->owner) || timer_tick(&shell->timer)) {
            count = coll_test_sphere(&moby->position, artillery_shell_blast_radius.value, 0, moby->owner, &damage);
            for (i = 0; i < count; i++) {
                if (coll_sphere_hits[i] == current_hero->moby) {
                    moby->owner->fBE |= 4;
                }
            }
            sound_play_moby(0, 0, moby);
            explosion_spawn(moby->position, 1, 0xF, 10, 10, 10, 0x19, 0, 0.75f, 0.0f, 0.0f, 0.0f,
                  0, 1, 0, 0, 0, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)zero_vector);
            hide(moby);
            moby_set_state(moby, 6, -1);
            return;
        }
        moby->position = next;
        artillery_shell_emit_exhaust_l05(moby, shell);
        break;
    case 6:
        if (first_run(moby)) {
            shell->timer = D_0022218C.value;
        }
        if (timer_tick(&shell->timer)) {
            moby_delete(moby);
        }
        break;
    }
}
