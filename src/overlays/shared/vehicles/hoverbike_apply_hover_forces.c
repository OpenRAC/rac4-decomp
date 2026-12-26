/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 p0[0x20];
    u8 state;
    u8 p21[0xB2 - 0x21];
    s16 fB2;
    u8 pB4[0xC0 - 0xB4];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 p0[0x250];
    vu0_q velocity;
    u8 p260[0x80];
    u8 airborne;
} Vars;

typedef struct {
    u8 net_id[0x170];
    Vars *vehicle;
    u8 p174[0x1CC - 0x174];
    u8 jump_timer;
    u8 p1CD;
    u8 no_jump;
    u8 p1CF;
    f32 f1D0;
    f32 f1D4;
} Vehicle;

typedef struct {
    u8 p0[0x20];
    vu0_q f20;
    vu0_q f30;
    vu0_q normal;
    u8 p50[0x30];
    vu0_q f80;
    vu0_q f90;
    vu0_q fA0;
    f32 fraction;
    s32 fB4;
    u8 hit;
    u8 floor;
    u8 slippery;
    u8 fBB;
    u8 low_bounce;
    u8 pBD[3];
} Probe;

typedef struct {
    u8 p0[0x48];
    s32 contact_count;
    f32 contact_ratio;
    u8 f50;
} Contact;

