/* cflags: @divpad -mvu0-use-vf0-vf4 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Hero Hero;

/* What the flier keeps between frames. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x50 - 0x20];
    s16 timer;
    u8 pad52[0x5C - 0x52];
    Hero *target;
    u8 pad60[0x10];
    f32 speed;
} Vars;

/* The flier itself. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

/* The player it follows. */
struct Hero {
    u8 pad0[0xF0];
    vu0_q position;
    u8 pad100[0x2EBC - 0x100];
    s32 tint[13];
    void *moby;
};

/* Ends the flier: called when its time is up or it has arrived. */
extern void pickup_effect_release(Moby *);
/* Called every frame while there is a target. */
extern void spark_glow_ring_spawn(Moby *, Hero *);
/* Counts a timer down; nonzero once it has run out. */
extern s32 timer_tick_short(s16 *);
/* Moves a value towards a goal by at most a step. */
extern f32 math_approach(f32 *, f32, f32);
/* Takes two points and a fraction; gives the flier's position. */
extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);
/* Fills an array with points of a moby; 0 when it gives none. */
extern s32 moby_get_random_volume_points(void *, vu0_q *, s32, s32);
/* A random number between two others. */
extern f32 rand_range_pal(f32, f32);
/* Adds one spark: position, velocity, drag, then two colours and the rest. */
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
/* Called with the player's moby, a colour and the player's tint. */
extern void moby_set_tint(void *, s32, u32, void *);
/* Called with the flier once it has arrived. */
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);

/* The square of the distance between a and b. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The part of a spark's velocity that is its drag. */
static __inline__ vu0_q drag_share(void) {
    return vu0_const_x(0x3E800000);
}

/* What the drag of a spark has more in z. */
static __inline__ vu0_q drag_fall(void) {
    return vu0_const_x(0xBDA3D70B);
}

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_own_ones(vu0_square(v)), saved));
}

/* x between low and high. */
static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    x = high < x ? high : x;
    return low > x ? low : x;
}

/* Flies towards the player it follows, faster and faster; when it gets there it breaks up in sparks round the player
 * and tints the player. */
void spark_glow_fly_to_player(Moby *moby) {
    Vars *vars = moby->vars;
    Hero *target = vars->target;
    Hero *who; /* The disc keeps the target in a second register for the distance. */
    vu0_q way;
    f32 length, part;

    if (target == 0) {
        if (moby->state == 3) {
            pickup_effect_release(moby);
        }
        return;
    }
    spark_glow_ring_spawn(moby, target);
    if (timer_tick_short(&vars->timer)) {
        pickup_effect_release(moby);
        return;
    }
    who = target;
    /* Speed up, but never past the player. */
    way = vu0_sub_xyz(target->position, vars->position);
    length = length_of(way);
    math_approach(&vars->speed, 0.6f, 0.008f);
    vars->speed = clamp(vars->speed, 0.0f, length);
    part = vars->speed / length;
    moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(way, vu0_float_x(part)));
    vars->position = gravity_move_point(moby->position, moby->position, -0.5f);
    if (distance_squared(who->position, vars->position) < 0.010000001f) {
        struct { f32 v[4]; } __attribute__((aligned(16))) points[32];
        s32 n;

        /* The disc keeps this empty count over the 32 points. */
        for (n = 31; n != -1; n--) {
        }
        if (moby_get_random_volume_points(target->moby, (vu0_q *)points, 32, -1)) {
            vu0_q velocity, drag;
            s32 i;
            for (i = 0; i < 32; i++) {
                f32 size, rate;
                vu0_q out = vu0_sub_xyz(*(vu0_q *)&points[i], target->position);

                /* 1 to 3 units a second away from the player. */
                rate = rand_range_pal(1.0f, 3.0f) * 0.020000001f;
                velocity = vu0_resize_at(&out, rate);
                drag = vu0_scale_xyz(velocity, drag_share());
                drag = vu0_add_z(drag, drag_fall());
                /* The w lanes carry a size and twice that size. */
                size = rand_range_pal(0.1f, 0.2f);
                velocity = vu0_set_w(velocity, vu0_w_float(size));
                drag = vu0_set_w(drag, vu0_w_float(vec_w(velocity) * 2.0f));
                particle_spawn_type2((vu0_q *)&points[i], &velocity, &drag, 0xF0707080, 0x00707080, 8, 17, 17, 0x10019);
            }
        }
        moby_set_tint(target->moby, 1, 0xF0707080, target->tint);
        sound_play_class_on_moby_pal(1, 0x20, moby, 0x1AF2);
        pickup_effect_release(moby);
    }
}
