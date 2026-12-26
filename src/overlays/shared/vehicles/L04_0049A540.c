/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_04.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 x, y, z, w;
} Vec4 __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x14];
    s32 buttons;
} Type1;

typedef struct {
    u8 pad00[4];
    u8 *f04;
    u8 pad08[0xC];
    s32 f14;
} Type2;

typedef struct {
    u8 pad000[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 buttons;
} Pad;

typedef struct Moby Moby;

typedef struct {
    u8 pad0000[0x3BA];
    s16 f3BA;
    u8 pad03BC[0x17A0 - 0x3BC];
    f32 f17A0;
    u8 pad17A4[0x266D - 0x17A4];
    u8 f266D;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *pad;
    f32 f2F04;
    f32 f2F08;
    f32 f2F0C;
    s32 player_index;
    u8 pad2F14[0x2F28 - 0x2F14];
    Type2 *f2F28;
} Driver;

typedef struct {
    u8 pad000[0x1B0];
    vu0_q basis[4];
    vu0_q position;
    vu0_q rotation;
    u8 pad210[0x40];
    vu0_q velocity;
    u8 pad260[8];
    f32 turn_speed;
    u8 pad26C[0x2B8 - 0x26C];
    Driver *driver;
    Driver *passenger;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 flags;
    u8 pad2DC[4];
    u8 airborne;
    u8 pad2E1;
    s16 air_frames;
    u8 pad2E4[0x2F0 - 0x2E4];
    f32 speed;
    u8 pad2F4[0x338 - 0x2F4];
    f32 f338;
} Vehicle;

typedef struct {
    u8 pad000[0x2D0];
    Vehicle *vehicle;
    u8 pad2D4[3];
    u8 f2D7;
    f32 grip;
    f32 grip_rate;
    f32 speed_rate;
    f32 f2E4;
    u8 pad2E8[0x308 - 0x2E8];
    s16 f308;
    u8 pad30A[0x312 - 0x30A];
    u8 f312;
    u8 f313;
    u16 f314;
    u8 pad316;
    u8 f317;
    u8 pad318[2];
    s16 f31A;
    s16 f31C;
    s16 f31E;
    f32 f320;
    u8 pad324[0x330 - 0x324];
    s16 f330;
    u8 pad332[0x337 - 0x332];
    u8 f337;
    u8 pad338[0x354 - 0x338];
    s32 hooked_mobys[7];
    vu0_q f370;
    f32 f380;
    f32 f384;
    f32 f388;
    f32 f38C;
    vu0_q corner_push[4];
    vu0_q f3D0;
    u8 pad3E0[0x726 - 0x3E0];
    u8 f726;
} VehicleVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    u8 *class_data;
    u8 pad28[0x67 - 0x28];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    VehicleVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    f32 fF0;
    f32 pitch;
    f32 yaw;
    f32 fFC;
};

typedef struct {
    u8 pad00[0xA8];
    u8 fA8[0x98];
} Type8;

typedef struct {
    f32 f00;
    s32 health;
} Type9;

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    f32 f18;
} Type11;

typedef struct {
    u8 on;
} Flag;

extern Type8 game_settings;
extern s32 camera_invert_yaw[][10];
extern s8 *match_rules;
extern u8 *moby_array;
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern s32 current_level;
extern u8 cheat_values[8];
extern Type11 hover_vehicle_tuning;
extern Moby *hover_vehicle_nearby_mobys[];
extern vu0_q coll_hit_point[];
extern s32 D_00247820[];
extern s16 D_0024784C[];
extern u16 hover_vehicle_health_hint_record[];
extern u8 D_002233D0[8];
extern vu0_q hover_vehicle_spring_points[];
vu0_q *hover_vehicle_spring_points_ptr = hover_vehicle_spring_points;
extern vu0_q D_00221A80[];
vu0_q *D_00221A90 = D_00221A80;
extern vu0_q D_00221AC0[];
vu0_q *D_00221AD0 = D_00221AC0;
extern vu0_q D_00221AE0[];
vu0_q *D_00221AF0 = D_00221AE0;

