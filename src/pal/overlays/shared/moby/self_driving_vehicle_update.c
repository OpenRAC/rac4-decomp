/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

/* A vector as a member: its store then stands in front of the loads that follow. */
typedef struct {
    vu0_q q;
} Quad;

typedef struct {
    u8 pad00[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(Hero *);
} Methods;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x25B];
    u8 f27B;
} Ride;

struct Hero {
    s32 f0;
    u8 pad04[0x10];
    Methods *ops;
    u8 pad18[0x88];
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x2DC];
    s16 f39C;
    u8 pad39E[0x16B4];
    u16 f1A52;
    u8 pad1A54[0xB78];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x95];
    u8 f266D;
    u8 pad266E[0x886];
    s32 f2EF4;
    u8 pad2EF8[4];
    Ride *f2EFC;
    u8 pad2F00[0x10];
    s32 f2F10;
};

typedef struct {
    u8 pad000[0xB0];
    vu0_q fB0;
    u8 padC0[0x130];
    vu0_q f1F0;
    u8 pad200[4];
    f32 f204;
    f32 f208;
    u8 pad20C[0x18];
    f32 f224;
    f32 f228;
    u8 pad22C[0x3C];
    f32 f268;
    u8 pad26C[4];
    vu0_q f270;
    u8 pad280[0x30];
    Moby *f2B0;
    u8 pad2B4[4];
    Hero *f2B8;
    u8 pad2BC[0x1C];
    s32 f2D8;
    u8 pad2DC[4];
    u8 f2E0;
} Seat;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

/* What `moby_pvar_header_word0c` gives of a target. */
typedef struct {
    vu0_q f0;
    void *f10;
    u8 pad14[0x2B];
    u8 f3F;
} Body;

typedef struct {
    s32 f0;
} Link;

typedef struct {
    u8 pad00[0x60];
    u16 f60;
} Reaction;

typedef struct {
    u8 pad000[0xCB];
    u8 fCB;
    u8 padCC[0x64];
    vu0_q f130;
    Hero *driver;
    Moby *f144;
    s32 state;
    u8 pad14C[2];
    s16 is_activated;
    u8 f150;
    u8 f151;
    u8 pad152[0x66];
    f32 f1B8;
    u8 pad1BC[0x14];
    u8 f1D0[0x68];
    f32 f238;
    u8 pad23C[0x24];
    f32 f260;
    u8 pad264[4];
    f32 f268;
    u8 pad26C[6];
    u8 f272;
    u8 f273;
    s32 sound_handle;
    Seat *vehicle;
    s32 camera_handle;
    vu0_q f280[3];
    vu0_q f2B0;
    u8 pad2C0[0x4C];
    void *f30C;
    u8 pad310[0x20];
    f32 f330;
    f32 f334;
    f32 f338;
    u8 pad33C[4];
    vu0_q f340;
    Vec4 f350;
    u16 f360;
    u16 f362;
    void (*update_callback)(void);
    u8 pad368[0x38];
    f32 f3A0;
    f32 f3A4;
    u8 pad3A8[4];
    s32 f3AC;
    Hero *f3B0;
    u8 pad3B4[4];
    s32 player_index;
} Vars;

struct Moby {
    u8 pad00[0x10];
    Vec4 pos;
    u8 state;
    u8 pad21[0x15];
    u16 f36;
    u8 pad38[0x1D];
    u8 anim_flags;
    u8 pad56[0xE];
    u8 f64;
    u8 pad65[2];
    u8 f67;
    u8 pad68;
    u8 state_type;
    u16 state_frames;
    u8 pad6C[0x40];
    void *pvars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    Vec4 fC0[3];
    Vec4 fF0;
};

typedef struct {
    u8 pad000[0x672];
    u8 f672;
    u8 pad673[6];
    u8 f679;
    u8 pad67A[0xE];
    u8 f688;
    u8 pad689[0x4B];
    s32 f6D4;
} Player;

typedef struct {
    u8 flags;
    u8 pad1[3];
} Place;

typedef struct {
    u8 pad000[0x18];
    s32 f18;
    u8 pad01C[0x34];
    s32 f50;
    u8 pad054[0x17C];
    Moby *f1D0[4];
    Place f1E0[4];
} Match;

