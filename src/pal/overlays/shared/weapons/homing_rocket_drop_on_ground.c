/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Body;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    Body *body;
    u8 pad28[0xAC - 0x28];
    struct Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 target;
    s32 owner;
} Player;

typedef struct Vars {
    vu0_q position;
    vu0_q velocity;
    vu0_q spot;
    u8 pad30[0x3E - 0x30];
    u8 wait;
    u8 pad3F[0x98 - 0x3F];
    Player *player;
} Vars;

extern vu0_q collision_hit_point[];
extern Player *hero_pointers_pal[];
extern Moby *sphere_hit_mobys[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 timer_tick_byte(u8 *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern void ground_sheet_spawn(vu0_q, vu0_q, Player *);

/* Writes the up axis. */
static __inline__ void set_up(vu0_q *out) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    *out = up[0];
}

/* Reads the heading and returns the up axis that goes with it. */
static __inline__ vu0_q start_axes(vu0_q *heading, const vu0_q *velocity) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    *heading = *velocity;
    return axis[0];
}

/* Vector operations on vectors in memory. */
static __inline__ void add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

static __inline__ void sub(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

static __inline__ void scale(vu0_q *out, const vu0_q *a, f32 s) {
    *out = vu0_scale_xyz(*a, vu0_lit_x(s));
}

/* The object number that belongs to a player slot, -1 for none. */
static __inline__ s32 target_owner(s32 target) {
    if (target >= 0 && hero_pointers_pal[target] != 0) {
        target = hero_pointers_pal[target]->owner;
    } else {
        target = -1;
    }
    return target;
}

/* Fills the list of objects near a point and returns their number. */
static __inline__ s32 find_near(vu0_q *at, s32 target, Moby *own, f32 radius) {
    s32 count;

    player_mobys_restore_collision_except(target_owner(target));
    count = coll_test_sphere(at, 0x81, own, 0, radius);
    player_mobys_clear_collision();
    return count;
}

/* Looks for the spot a homing shot flies to: a random point ahead of it, or an object of two kinds near there. */
void homing_rocket_drop_on_ground(Moby *moby) {
    Vars *vars = moby->vars;

    if (timer_tick_byte(&vars->wait)) {
        vu0_q side, front, point, end;
        vu0_q up, heading, place, right, ahead, normal;
        s32 count;
        s32 i;

        vars->wait = (rand_int_pal(8, 12) * 5 + 2) / 6;
        up = start_axes(&heading, &vars->velocity);
        side = vu0_cross_xyz(heading, up, heading);
        vu0_normalize(&side);
        right = side;
        front = vu0_cross_xyz(up, right, up);
        vu0_normalize(&front);
        ahead = front;
        moby_joint_world_position_pal(moby, 1, &point);
        place = point;
        place = vu0_sub_xyz(place, vu0_scale_xyz(up, vu0_const_x(0x41C80000)));
        right = vu0_scale_xyz(right, vu0_float_x(rand_range_signed_pal(0.0f, 5.0f)));
        ahead = vu0_scale_xyz(ahead, vu0_float_x(rand_range_pal(0.0f, 50.0f)));
        place = vu0_add_xyz(place, right);
        place = vu0_add_xyz(place, ahead);
        end = place;
        set_up(&normal);
        if (coll_test_line(&point, &end, 0x82, 0, 0)) {
            vu0_q face;

            vars->spot = collision_hit_point[0];
            face = collision_hit_point[2];
            vu0_normalize(&face);
            normal = face;
        } else {
            vars->spot = end;
        }
        count = find_near(&vars->spot, vars->player->target, vars->player->moby, 4.0f);
        for (i = 0; i < count; i++) {
            if ((sphere_hit_mobys[i] != 0 && sphere_hit_mobys[i]->body != 0 && sphere_hit_mobys[i]->body->kind == 5) ||
                (sphere_hit_mobys[i] != 0 && sphere_hit_mobys[i]->body != 0 && sphere_hit_mobys[i]->body->kind == 13)) {
                vu0_q step;

                set_up(&step);
                scale(&step, &step, 2.0f);
                add(&point, &sphere_hit_mobys[i]->position, &step);
                set_up(&step);
                scale(&step, &step, 4.0f);
                sub(&end, &point, &step);
                if (coll_test_line(&point, &end, 0x82, 0, 0)) {
                    vu0_q face;

                    vars->spot = collision_hit_point[0];
                    face = collision_hit_point[2];
                    vu0_normalize(&face);
                    normal = face;
                }
            }
        }
        ground_sheet_spawn(vars->spot, normal, vars->player);
    }
}
