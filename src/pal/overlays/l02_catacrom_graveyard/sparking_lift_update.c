/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q f0[3];
    vu0_q center;
    vu0_q f40[4];
} Cuboid;

typedef struct {
    u8 pad00[0x76];
    s16 f76;
    u8 pad78[0xF4 - 0x78];
    s32 fF4;
    s32 fF8;
    s32 ride_timer;
    f32 inverse_duration;
    u8 pad104[0x110 - 0x104];
    vu0_q start_position;
} SparkingLiftVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x67 - 0x21];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    SparkingLiftVars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
};

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x2EC - 0xB0];
    Moby *f2EC;
    s32 f2F0;
    u8 pad2F4[0x2EF0 - 0x2F4];
    Moby *moby;
} Player;

typedef struct {
    vu0_q f0[3];
} Damage;

extern Cuboid *level_cuboids;
extern Player *hero_list[];
extern u8 D_00222618[4];
extern s32 zero_vector[2];
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_pal(s32 *);
extern f32 math_atan2_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 math_lerp_cosine(f32, f32, f32);
extern void damage_record_init_pal(Damage *, Moby *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void func_L00_0061C958(Moby *);
extern void moby_set_phase(Moby *, s32);
extern s32 func_L01_005A5078(Moby *, s32, s32);
extern s32 moby_disable_interaction(Moby *);
extern s32 sound_voice_is_active(s32, Moby *);
extern void sparking_lift_init(Moby *);
extern void moby_ring_spark_point_get(Moby *, vu0_q *, s32);
extern void sparking_lift_draw_rings(Moby *);
extern void sparking_lift_throw_sparks_l02(vu0_q *);

/* v with x, y and z of another vector. */
static __inline__ vu0_q move_xyz(vu0_q v, vu0_q xyz) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
    return v;
}

/* Whether the object is new in its state. */
static __inline__ s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether the object is new in its part of the ride. */
static __inline__ s32 first_move(Moby *moby) {
    if (!(moby->fBE & 0x20)) {
        moby->fBE |= 0x20;
        return 1;
    }
    return 0;
}

/* Sine and cosine of an angle by a length, as x and y. */
static __inline__ vu0_q around(f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0));
}


/* Whether a height is at least another. */
static __inline__ s32 reaches(f32 height, f32 limit) {
    return limit <= height;
}

/* Whether a height is below another. */
static __inline__ s32 under(f32 height, f32 limit) {
    s32 low = 1;

    if (!(height < limit)) {
        low = 0;
    }
    return (u8)low;
}

/* Whether two points are less than range apart seen from above, and less than height in z. */
static __inline__ s32 touches(vu0_q a, Player *player, f32 range, f32 height) {
    vu0_q saved[1];
    s32 near = 0;
    vu0_q delta = vu0_sub_xyz(a, player->position);
    vu0_q sum = vu0_sum_xy(vu0_mul(delta, delta));

    saved[0] = sum;
    if (vu0_read_x(sum) < range * range && fabs_asm(vec_z(a) - vu0_lane_z(player->position)) < height) {
        near = 1;
    }
    return (u8)near;
}

/* Distance between two points seen from above. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(b, b)), saved));
}

/* A place out of the table. */
static __inline__ Cuboid *spot_at(s32 index) {
    return &level_cuboids[index];
}

/* Height halfway from the start of the ride to its end. */
static __inline__ f32 halfway(f32 start, f32 end) {
    return start + fabs_asm(start - end) * 0.5f;
}

/* Runs a sparking lift: hurts the players that touch it while it is live, and takes them up or down when all are on it.
 * way is read before it is set, as on the disc: all its lanes are written before it is used. */