extern s32 game_frame_count[1];
extern s32 D_00223450[2];
extern Probe hoverbike_ground_probes[3];
extern Contact hoverbike_work;
extern s32 timer_tick_byte(void *);
extern f32 lerp_float(f32, f32, f32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void sound_set_volume(s32, s32);
extern f32 cyclic_curve_sample_table(s32 *, s32, f32);

s32 D_002221AC = 0x180;

typedef struct {
    vu0_q q;
} Vector;

static __inline__ f32 part_of(s32 value, f32 parts) {
    return value / parts;
}

static __inline__ f32 at_most(f32 value, f32 limit) {
    return value > limit ? limit : value;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void add_to(vu0_q *v, vu0_q offset) {
    *v = vu0_add_xyz(*v, offset);
}

static __inline__ vu0_q scaled(Vector v, vu0_q scale) {
    vu0_q copy[1];
    f32 *at = (f32 *)&v;

    copy[0] = *(vu0_q *)at;
    return vu0_scale_xyz(copy[0], scale);
}

static __inline__ vu0_q doubled(Vector v) {
    vu0_q copy[1];
    f32 *at = (f32 *)&v;

    copy[0] = *(vu0_q *)at;
    return vu0_scale_lit(copy[0], 2.0f);
}

/* The rates of the climb in x, y and z. */
static __inline__ vu0_q climb(void) {
    vu0_q xy = vu0_xy_const(0x3C638E39, 0x3C638E39);
    vu0_q z = vu0_z_const(0x3D638E39);

    return vu0_join(xy, z);
}

/* Lifts a vehicle that stands on its probes when the button is held, pulls it down, and pushes it by the ground under
 * each of its three probes. */
void hoverbike_apply_hover_forces(Moby *moby, Vehicle *bike_vars, s32 buttons) {
    Vars *vars;
    s32 jump_held;

    buttons &= 0x44;
    jump_held = buttons != 0;
    vars = bike_vars->vehicle;

    if (hoverbike_work.contact_count >= 2 && !bike_vars->no_jump && ((jump_held && bike_vars->jump_timer == 0) || bike_vars->jump_timer >= 0x1F)) {
        s32 rows;
        f32 limit = 0.16666667f;
        f32 speed;

        rows = (s32)moby->basis;
        speed = dot(vars->velocity, ((vu0_q *)rows)[2]);
        if (bike_vars->jump_timer == 0) {
            bike_vars->jump_timer = 0x23;
            sound_set_volume(sound_play_moby(0xB, 0, moby), D_002221AC);
        }
        if (speed < limit) {
            vars->velocity = vu0_add_xyz(vars->velocity, vu0_mul_xyz(((vu0_q *)rows)[2], climb()));
            speed = dot(vars->velocity, ((vu0_q *)rows)[2]);
            if (speed >= limit) {
                vars->velocity = vu0_sub_apart_xyz(vars->velocity, vu0_scale_xyz(((vu0_q *)rows)[2], vu0_float_x(speed - limit)));
                bike_vars->jump_timer = 0x1E;
            } else {
                timer_tick_byte(&bike_vars->jump_timer);
            }
        } else {
            bike_vars->jump_timer = 0x1E;
        }
    } else {
        bike_vars->jump_timer = bike_vars->jump_timer < 0x1F ? bike_vars->jump_timer : 0x1E;
        if (bike_vars->jump_timer >= 2 || (!jump_held && !vars->airborne)) {
            timer_tick_byte(&bike_vars->jump_timer);
        }
    }
    {
        Vector up = { vu0_rotated_axis() };
        vu0_q *basis;
        f32 pull;
        vu0_q way;
        vu0_q total;
        vu0_q push;
        Probe *probe;
        s32 i;

        pull = lerp_float(0.0055555557f, 0.0069444445f, hoverbike_work.contact_ratio);
        vars->velocity = vu0_sub_apart_xyz(vars->velocity, scaled(up, vu0_float_x(pull)));
        pull = cyclic_curve_sample_table(D_00223450, moby->fB2 + 0x100, part_of(game_frame_count[0] % 10000, 10000.0f)) * 0.0005f + 0.004166667f;
        if (hoverbike_work.contact_count == 0 || moby->state == 3 || moby->state == 5) {
            return;
        }
        qzero_r(&total);
        push = vu0_zero_r();
        basis = moby->basis;
        for (i = 0, probe = hoverbike_ground_probes; i < 3; i++, probe++) {
            f32 part;
            f32 room;
            f32 force;

            if (!probe->hit) {
                return;
            }
            if (probe->low_bounce) {
                part = 0.0f;
                add_to(&total, doubled(up));
            } else if (probe->floor) {
                add_to(&total, probe->normal);
                part = 0.4f;
            } else if (probe->slippery) {
                add_to(&total, vu0_scale_lit(probe->normal, 3.0f));
                part = 0.5f;
            } else {
                part = 0.25f;
            }
            room = 1.0f - probe->fraction;
            force = at_most(room * room * 1.4285715f, 1.0f) * pull;
            vu0_lerp_into(way, probe->normal, basis[2], vu0_float_x(part));
            add_to(&push, vu0_resize_copy(way, force));
        }
        vu0_normalize(&total);
        {
            f32 speed = dot(total, vars->velocity);

            if (speed <= 0.0f) {
                vars->velocity = vu0_sub_apart_xyz(vars->velocity, vu0_scale_xyz(total, vu0_float_x(speed * hoverbike_work.contact_ratio * 0.1f)));
            } else if (bike_vars->jump_timer < 0x19) {
                vu0_q way = vu0_scale_xyz(total, vu0_float_x(speed * hoverbike_work.contact_ratio));

                if (hoverbike_work.f50) {
                    way = vu0_scale_xyz(way, vu0_const_x(0x3DCCCCCD));
                } else {
                    way = vu0_scale_xyz(way, vu0_const_x(0x3CCCCCCD));
                }
                vars->velocity = vu0_sub_apart_xyz(vars->velocity, way);
            }
        }
        vars->velocity = vu0_add_xyz(vars->velocity, push);
        if (hoverbike_work.f50) {
            for (i = 0, probe = hoverbike_ground_probes; i < 3; i++, probe++) {
                if (probe->slippery) {
                    vu0_q step;

                    step = vu0_resize_copy(total, at_most(probe->fraction * probe->fraction, 1.0f) * 0.0020833334f);
                    vars->velocity = vu0_sub_apart_xyz(vars->velocity, step);
                }
            }
        }
    }
}