/* Arrays of one: as plain variables they would be read before the stores to the turret. */
extern vu0_q D_L05_00222340;
vu0_q *D_L05_00222350[1] = {&D_L05_00222340};
extern vu0_q D_L05_00222360;
vu0_q *D_L05_00222370[1] = {&D_L05_00222360};
extern vu0_q D_L05_00222380;
vu0_q *D_L05_00222390[1] = {&D_L05_00222380};
f32 D_L05_00222394[1] = {-10.0f};
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 current_level;
extern s32 D_0021EE54[2];
extern s32 D_0021EE58;
extern s16 D_0024AE4C[];
extern struct {
    u8 pad00[0xA8];
    u8 fA8[4];
} game_settings;
/* A vector, declared with 8 bytes: its address is then one instruction for the scheduler. */
extern s32 D_L00_00222390[2];

extern void moby_delete_pal(Moby *);
extern s32 vehicle_assign_seats(Moby *, s32, s32);
extern void hero_teleport(Hero *, vu0_q *, Vec4 *, s32, s32, s32, s32, s32);
extern void turret_setup(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void moby_set_anim_frame_pal(Moby *, s32, f32);
extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void camera_state_reset(vu0_q *, vu0_q *, Moby *, f32, f32);
extern void aim_search_update(void);
extern void math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern Body *moby_pvar_header_word0c(Moby *);
extern s32 func_L01_005A72B8(Moby *, Body *);
extern void turret_aim_at_target(Moby *);
extern void turret_update_firing(Moby *, s32, s32);
extern void turret_update_rider_angle(Moby *);
extern void vehicle_event_send(Seat *, s32, s32, s32);
extern void turret_release_occupant(Moby *);
/* The disc sets a second argument here, which the function itself does not read. */
extern void turret_camera_update(Moby *, s32);
extern void turret_update_motion(Moby *);
extern void turret_fire_guns(Moby *);
extern void turret_seat_rider(Moby *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void vector_approach_point(vu0_q *, vu0_q *, f32);
extern f32 angle_spring_step(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void turret_stop_pitch(Moby *);
/* The unused 4 stands between the second and the fifth float: the order of the moves shows it. */
extern void target_marker_add(s32, Moby *, u32, vu0_q *, s32, s32, f32, f32, s32, f32, f32, f32, f32, f32);
extern void moby_get_aim_point(void *, vu0_q *, s32);
extern u32 color_mix_pal(u32, u32, f32);
extern void message_request_once_pal(s32, s32, s32);
extern Match *squad_get_pal(void);
extern Link *func_0045D890(Moby *);
extern Reaction *moby_get_reaction_vars(Moby *);
extern f32 moby_get_time_scale(Moby *);
extern f32 difficulty_scale_value(f32);
extern vu0_q projectile_lead_target(Moby *, void *, vu0_q, f32, f32);
extern s32 encounter_request_reinforcement(s32, Moby *, s32);
extern s32 moby_get_jump_state_pal(Moby *);
extern void encounter_refund_reinforcement(Moby *);
extern void moby_release_attack_slot(Moby *);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern void vehicle_spawn_damage_smoke(Seat *, Moby *);

/* A flag as a member keeps its byte: the disc has andi 0xFF in front of the branches. */
typedef struct {
    u8 on;
} Flag;

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q turn(vu0_q v, const vu0_q *m) {
    return vu0_rotate_resident(v, m[0], m[1], m[2]);
}

static __inline__ void get_z(f32 *z, const vu0_q *v) {
    *z = vu0_lane_z(*v);
}

/* 1 while the player sits in a vehicle that is in use and is in its seated state. */
static __inline__ u8 is_riding(Hero *hero) {
    Flag result;

    if (hero->f2EFC != NULL) {
        result.on = 0;
        if (hero->f2EFC->f27B != 0) {
            result.on = hero->f25CC == 0x31;
        }
    } else {
        result.on = 0;
    }
    return result.on;
}

/* The three axes of a turn by three angles. */
static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->fC0[0].q = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->fC0[1].q = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->fC0[2].q = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

/* 1 the first time after a change of state. */
static __inline__ s32 is_first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ u8 is_near(f32 a, f32 b, f32 limit) {
    Flag near;

    near.on = __builtin_fabsf(a - b) <= limit ? 1 : 0;
    return near.on;
}

static __inline__ f32 ratio(f32 part, f32 whole) {
    return part / whole;
}

/* How far value is from low to high, 0 to 1. */
static __inline__ f32 clamped(f32 value, f32 low, f32 high) {
    f32 part = value - low;

    part = part
           / (high - low);
    part = part < 1.0f ? part : 1.0f;
    return part > 0.0f ? part : 0.0f;
}

/* Ends the sound of the turret, if it is still its own. */
static __inline__ void stop_sound(Moby *moby, Vars *vars) {
    Sound *sound = sound_from_handle(*(s16 *)&vars->sound_handle);

    if (sound != NULL && moby == sound->moby && sound->f10 != 0) {
        sound_stop_handle(vars->sound_handle);
        vars->sound_handle = -1;
    }
}

static __inline__ void stamp(s32 *time) {
    *time = game_frame_count;
}

/* Tells the match once that a player has reached the turret. */
static __inline__ void tell_match(void) {
    s32 i;

    if (current_level >= 7 && D_0024AE4C[0] == 0) {
        for (i = 0; i < 4; i++) {
            Moby *moby = squad_get_pal()->f1D0[i];

            if (moby != NULL) {
                Player *player = moby->pvars;
                Match *match = squad_get_pal();

                if (((match->f1E0[player->f672].flags ^ 1) & 1) && player->f679 == 1 && player->f688 == 0) {
                    stamp(&match->f18);
                    player->f6D4 = 0x2723;
                    stamp(&match->f50);
                    message_request_once_pal(0x2723, 0xCB, 2);
                    break;
                }
            }
        }
    }
}

/* A turret with a seat: its states, for a player in it and for its own aim. */
void self_driving_vehicle_update(Moby *moby) {
    Vars *vars = moby->pvars;
    Seat *seat = vars->vehicle;
    Hero *hero;

    if (vars->fCB == 1) {
        moby_delete_pal(moby);
        return;
    }
    moby->anim_flags |= 0x10;
    hero = NULL;
    if (seat != NULL) {
        if (moby->state != 0 && vars->f272 != 0 && seat->f2B8 == NULL) {
            if (vehicle_assign_seats(moby, 1, 0)) {
                Quad point;

                vars->is_activated = 0;
                vars->f272 = 0;
                euler_basis(moby, moby->fF0.f);
                point.q = vu0_turn_onto(*D_L05_00222350[0], &moby->fC0[0].q, moby->pos.q);
                hero = seat->f2B8;
                if (hero != NULL) {
                    s32 kept = hero->f2EF4;

                    hero->f2EF4 = 0;
                    hero_teleport(hero, &point.q, &moby->fF0, 0x98, 1, 1, 0, 1);
                    hero->f2EF4 = kept;
                }
            }
        }
        hero = seat->f2B8;
        seat->f2E0 = 0;
        if (hero != NULL) {
            vars->driver = hero;
            hero->f39C = 2;
        }
        if (vars->state == 0) {
            seat->f2D8 = (seat->f2D8 & 0xFFFFFDFF) | 0x500;
        } else if (vars->state == 1) {
            seat->f2D8 = (seat->f2D8 & 0xFFFFFEFF) | 0x600;
        } else {
            seat->f2D8 &= 0xFFFFFCFF;
        }
    }
    if (*hero_count_ptr >= 2) {
        moby->f64 = 1;
    }
    switch (moby->state) {
    case 0:
        if ((D_0021EE54[0] != 0 || D_0021EE58 != 1) && vars->f273 != 0) {
            moby_delete_pal(moby);
            return;
        }
        turret_setup(moby);
        func_00474368(moby, 1, -1);
        break;
    case 1:
    case 2:
    case 7:
        if (moby->anim_flags & 2) {
            moby_set_anim_frame_pal(moby, 2, 0.0f);
        }
        if (moby->state == 1 || moby->state == 2) {
            if (hero != NULL && hero->f266D != 0) {
                Quad point;

                /* A result that nobody reads: only the ACC steps are on the disc. */
                vu0_turn_dead(*D_L05_00222350[0], &moby->fC0[0].q);
                hero->ops->f3C(hero, 0x98, 1, 0, 1);
                vars->camera_handle = hero->ops->f4C(hero);
                camera_scripted_start(hero->ops->f4C(hero), hero->f2EFC->f0, &hero->f2EFC->f10, 3, 60, 0);
                point.q = turn(*D_L05_00222370[0], &moby->fC0[0].q);
                point.q = vu0_add_xyz(point.q, moby->pos.q);
                camera_state_reset(vars->f280, &point.q, moby, moby->fF0.f[2], 0.0f);
                if (game_settings.fA8[seat->f2B8->f2F10] == 0) {
                    vars->f360 |= 8;
                }
                vars->f360 |= 1;
                vars->f334 = 1.0471976f;
                vars->f338 = -0.87266463f;
                vars->f350.f[1] = D_L05_00222394[0] * 0.017453292f;
                vars->f3A0 = 120.0f;
                vu0_store_x(&vars->f3A4, length(*D_L05_00222390[0]));
                vars->f362 = hero->f1A52;
                vars->f3AC = hero->ops->f4C(hero);
                vars->player_index = hero->f2F10;
                vars->f3B0 = hero;
                if (D_0021EE54[0] == 1) {
                    vars->update_callback = aim_search_update;
                }
                vars->f340 = *D_L05_00222390[0];
                vars->f350.q = *(vu0_q *)D_L00_00222390;
                vars->f144 = NULL;
                func_00474368(moby, 3, -1);
                moby_set_anim_frame_pal(moby, 2, 0.0f);
                break;
            } else if (seat->f2B8 != NULL) {
                seat->f2B8->ops->f3C(seat->f2B8, 0x98, 1, 0, 1);
                func_00474368(moby, 4, -1);
                moby_set_anim_frame_pal(moby, 2, 0.0f);
                break;
            }
        }
        if (__builtin_fabsf(vu0_lane_z(moby->pos.q) - vu0_lane_z(seat->f270) + 1.0f) > 0.01f) {
            f32 z;

            get_z(&z, &moby->pos.q);
            math_approach_accel(&z, &vars->f268, vu0_lane_z(seat->f270) - 1.0f, 0.00080000004f, 0.00080000004f, 0.040000003f);
            moby->pos.q = vu0_set_z(moby->pos.q, vu0_load_x(z));
        } else if (moby->state == 7) {
            func_00474368(moby, 1, -1);
        }
        if (vars->f151 != 0) {
            math_approach(&vars->f260, 0.0f, 0.030000001f);
            vars->f1B8 = vars->f260;
            vars->f238 = vars->f260;
        }
        break;
    case 3: {
        f32 z;

        if (is_first(moby)) {
            vars->f260 = 0.0f;
        }
        get_z(&z, &moby->pos.q);
        math_approach_accel(&z, &vars->f268, vu0_lane_z(seat->f270), 0.0024f, 0.0024f, 0.120000005f);
        moby->pos.q = vu0_set_z(moby->pos.q, vu0_load_x(z));
        if (vars->f144 != NULL) {
            Body *body = moby_pvar_header_word0c(vars->f144);

            if (body != NULL && func_L01_005A72B8(vars->f144, body)) {
                vars->f130 = body->f0;
            } else {
                vars->f130 = vu0_add_xyz(moby->pos.q, vu0_scale_xyz(moby->fC0[0].q, vu0_const_x(0x40A00000)));
            }
            moby->state_type = 1;
            moby->state_frames = 0;
            turret_aim_at_target(moby);
            turret_update_firing(moby, 0, 0);
            turret_update_rider_angle(moby);
        } else {
            if (seat->f2B8 == NULL || is_riding(seat->f2B8)) {
                if (seat->f2B8 != NULL && is_riding(seat->f2B8) && seat->f2B8->f266D != 0) {
                    vehicle_event_send(seat, seat->f2B8->f0, 4, -1);
                }
                turret_release_occupant(moby);
                func_00474368(moby, 7, -1);
                stop_sound(moby, vars);
                break;
            }
            turret_camera_update(moby, 0);
            turret_update_motion(moby);
            turret_fire_guns(moby);
            turret_seat_rider(moby);
        }
        if (is_near(vu0_lane_z(moby->pos.q), vu0_lane_z(seat->f270), vars->f268)) {
            stop_sound(moby, vars);
            if (vars->f144 != NULL) {
                func_00474368(moby, 6, -1);
            } else {
                func_00474368(moby, 5, -1);
            }
        }
        break;
    }
    case 4:
        vector_approach_point(&moby->pos.q, &seat->fB0, 0.040000003f);
        angle_spring_step(&moby->fF0.f[2], &seat->f268, 0, seat->f228, 0.036000002f, 0.21600002f, 0.06283186f);
        if (seat->f2B8 == NULL) {
            func_00474368(moby, 1, -1);
        } else {
            seat->f2B8->fA0 = vu0_add_xyz(turn(*D_L05_00222350[0], &moby->fC0[0].q), moby->pos.q);
            seat->f2B8->fB0 = moby->fF0.q;
        }
        vars->f1B8 = seat->f224;
        vars->f238 = seat->f224;
        turret_stop_pitch(moby);
        break;
    case 5: {
        if (is_first(moby)) {
            moby->f36 &= ~0x10;
        }
        if (seat->f2B0->f67 == 10) {
            break;
        }
        if (vars->f330 >= 0.9f) {
            Quad point;
            u32 color;
            f32 width;

            target_marker_add(vars->camera_handle, moby, 0x600F0FFF, NULL, 0x57, -1, 1.0f, 0.0f, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            moby_get_aim_point(vars->f30C, &point.q, 0);
            color = color_mix_pal(0xFF0FFFFF, 0xFF0F0FFF, clamped(vars->f330, 0.9f, 1.0f));
            width = fabs_asm(0.9f - ratio(distance(vars->f2B0, point.q), 150.0f) * 0.65f);
            target_marker_add(vars->camera_handle, moby, color, &point.q, 0x26, -1, width, 0.0f, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            target_marker_add(vars->camera_handle, moby, 0x600FFF0F, NULL, 0x57, -1, 1.0f, 0.0f, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (seat->f2B8 == NULL || is_riding(seat->f2B8) || seat->f2B8->f25D4 == 0x14) {
            if (seat->f2B8 != NULL && seat->f2B8->f266D != 0 && (is_riding(seat->f2B8) || seat->f2B8->f25D4 == 0x14)) {
                vehicle_event_send(seat, seat->f2B8->f0, 4, -1);
            }
            tell_match();
            turret_release_occupant(moby);
            moby->f36 |= 0x10;
            func_00474368(moby, 7, -1);
            stop_sound(moby, vars);
            break;
        }
        turret_camera_update(moby, 1);
        turret_update_motion(moby);
        turret_fire_guns(moby);
        turret_seat_rider(moby);
        seat->f1F0 = moby->pos.q;
        seat->f208 = moby->fF0.f[2];
        seat->f204 = vars->f260;
        seat->f2D8 |= 0x800;
        break;
    }
    case 8:
    case 9:
        break;
    case 6: {
        Moby *target;
        Body *body;
        Link *link;
        s32 moved, still;

        if (seat->f2B0->f67 == 10) {
            break;
        }
        still = 1;
        target = vars->f144;
        body = moby_pvar_header_word0c(target);
        link = func_0045D890(target);
        moved = moby_get_reaction_vars(target)->f60 != 0;
        if (moby_get_time_scale(target) != 0.0f) {
            still = 0;
        }
        if (body == NULL) {
            break;
        }
        if (body->f10 != NULL) {
            f32 range = difficulty_scale_value(1.5000001f);

            body->f0 = projectile_lead_target(moby, body->f10, join(vu0_xy_const(0, 0), vu0_z_const(0)), range, 0.0f);
        }
        switch (moby->state_type) {
        case 1:
            vars->f130 = vu0_add_xyz(moby->pos.q, vu0_scale_xyz(moby->fC0[0].q, vu0_const_x(0x40A00000)));
            if (func_L01_005A72B8(target, body) && still == 0) {
                moby->state_type = 2;
                moby->state_frames = 0;
            }
            break;
        case 2:
            vars->f130 = body->f0;
            if (moby->state_frames >= 76 && body->f3F != 0 && (link == NULL || link->f0 == 0 || encounter_request_reinforcement(link->f0, target, 0))) {
                moby->state_frames = 0;
                moby->state_type = 3;
            }
            if (!func_L01_005A72B8(target, body) || still != 0) {
                moby->state_frames = 0;
                moby->state_type = 1;
            }
            break;
        case 3:
            vars->f130 = body->f0;
            if (body->f3F == 0 || moby->state_frames >= 101 || moby_get_jump_state_pal(target) || still != 0) {
                moby->state_frames = 0;
                moby->state_type = 2;
                encounter_refund_reinforcement(moby);
                moby_release_attack_slot(target);
            }
            break;
        }
        turret_aim_at_target(moby);
        turret_update_firing(moby, moby->state_type == 3, moved);
        turret_update_rider_angle(moby);
        seat->f1F0 = moby->pos.q;
        seat->f208 = moby->fF0.f[2];
        seat->f204 = vars->f260;
        seat->f2D8 |= 0x800;
        break;
    }
    }
    joint_layer_update(moby, &vars->f150, 0, 1.0f, 0.0f);
    joint_layer_update(moby, vars->f1D0, 1, 1.0f, 0.0f);
    vehicle_spawn_damage_smoke(seat, moby);
}