extern s32 timer_tick_byte(u8 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 math_ease_out_quad(f32);
extern void moby_damage_queue_hit(void *, void *, s32, f32, vu0_q, vu0_q);
extern f32 lerp_float(f32, f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, s32, f32, f32, f32, f32);
extern Type9 *moby_get_damage_vars(void *);
extern s32 moby_is_crate(void *);
extern vu0_q moby_inverse_rotate_vector(void *, vu0_q, const vu0_q *);
extern s32 sound_play_moby(s32, s32, void *);
extern vu0_q vector_limit_length_xy(vu0_q, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern s32 func_00510CA8(void *);
extern s32 coll_test_sphere(vu0_q *, s32, void *, s32, f32);
extern s32 help_message_show_with_cooldown(s32, s32, s32, s32);
extern void moby_damage_queue_hit_default_direction(void *, void *, s32, vu0_q, f32);
extern s32 vector_any_xyz_above(vu0_q, f32);
extern s32 vector_any_component_below(vu0_q, f32);
extern void moby_get_scaled_joint_matrix(void *, s32, vu0_q *);
extern s32 func_L01_005917A0(void *);
extern void squad_mobys_hide_collision(void *);
extern void squad_mobys_restore_collision(void *);
extern void hover_vehicle_update_springs(VehicleVars *);
extern s32 hover_vehicle_collide_corner(void *, vu0_q *, vu0_q *, vu0_q *, f32, f32, s32 *, s32);
extern void func_L04_0049A500(void *);
extern void vehicle_eject_fallen_riders(void *, f32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Takes a tenth of *v off *v. */
static __inline__ void damp(vu0_q *v) {
    vu0_q part = vu0_scale_here(*v, vu0_const_x(0x3DCCCCCE));
    *v = vu0_sub_xyz(*v, part);
}

/* Gives *unit the length 1; the squared length and, for a zero vector, the zero are left in saved. */
static __inline__ void normalize(vu0_q *unit, vu0_q *saved) {
    vu0_normalize_sum_in(unit, saved, vu0_sum_own_ones(vu0_mul(*unit, *unit)));
}

/* Gives v the length size; the squared length is left in saved. */
static __inline__ vu0_q resize(f32 size, vu0_q v, vu0_q *saved) {
    vu0_q out, r, sum = vu0_sum_own_ones(vu0_mul(v, v));
    s32 q;

    r = v; saved[0] = sum; if (vu0_resize_test(size, sum, q)) {
        vu0_resize_product(out, r, q)
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* Where value lies between low and high. */
static __inline__ f32 fraction(f32 low, f32 high, f32 value) {
    return (value - low) / (high - low);
}

static __inline__ f32 max_f(f32 a, f32 b) {
    return a > b ? a : b;
}

static __inline__ f32 to_radians(f32 degrees) {
    return degrees * 0.017453292f;
}

/* A speed per second as a speed per frame. */
static __inline__ f32 per_frame(f32 speed) {
    return speed * 0.016666668f;
}

/* An acceleration per second as one per frame. */
static __inline__ f32 per_frame_squared(f32 acceleration) {
    return acceleration * 0.00027777779f;
}

/* Clears a vector. */
static __inline__ void clear(vu0_q *v) {
    qzero(v);
}

static __inline__ s32 held(Pad *pad, s32 button) {
    return pad->buttons & button;
}

/* The unit z axis, kept in saved. */
static __inline__ vu0_q z_axis(vu0_q *saved) {
    vu0_q v = vu0_rotated_axis();
    *saved = v;
    return v;
}

static __inline__ f32 dot(vu0_q *saved, vu0_q a, vu0_q b) {
    vu0_q sum = vu0_sum_own_ones(vu0_mul(a, b));
    *saved = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length_squared(vu0_q *saved, vu0_q v) {
    vu0_q sum = vu0_sum_own_ones(vu0_square(v));
    *saved = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length(vu0_q *saved, vu0_q v) {
    return vu0_read_x(vu0_sqrt(vu0_sum_own_ones(vu0_square(v)), saved));
}

static __inline__ vu0_q transform(const vu0_q *v, vu0_q x, const vu0_q *m, const vu0_q *t) {
    s32 acc;
    return vu0_turn_point_acc(*v, x, m[1], m[2], *t, acc);
}

/* True when every component of *v is within limit of zero. */
static __inline__ s32 above(const vu0_q *v, f32 limit) {
    return vector_any_xyz_above(*v, limit) != 0;
}

static __inline__ Flag near_zero(const vu0_q *v, f32 limit) {
    Flag result;
    result.on = 0;
    if (vector_any_component_below(*v, limit)) {
        result.on = above(v, -limit);
    }
    return result;
}

/* Sets the components of *v that are within limit of zero to zero once all of them are. */
static __inline__ void settle(vu0_q *v, f32 limit) {
    Flag zero = near_zero(v, limit);
    if (zero.on) {
        if (fabs_asm(vec_x(*v)) < limit) {
            *v = vu0_set_x(*v, vu0_const_x(0));
        }
        if (fabs_asm(vec_y(*v)) < limit) {
            *v = vu0_set_y(*v, vu0_const_x(0));
        }
        if (fabs_asm(vec_z(*v)) < limit) {
            do { *v = vu0_set_z(*v, vu0_const_x(0)); } while (0);
        }
    }
}

/* A push of a size over the ground, square to angle; the sine and cosine are left in lanes. */
static __inline__ vu0_q push_of(f32 angle, f32 size, vu0_q *lanes) {
    s32 vf15;
    vu0_sin_cos(angle, (f32 *)lanes, vf15);
    return vu0_pack(vu0_pair_floats(((f32 *)lanes)[1] * size, ((f32 *)lanes)[0] * size), vu0_pair_const(0, 0));
}

/* What is left of a target's health. */
static __inline__ f32 health_left(Type9 *health) {
    return (f32)health->health;
}

static __inline__ f32 health_and(Type9 *health, f32 margin) {
    return health_left(health) + margin;
}

/* More damage than what is left of target's health, or a lot when it has none. */
static __inline__ f32 lethal_damage(void *target) {
    Type9 *health = moby_get_damage_vars(target);
    return health ? health_and(health, 1.0f) : 9999.9f;
}

/* The direction sideways off the body on the side of v. */
static __inline__ vu0_q off_body(vu0_q v, Moby *o) {
    const vu0_q *m = o->basis;
    s32 acc;
    if (vec_y(v) < 0.0f) {
        vu0_set_xyz_here(v, vu0_pack(vu0_pair_const(0, 0xBF800000), vu0_pair_const(0, 0)));
    } else {
        vu0_set_xyz_here(v, vu0_pack(vu0_pair_const(0, 0x3F800000), vu0_pair_const(0, 0)));
    }
    vu0_turn_rows_self(v, o->basis[0], m[1], m[2], acc);
    return v;
}

/* Drives the hovering vehicle for one frame: reads the pad, springs its speed and heading, rams what is in front of it,
 * collides its corners, and tilts the body by the push on each corner. The w of push is read before it is set, as on the disc
 * (lqc2 from 0x100($sp)): only its x, y and z are written. The do { } while (0) stand round whole statements: the labels behind
 * them are aligned to 8 bytes on the disc though control falls into them (49B000, 49B208, 49B320, 49B7F0), and GCC aligns such a
 * label only behind the start of a loop. */
void hover_vehicle_update(Moby *moby) {
    Vec4 turn;
    Vec4 steer;
    vu0_q scratch[7];
    Vec4 tmp;
    vu0_q dir;
    vu0_q point;
    vu0_q to_target;
    vu0_q hit;
    s32 out;
    VehicleVars *vars;
    Vehicle *vehicle;
    Driver *driver;
    f32 *driver_yaw;
    s32 reversing;
    s32 attached;
    s32 buttons;
    s32 i;
    f32 old_yaw;
    f32 speed;
    f32 ratio;
    f32 top_speed;
    f32 throttle;
    f32 a;
    f32 b;
    f32 turn_rate;
    f32 size;
    f32 none;
    vu0_q v;
    vu0_q velocity;
    vu0_q step;
    vu0_q side;

    reversing = 0;
    vars = moby->pvars;
    vehicle = vars->vehicle;
    driver = vehicle->driver;
    old_yaw = moby->yaw;
    driver_yaw = 0;
    attached = 1;
    out = 0;
    none = 0.0f;
    if ((moby->f67 == 0xB || moby->f67 == 9) && (vars->f314 & 8)) {
        return;
    }
    squad_mobys_hide_collision(moby);
    if (driver != 0 && driver->f266D == 0 && driver->f2F28 != 0 && !(driver->f2F28->f14 & 4)) {
        driver = 0;
    }
    if (driver != 0 && driver->f3BA != 0) {
        driver = 0;
    }
    if (match_rules != 0 && match_rules[9] == 0) {
        attached = 0;
    }
    if (attached) {
        for (i = 0; i < 7; i++) {
            if (vars->hooked_mobys[i] != -1) {
                u8 *e = moby_array + (vars->hooked_mobys[i] << 8);
                *(s32 *)(e + 0x98) = *(s32 *)(*(u8 **)(e + 0x24) + 0x10);
            }
        }
    }
    throttle = 0.0f;
    buttons = 0;
    if (driver != 0) {
        s32 player = driver->player_index;
        Pad *pad = driver->pad;
        s32 scheme = game_settings.fA8[player];
        f32 x;

        driver_yaw = &driver->f17A0;
        buttons = pad->buttons;
        if (scheme == 0) {
            throttle = pad->f104;
            x = pad->f108;
        } else {
            throttle = pad->f10C;
            x = pad->f100;
            buttons &= ~0xC0;
        }
        *(vu0_q *)&steer = 0;
        steer.x = x;
        if (scheme != 0) {
            if (driver->f266D != 0) {
                steer.x = camera_invert_yaw[scheme][player] ? -x : x;
            } else if (driver->f2F28 != 0) {
                u8 *p = driver->f2F28->f04;
                if (p != 0) {
                    steer.x = *(s32 *)((s32)p + (scheme << 2) + 0x64) ? -x : x;
                }
            }
        }
        steer.y = -pad->f104;
        a = fabs_asm(steer.x);
        a = max_f(fabs_asm(steer.y), a);
        if (is_multiplayer == 1) {
            if (vars->f726 != 0) {
                if (held(pad, 1) && held(pad, 0x40)) {
                    s32 left = vars->f726 - 1;
                    if (left <= 0) {
                        left = 1;
                    }
                    vars->f726 = left;
                } else {
                    timer_tick_byte(&vars->f726);
                }
            } else if (held(pad, 1) && held(pad, 0x40)) {
                func_L04_0049A500(moby);
            }
            if (vars->f726 != 0) {
                throttle = 0.0f;
                buttons = 0;
            }
        }
    } else {
        *(vu0_q *)&steer = 0;
        a = 0.0f;
        vars->f726 = 0;
    }
    for (i = 0; i < 4; i++) {
        clear(&vars->corner_push[i]);
    }
    top_speed = 20.0f;
    if (driver != 0) {
        old_yaw = *driver_yaw;
        tmp.x = steer.x * a * -4000.0f;
        if (vehicle->airborne) {
            tmp.x = tmp.x * 0.15f;
        }
        *driver_yaw = angle_add(moby->yaw, per_frame(to_radians(tmp.x)));
        if (vehicle->airborne == 0 && !(vars->f314 & 8) && ((buttons & 0x40) || throttle < 0.0f)) {
            f32 k;
            vars->f2D7++;
            a = 0.015f;
            b = 0.25f;
            k = 1.0f;
            if (!(buttons & 0x40)) {
                k = none - throttle;
                top_speed = k * top_speed;
            }
            if (buttons & 4) {
                top_speed = top_speed * 0.8f;
            }
            if (vars->f312) {
                a = 0.12f;
                b = 0.1f;
                top_speed = 23.5f;
            }
            game_spring(&vehicle->speed, &vars->speed_rate, per_frame(top_speed), a, b, per_frame_squared(k * 20.0f));
        } else if (vars->f2D7 >= 2) {
            vars->f2D7 -= 2;
        } else {
            vars->f2D7 = 0;
        }
        if (((*(u8 *)&vars->f314 ^ 1) & 1) && (buttons & 4) && 0.05f < fabs_asm(steer.x)) {
            vars->f314 |= 1;
            vars->f320 = moby->yaw;
            vars->f31C = 0;
        }
        if (vehicle->airborne == 0 &&
            ((!(vars->f314 & 8) && ((buttons & 0x80) || 0.0f < throttle)) || ((vars->f314 & 8) && 0.0f < vehicle->speed))) {
            a = 1.0f;
            if (!(vars->f314 & 8) && !(buttons & 0x80) && 0.0f < throttle) {
                a = throttle;
            }
            if (vehicle->speed <= 0.0f) {
                game_spring(&vehicle->speed, &vars->speed_rate, per_frame(a * -10.0f), a * 0.027f, a * 0.3f, per_frame_squared(a * 60.0f));
            } else if (!(vars->f314 & 8) && ((buttons & 0x40) || throttle < 0.0f)) {
                b = per_frame(lerp_float(1.0f, 0.6f, a) * 20.0f);
                game_spring(&vehicle->speed, &vars->speed_rate, b, a * 0.015f, a * 0.25f, per_frame_squared(a * 20.0f));
            } else {
                game_spring(&vehicle->speed, &vars->speed_rate, 0.0f, a * 0.1f, a * 0.15f, per_frame_squared(a * 20.0f));
            }
        }
        if (!(buttons & 0xC0) && throttle == 0.0f) {
            game_spring(&vehicle->speed, &vars->speed_rate, 0.0f, 0.012f, 0.3f, per_frame_squared(4.0f));
        }
        if (is_multiplayer == 1 && vars->f726 != 0) {
            game_spring(&vehicle->speed, &vars->speed_rate, 0.0f, 0.1f, 0.15f, 0.0055555557f);
        }
    } else if (vehicle->airborne == 0) {
        game_spring(&vehicle->speed, &vars->speed_rate, 0.0f, 0.1f, 0.15f, 0.0055555557f);
    }
    if (vars->f308 == 0 && 0.43633232f < fabs_asm(moby->pitch)) {
        vars->f337++;
        vars->f337 = MIN(vars->f337, 250);
    } else if (vars->f337 != 0) {
        if (vars->f337 >= 3) {
            vars->f337 -= 2;
        } else {
            vars->f337 = 0;
        }
    }
    if (vars->f337 > 20) {
        f32 slope = (fabs_asm(moby->pitch) - 0.43633232f) * 10.0f;
        f32 force = (slope + 1.0f) * 0.5f;
        if (0.01f < slope) {
            if (moby->pitch < 0.0f) {
                b = lerp_float(vehicle->speed, -0.16666667f, slope);
                game_spring(&vehicle->speed, &vars->speed_rate, b, force * 0.012f, force * 0.3f, per_frame_squared(slope * 4.0f));
            } else {
                b = lerp_float(vehicle->speed, 0.16666667f, slope);
                game_spring(&vehicle->speed, &vars->speed_rate, b, force * 0.012f, force * 0.3f, per_frame_squared(slope * 4.0f));
            }
        }
    }
    if (vehicle->speed < 0.0f) {
        reversing = 1;
        speed = -vehicle->speed;
    } else {
        speed = vehicle->speed;
    }
    if ((reversing == 0 && vehicle->speed < 0.0015000001f) || (driver == 0 && fabs_asm(vehicle->speed) < 0.0025000002f)) {
        speed = 0.0f;
        vehicle->speed = speed;
    }
    do {
        ratio = speed / (top_speed * 0.016666668f);
        ratio = MIN(ratio, 1.0f);
    } while (0);
    {
        f32 grip;
        if (driver != 0) {
            if (vehicle->airborne) {
                grip = 0.05f;
            } else {
                tmp.x = math_ease_out_quad(fabs_asm(steer.x));
                if (vars->f314 & 1) {
                    vars->f31C++;
                    grip = lerp_float(0.6f, 0.05f, tmp.x);
                } else if (vars->f31A < 20 && vars->grip_rate < 0.007f) {
                    grip = 0.045f;
                } else if (0.5f < ratio) {
                    grip = lerp_float(0.6f, 0.05f, tmp.x);
                } else {
                    grip = 0.6f;
                }
            }
        } else {
            grip = 0.6f;
        }
        if (grip < vars->grip) {
            math_approach(&vars->grip, grip, vars->grip_rate * 5.0f);
        } else {
            math_approach(&vars->grip, grip, vars->grip_rate);
        }
    }
    a = 0.008f;
    if ((vars->f314 & 1) && vars->f31C > 20) {
        if (vehicle->air_frames >= 26 || ratio < 0.5f || 0.09f <= vars->grip) {
            tmp.x = angle_distance(moby->yaw, vars->f320);
            vars->f314 &= ~1;
            if (vars->f31C > 10 && 0.43633232f < vu0_load_f(&tmp.x)) {
                vars->f314 |= 2;
                vars->f31E = 30;
            }
        }
    }
    turn_rate = lerp_float(0.072722055f, 0.027634382f, ratio);
    {
        f32 turn_scale = (1.0f - ratio) + 1.0f;
        a = a * MIN(turn_scale, 1.9f);
    }
    if (reversing) {
        do {
            a = a * 0.5f;
            turn_rate = turn_rate * 0.5f;
        } while (0);
    }
    if (speed < 0.10000001f) {
        tmp.x = fraction(0.0f, 0.10000001f, speed);
        /* FAKEMATCH: both ways do the same. The disc loads f313 and masks it (lbu, andi at 0x49B238) and never uses the result: jump2
         * merges two equal ways and drops the branch, and no pass behind it drops the load. */
        if (vars->f313 & 0xF) {
            tmp.x = tmp.x * 0.6f + 0.4f;
        } else {
            tmp.x = tmp.x * 0.6f + 0.4f;
        }
        turn_rate = turn_rate * tmp.x;
    }
    if (vars->f314 & 1) {
        a = a * 1.15f;
        turn_rate = turn_rate * 1.15f;
    }
    turn_rate = MAX(turn_rate, 0.00029088822f);
    math_approach(&vars->f2E4, turn_rate, 0.0058177644f);
    if (driver != 0) {
        if (vehicle->airborne) {
            if (old_yaw == *driver_yaw) {
                do {
                    vehicle->turn_speed -= vehicle->turn_speed * 0.016666668f;
                    if (fabs_asm(vehicle->turn_speed) < 0.00098902f) {
                        vehicle->turn_speed = 0.0f;
                    }
                } while (0);
                moby->yaw = angle_add(moby->yaw, vehicle->turn_speed);
            } else {
                tmp.x = vehicle->turn_speed;
                angle_spring_step(&moby->yaw, &tmp.x, 0, *driver_yaw, a, 0.1f, vars->f2E4);
                if (tmp.x != 0.0f) {
                    vehicle->turn_speed = tmp.x;
                }
            }
        } else {
            angle_spring_step(&moby->yaw, &vehicle->turn_speed, 0, *driver_yaw, a, 0.1f, vars->f2E4);
        }
    } else {
        vehicle->turn_speed -= vehicle->turn_speed * 0.016666668f;
        if (fabs_asm(vehicle->turn_speed) < 0.0043633236f) {
            vehicle->turn_speed = 0.0f;
        } else {
            moby->yaw = angle_add(moby->yaw, vehicle->turn_speed);
        }
    }
    vu0_transpose_unit(vehicle->basis, moby->basis);
    if (vehicle->airborne == 0) {
        if (0.0f < vehicle->turn_speed) {
            f32 lean = -vehicle->turn_speed * -0.3f;
            tmp.x = lean * vehicle->speed;
            v = z_axis(&scratch[0]);
            v = vu0_scale_xyz(v, vu0_float_x(tmp.x));
            vars->corner_push[0] = vu0_add_xyz(vars->corner_push[0], v);
            vars->corner_push[2] = vu0_add_xyz(vars->corner_push[2], v);
            v = vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
            vars->corner_push[1] = vu0_sub_xyz(vars->corner_push[1], v);
            vars->corner_push[3] = vu0_sub_xyz(vars->corner_push[3], v);
        } else {
            f32 lean = vehicle->turn_speed * -0.3f;
            tmp.x = lean * vehicle->speed;
            v = z_axis(&scratch[0]);
            v = vu0_scale_xyz(v, vu0_float_x(tmp.x));
            vars->corner_push[1] = vu0_add_xyz(vars->corner_push[1], v);
            vars->corner_push[3] = vu0_add_xyz(vars->corner_push[3], v);
            v = vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
            vars->corner_push[0] = vu0_sub_xyz(vars->corner_push[0], v);
            vars->corner_push[2] = vu0_sub_xyz(vars->corner_push[2], v);
        }
        tmp.x = fabs_asm(vehicle->turn_speed * vehicle->speed) * 0.5f;
        v = z_axis(&scratch[0]);
        v = vu0_scale_xyz(v, vu0_float_x(tmp.x));
        vehicle->velocity = vu0_add_xyz(vehicle->velocity, v);
    }
    tmp.x = 0.0f;
    if (vehicle->airborne) {
        a = math_atan2(vec_x(vehicle->velocity), vec_y(vehicle->velocity));
    } else {
        tmp.x = -moby->pitch;
        if (reversing) {
            a = angle_add(moby->yaw, 3.1415927f);
        } else {
            a = moby->yaw;
        }
    }
    {
        v = vu0_from_quad(vector_from_angles(D_002233D0, speed, a, tmp.x));
        velocity = vu0_word_x(*(s32 *)&vars->grip);
        v = vu0_scale_xyz(v, velocity);
        velocity = vu0_add_xyz(vehicle->velocity, v);
        vehicle->velocity = velocity;
        if (vehicle->airborne) {
            a = 36.0f;
            if (vars->f312) {
                a = 9.0f;
            }
            velocity = vu0_sub_z(velocity, vu0_float_x(per_frame_squared(a)));
            vehicle->velocity = velocity;
            vehicle->velocity = vector_limit_length_xy(velocity, speed);
        } else {
            velocity = vu0_sub_z(velocity, vu0_const_x(0x3BECA864));
            vehicle->velocity = velocity;
            step = vehicle->velocity;
            step = vu0_max_z(step, vu0_const_x(0xBFA66667));
            vehicle->velocity = step;
            vehicle->velocity = vector_limit_length(step, speed);
        }
    }
    vars->f370 = vehicle->velocity;
    damp(&vars->f3D0);
    settle(&vars->f3D0, 0.001f);
    size = length(&scratch[1], vehicle->velocity);
    if (hover_vehicle_tuning.f14 < size) {
        s32 flags = 0x820;
        s32 count;
        s32 shaken;
        vu0_q heading;
        f32 facing;

        if (is_multiplayer != 1 && cheat_values[6] != 0) {
            flags = 0xC20;
        }
        a = (size - hover_vehicle_tuning.f14) / (hover_vehicle_tuning.f18 - hover_vehicle_tuning.f14);
        a = MIN(a, 1.0f);
        a = MAX(a, 0.0f);
        a = lerp_float(2.0f, 20.0f, a) * vehicle->f338;
        dir = vehicle->velocity;
        normalize(&dir, scratch);
        heading = dir;
        side = moby->basis[0];
        facing = dot(&scratch[0], heading, side);
        vu0_transpose_unit(&scratch[3], moby->basis);
        {
            vu0_q step;
            if (0.0f < facing) {
                /* FAKEMATCH: the two do { } while (0). flow counts a use by its loop depth, and global-alloc gives $s5 to the
                 * address of moby->fC0 only when it counts more uses than the driver: without them the two exchange $s5 and $s6. */
                do {
                    do {
                        point = transform(D_00221AD0, side, moby->basis, &moby->position);
                    } while (0);
                } while (0);
            } else {
                point = transform(D_00221AF0, side, moby->basis, &moby->position);
            }
            step = vu0_scale_xyz(vehicle->velocity, vu0_const_x(0x3F800000));
            point = vu0_add_xyz(point, step);
        }
        count = coll_test_sphere(&point, 0, moby, 0, 1.8f);
        shaken = 0;
        for (i = 0; i < count; i++) {
            vu0_q delta = vu0_sub_xyz(hover_vehicle_nearby_mobys[i]->position, moby->position);
            to_target = delta;
            normalize(&to_target, scratch);
            if (dot(&scratch[0], heading, to_target) < 0.5f) {
                continue;
            }
            if (moby_is_crate(hover_vehicle_nearby_mobys[i])) {
                if (length_squared(&scratch[0], vu0_sub_xyz(hover_vehicle_nearby_mobys[i]->position, moby->position)) < 4.0f) {
                    vu0_q push;
                    vu0_set_xyz_here(push, push_of(moby->yaw, 0.2f, &scratch[0]));
                    moby_damage_queue_hit(hover_vehicle_nearby_mobys[i], moby, 0x800, 1.0f, moby->position, push);
                }
            } else if (hover_vehicle_nearby_mobys[i]->class_id == 0x2073 || hover_vehicle_nearby_mobys[i]->class_id == 0x2639 || func_L01_005917A0(hover_vehicle_nearby_mobys[i])) {
                f32 damage = lethal_damage(hover_vehicle_nearby_mobys[i]);
                moby_damage_queue_hit_default_direction(hover_vehicle_nearby_mobys[i], moby, 0x820, coll_hit_point[0], damage);
            } else if (hover_vehicle_nearby_mobys[i] != 0 && hover_vehicle_nearby_mobys[i]->class_data != 0 && hover_vehicle_nearby_mobys[i]->class_data[0x46] == 0x16) {
                vu0_q v, push;
                do {
                    v = moby_inverse_rotate_vector(moby, delta, &scratch[3]);
                    push = resize(0.16666667f, off_body(v, moby), &scratch[0]);
                } while (0);
                push = vu0_set_z(push, vu0_const_x(0x3D888889));
                moby_damage_queue_hit(hover_vehicle_nearby_mobys[i], moby, 0x800, 9999.9f, coll_hit_point[0], push);
                if (!shaken) {
                    sound_play_moby(2, 0, moby);
                    shaken = 1;
                }
            } else if (!func_00510CA8(hover_vehicle_nearby_mobys[i])) {
                if (hover_vehicle_nearby_mobys[i]->class_data != 0 && (*(u64 *)(hover_vehicle_nearby_mobys[i]->class_data + 0x40) & 0xFF400000000000) == 0x5400000000000) {
                    vu0_q v, push;
                    v = moby_inverse_rotate_vector(moby, delta, &scratch[3]);
                    push = resize(0.13333334f, off_body(v, moby), &scratch[0]);
                    push = vu0_set_z(push, vu0_const_x(0x3D888889));
                    moby_damage_queue_hit(hover_vehicle_nearby_mobys[i], moby, flags, a, coll_hit_point[0], push);
                    if (!shaken) {
                        Type9 *health;
                        sound_play_moby(2, 0, moby);
                        shaken = 1;
                        if (is_multiplayer == 0 && local_play_mode == 0 && current_level == 0xD) {
                            health = moby_get_damage_vars(hover_vehicle_nearby_mobys[i]);
                            if (health != 0 && health->f00 < a && vars->f330 == 0 && D_00247820[0] != 1 && D_0024784C[0] <= 0 &&
                                (hover_vehicle_health_hint_record[0] == 0 || health->health >= 4 || rand_range(0.0f, 1.0f) < 0.25f)) {
                                help_message_show_with_cooldown(0x2871, 0x1EF, 0xE10, 2);
                                vars->f330 = 300;
                            }
                        }
                    }
                }
            }
        }
    }
    vars->f313 &= 0xF;
    for (i = 0; i < 4; i++) {
        f32 share = i < 2 ? 0.8f : 1.0f;
        vars->f313 |= hover_vehicle_collide_corner(moby, &moby->position, &vehicle->velocity, &hit, fabs_asm(vehicle->speed), share, &out, i) << (i + 4);
    }
    hover_vehicle_update_springs(vars);
    side = vars->f3D0;
    step = vehicle->velocity;
    moby->position = vu0_add_xyz(moby->position, vu0_add_xyz(step, side));
    if (vehicle->airborne) {
        if (!reversing) {
            v = z_axis(&scratch[0]);
            v = vu0_scale_xyz(v, vu0_const_x(0));
            vars->corner_push[0] = vu0_add_xyz(vars->corner_push[0], v);
            vars->corner_push[1] = vu0_add_xyz(vars->corner_push[1], v);
        }
        vehicle->air_frames++;
        if (vehicle->air_frames > 20) {
            vars->f31A = 0;
        }
    } else {
        vars->f31A++;
        vars->f31A = MIN(vars->f31A, 1000);
        if (vehicle->air_frames > 30) {
            vars->grip_rate = 0.007f;
        }
        math_approach(&vars->grip_rate, 0.007f, 0.000100000005f);
        vehicle->air_frames = 0;
    }
    if (vehicle->passenger != 0 || (is_multiplayer == 0 && local_play_mode == 0 && vehicle->driver != 0)) {
        if (vars->f317 > 50) {
            f32 t = fraction(0.0f, 10.0f, 60 - vars->f317);
            vu0_q push, arm;
            f32 k;
            moby_get_scaled_joint_matrix(moby, 12, &scratch[0]);
            push = scratch[0];
            arm = scratch[3];
            k = lerp_float(-0.02f, -0.01f, t);
            push = vu0_scale_xyz(push, vu0_float_x(k));
            v = vu0_sub_xyz(arm, *D_00221A90);
            *(vu0_q *)&turn = vu0_cross_xyz(push, v, push);
            vars->f380 = angle_add(vars->f380, turn.x);
            vars->f384 = angle_add(vars->f384, turn.y);
            vars->f388 = angle_add(vars->f388, turn.z * lerp_float(-0.55f, -0.55f, t));
            k = lerp_float(0.0075f, 0.0025f, t);
            push = vu0_scale_xyz(z_axis(&scratch[4]), vu0_float_x(k));
            vars->f3D0 = vu0_sub_xyz(vars->f3D0, push);
        }
    }
    if (is_multiplayer == 1 && vars->f726 > 20) {
        f32 t = fraction(0.0f, 3.0f, vars->f726 - 20);
        vu0_q lift;
        t = lerp_float(0.02f, 0.04f, t);
        lift = vu0_scale_xyz(z_axis(&scratch[0]), vu0_float_x(t));
        vars->f3D0 = vu0_sub_xyz(vars->f3D0, lift);
    }
    {
    f32 share = fraction(0.0f, 0.33333334f, fabs_asm(vehicle->speed));
    share = MIN(share, 1.0f);
    if (share < 0.2f) {
        a = 0.0f;
    } else {
        a = fraction(0.2f, 1.0f, share);
    }
    }
    for (i = 0; i < 4; i++) {
        vu0_q push = ((vu0_q *)vars)[i + 0x39];
        step = *D_00221A90;
        v = vu0_sub_xyz(hover_vehicle_spring_points_ptr[i], step);
        *(vu0_q *)&turn = vu0_cross_xyz(push, v, push);
        turn.z *= a;
        vars->f380 = angle_add(vars->f380, turn.x);
        vars->f384 = angle_add(vars->f384, turn.y);
        vars->f388 = angle_add(vars->f388, turn.z);
    }
    vars->f380 -= vars->f380 * 0.33330000f;
    if (fabs_asm(vars->f380) < 0.00043633234f) {
        vars->f380 = 0.0f;
    }
    vars->f384 -= vars->f384 * 0.33330000f;
    if (fabs_asm(vars->f384) < 0.00043633234f) {
        vars->f384 = 0.0f;
    }
    vars->f388 -= vars->f388 * 0.1666f;
    if (fabs_asm(vars->f388) < 0.00043633234f) {
        vars->f388 = 0.0f;
    }
    moby->fF0 = angle_add(moby->fF0, vars->f380);
    moby->pitch = angle_add(moby->pitch, vars->f384);
    moby->yaw = angle_add(moby->yaw, vars->f388);
    if (0.87266463f < fabs_asm(moby->fF0)) {
        if (moby->fF0 < -0.87266463f) {
            moby->fF0 = -0.87266463f;
            vars->f380 = MAX(vars->f380, 0.0f);
        } else if (0.87266463f < moby->fF0) {
            moby->fF0 = 0.87266463f;
            vars->f380 = MIN(vars->f380, 0.0f);
        }
    }
    if (0.87266463f < fabs_asm(moby->pitch)) {
        if (moby->pitch < -0.87266463f) {
            moby->pitch = -0.87266463f;
            vars->f384 = MAX(vars->f384, 0.0f);
        } else if (0.87266463f < moby->pitch) {
            moby->pitch = 0.87266463f;
            vars->f384 = MIN(vars->f384, 0.0f);
        }
    }
    if (driver != 0) {
        driver->moby->position = moby->position;
        *(vu0_q *)&driver->moby->fF0 = *(vu0_q *)&moby->fF0;
    }
    if (vehicle->passenger != 0) {
        vehicle->passenger->moby->position = moby->position;
        *(vu0_q *)&vehicle->passenger->moby->fF0 = *(vu0_q *)&moby->fF0;
    }
    vehicle_eject_fallen_riders(vehicle, 50.0f);
    if (vehicle->flags & 4) {
        if (driver != 0 && driver->f266D) {
            driver->f2F04 = ((Vec4 *)&moby->position)->x;
            driver->f2F08 = ((Vec4 *)&moby->position)->y;
            driver->f2F0C = ((Vec4 *)&moby->position)->z;
        }
        if (vehicle->passenger != 0 && vehicle->passenger->f266D) {
            vehicle->passenger->f2F04 = vu0_lane_x(moby->position);
            vehicle->passenger->f2F08 = vu0_lane_y(moby->position);
            vehicle->passenger->f2F0C = vu0_lane_z(moby->position);
        }
        vehicle->position = moby->position;
        vehicle->rotation = *(vu0_q *)&moby->fF0;
    }
    if (attached) {
        for (i = 0; i < 7; i++) {
            if (vars->hooked_mobys[i] != -1) {
                *(s32 *)(moby_array + (vars->hooked_mobys[i] << 8) + 0x98) = 0;
            }
        }
    }
    squad_mobys_restore_collision(moby);
}