void sparking_lift_update(Moby *moby) {
    SparkingLiftVars *vars;
    f32 near;

    if (moby->state == 0) {
        sparking_lift_init(moby);
    }
    func_L00_0061C958(moby);
    vars = moby->pvars;
    switch (moby->state) {
    case 1:
        if (sound_voice_is_active(0, moby) == 0) {
            sound_play_moby_pal(0, 4, moby);
        }
        {
            Player *player;
            s32 i;

            near = 0.75f;
            for (i = 0, player = hero_list[0]; i < 10; i++, player = hero_list[i]) {
                if (player != 0 && touches(moby->position, player, 3.0f, near)) {
                    Damage damage;

                    if (vars->fF8 != -1) {
                        vu0_q way;
                        Cuboid *spot = &level_cuboids[vars->fF8];
                        f32 radius = distance_xy(moby->position, spot->center) * near;
                        f32 angle = math_atan2_pal(vec_x(spot->center) - vec_x(moby->position), vec_y(spot->center) - vec_y(moby->position));

                        way = move_xyz(way, around(angle, radius));
                        way = vu0_set_z(way, vu0_lit_x(5.0f));
                        way = vu0_set_w(way, vu0_w_bits(0x45AFDF66));
                        damage_record_init_pal(&damage, moby, 1, way, 1.0f);
                    } else {
                        damage_record_init_pal(&damage, moby, 1, *(vu0_q *)zero_vector, 1.0f);
                    }
                    moby_damage_queue(player->moby, &damage);
                }
            }
        }
        callback_list_append_pal(D_00222618, sparking_lift_draw_rings, moby);
        if (rand_below_pal(10) == 0) {
            vu0_q place;

            moby_ring_spark_point_get(moby, &place, rand_below_pal(12));
            sparking_lift_throw_sparks_l02(&place);
        }
        if (vars->f76 > 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (first(moby)) {
            sound_stop_by_index(0, moby);
        }
        if (func_L01_005A5078(moby, 0, 0) == 0) {
            moby_disable_interaction(moby);
        }
        break;
    }
    if (vars->fF4 != -1) {
        s32 count = 0;
        f32 z, done;

        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_list[0]; i < 10; i++, player = hero_list[i]) {
                if (player != 0 && distance_xy(moby->position, player->position) <= 10.0f) {
                    count++;
                }
            }
        }
        if (count != 0) {
            switch (moby->f67) {
            case 0: {
                s32 present;
                s32 ready;

                if (first_move(moby)) {
                    moby->position = vu0_set_z(moby->position, vu0_float_x(vu0_lane_z(vars->start_position)));
                }
                present = 0;
                ready = 0;
                {
                    Player *player;
                    s32 i;

                    for (i = 0, player = hero_list[0]; i < 10; i++, player = hero_list[i]) {
                        if (player != 0) {
                            Cuboid *spot = &level_cuboids[vars->fF4];

                            present++;
                            if ((player->f2EC != 0 && player->f2EC == moby && player->f2F0 >= 2) || (u8)reaches(vu0_lane_z(player->position), halfway(vu0_lane_z(vars->start_position), vu0_lane_z(spot->center)))) {
                                ready++;
                            }
                        }
                    }
                }
                if (present == ready) {
                    moby_set_phase(moby, 1);
                }
                break;
            }
            case 1:
                if (first_move(moby)) {
                    sound_play_moby_pal(2, 4, moby);
                    vars->ride_timer = 100;
                    vars->inverse_duration = 1.0f / 100.0f;
                }
                done = vars->ride_timer * vars->inverse_duration;
                z = math_lerp_cosine(vu0_lane_z(spot_at(vars->fF4)->center), vu0_lane_z(vars->start_position), done);
                moby->position = vu0_set_z(moby->position, vu0_float_x(z));
                if (timer_tick_pal(&vars->ride_timer)) {
                    sound_stop_by_index(2, moby);
                    moby_set_phase(moby, 2);
                }
                break;
            case 2:
                if (first_move(moby)) {
                    moby->position = vu0_set_z(moby->position, vu0_float_x(vu0_lane_z(spot_at(vars->fF4)->center)));
                }
                {
                    Player *player;
                    s32 i;

                    for (i = 0, player = hero_list[0]; i < 10; i++, player = hero_list[i]) {
                        if (player != 0 && under(vu0_lane_z(player->position), halfway(vu0_lane_z(vars->start_position), vu0_lane_z(spot_at(vars->fF4)->center)))) {
                            moby_set_phase(moby, 3);
                        }
                    }
                }
                break;
            case 3:
                if (first_move(moby)) {
                    sound_play_moby_pal(2, 4, moby);
                    vars->ride_timer = 100;
                    vars->inverse_duration = 1.0f / 100.0f;
                }
                done = vars->ride_timer * vars->inverse_duration;
                z = math_lerp_cosine(vu0_lane_z(vars->start_position), vu0_lane_z(spot_at(vars->fF4)->center), done);
                moby->position = vu0_set_z(moby->position, vu0_float_x(z));
                if (timer_tick_pal(&vars->ride_timer)) {
                    sound_stop_by_index(2, moby);
                    moby_set_phase(moby, 0);
                }
                break;
            }
        }
    }
}
