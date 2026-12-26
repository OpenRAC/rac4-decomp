/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q speed;
    vu0_q f10;
    f32 spin[4];
    vu0_q corners[24];
    vu0_q hits[24];
    f32 gravity;
    f32 f334;
    f32 size;
    u8 pad33C[4];
    s32 fly_sound;
    s32 spin_sound;
    s32 warning_sound;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 timer;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
    u8 padBC[4];
    vu0_q basis[3];
    f32 turn[4];
} Moby;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

typedef struct {
    vu0_q f00;
    Moby *from;
    s32 flags;
    u8 f18;
    u8 f19;
    f32 damage;
    s32 f20;
} Hit;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Hero;

extern Hero *current_hero;
extern s32 draw_callbacks[2];
extern s32 D_L00_00222390[2];
typedef struct {
    vu0_q place;
    u8 pad10[0x10];
    vu0_q normal;
} Contact;

extern Contact collision_hit_point;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, Moby *, s32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Hit *);
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern f32 angle_add_pal(f32, f32);
extern Sound *sound_from_handle(s16);
extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 sound_play_class_at(s32, s32, Moby *, vu0_q *, s32);
extern void vec_remove_along_axis(vu0_q *, vu0_q *, vu0_q *, f32);
extern s32 particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern void piece_burst_draw_marks(Moby *);
extern void piece_burst_draw_streaks(Moby *);

/* The last moby up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (p1 = m->parent) == 0 ? m
         : (p2 = p1->parent) == 0 ? p1
         : (p3 = p2->parent) == 0 ? p2
         : (p4 = p3->parent) == 0 ? p3
         : (p5 = p4->parent) == 0 ? p4
         : (p6 = p5->parent) == 0 ? p5
         : (p7 = p6->parent) == 0 ? p6
         : (p8 = p7->parent) == 0 ? p7 : p8;
}

/* Adds a vector to another in place. */
static __inline__ void add_to(vu0_q *v, vu0_q by) {
    *v = vu0_add_xyz(*v, by);
}

/* The z axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q r[1];

    r[0] = vu0_rotated_axis();
    return r[0];
}

/* Whether a sound of the moby still plays. */
static __inline__ s32 is_playing(s16 handle, Moby *moby) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0 && moby == sound->moby) {
        if (sound->f10) {
            alive = 1;
        }
    }
    return alive;
}

/* The square of a vector's length on the ground. */
static __inline__ f32 ground_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* Whether the burst is over: too old, too far from its parent, or nearly at rest. */
static __inline__ s32 is_over(Moby *moby, Vars *vars) {
    s32 over = 0;

    if (moby->timer > 250 || ground_square(vu0_sub_xyz(moby->position, moby->parent->position)) > 4096.0f ||
        ground_square(vars->speed) < 0.00040000005f) {
        over = 1;
    }
    return over;
}

/* Updates a burst of pieces: it flies, grows and marks what its corners hit; then it blows up. */
void piece_burst_update(Moby *moby) {
    Vars *vars = moby->vars;
    Hit hit;
    vu0_q end;
    vu0_q way;
    vu0_q drag;
    s32 i;

    moby->turn[0] = angle_add_pal(moby->turn[0], vu0_load_f(&vars->spin[0]));
    moby->turn[1] = angle_add_pal(moby->turn[1], vu0_load_f(&vars->spin[1]));
    moby->turn[2] = angle_add_pal(moby->turn[2], vu0_load_f(&vars->spin[2]));
    moby->timer++;
    switch (moby->state) {
    case 0:
        break;
    case 1:
        add_to(&moby->position, vars->speed);
        vars->speed = vu0_sub_z(vars->speed, vu0_load_x(vars->gravity));
        math_approach(&vars->size, 1.0f, 0.033333335f);
        if (moby->timer > 17 && coll_sphere_push(&moby->position, 0.4f, 2, 0)) {
            vec_remove_along_axis(&vars->speed, &vars->speed, &collision_hit_point.normal, 1.75f);
        }
        if (!is_playing(vars->fly_sound, moby)) {
            vars->fly_sound = sound_play_moby_pal(1, 4, moby);
        }
        if (!is_playing(vars->spin_sound, moby)) {
            vars->spin_sound = sound_play_moby_pal(2, 4, moby);
        }
        hit.f18 = 5;
        hit.flags = 0x9800;
        hit.damage = 100.0f;
        hit.f19 = 4;
        hit.from = moby->parent;
        hit.f20 = 0;
        if (vars->size > 0.1f) {
            for (i = 0; i < 24; i++) {
                end = vu0_add_xyz(moby->position, vu0_scale_xyz(vu0_turn_xyz(*(vars->corners + i), moby->basis), vu0_load_x(vars->size)));
                if (coll_test_line(&moby->position, &end, 0, moby, &hit)) {
                    way = vu0_resize_at(&collision_hit_point.normal, 0.020000001f);
                    way = vu0_set_w(way, vu0_w_bits(0x3E4CCCCD));
                    drag = vu0_add_xyz(way, vu0_scale_lit(up_axis(), 0.040000003f));
                    drag = vu0_set_w(drag, vu0_w_bits(0x3F19999A));
                    particle_spawn_type2(&collision_hit_point.place, &way, &drag, 0xFF202020, 0x202020, 1, 20, 10, -1);
                    *(vars->hits + i) = collision_hit_point.place;
                } else {
                    qzero_r(vars->hits + i);
                }
            }
        }
        callback_list_append_pal(draw_callbacks, piece_burst_draw_marks, moby);
        callback_list_append_pal(draw_callbacks, piece_burst_draw_streaks, moby);
        if ((u8)is_over(moby, vars)) {
            func_00474368(moby, 2, -1);
        } else if (moby->timer == 175) {
            vars->warning_sound = sound_play_moby_pal(3, 0, moby);
        }
        break;
    case 2:
        if (vars->fly_sound != -1) {
            if (is_playing(vars->fly_sound, moby)) {
                sound_stop_handle(vars->fly_sound);
            }
            vars->fly_sound = -1;
        }
        if (vars->spin_sound != -1) {
            if (is_playing(vars->spin_sound, moby)) {
                sound_stop_handle(vars->spin_sound);
            }
            vars->spin_sound = -1;
        }
        sound_play_class_at(0x16, 0, moby, 0, 0x268B);
        explosion_spawn(moby->position, 1, 25, 20, 20, 20, 45, 6, 3.0f, 8.0f, 100.0f, 32.0f, 1, 1, 1, 1, 1, 1, 0x88800,
                      0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 1,
                      moby->parent, 0, *(vu0_q *)D_L00_00222390);
        moby_damage_sphere(root_of(moby), current_hero->position, 0x88800, 2, 32.0f, 100.0f, 1.0f, 4, 1);
        moby_delete_pal(moby);
        break;
    }
}
