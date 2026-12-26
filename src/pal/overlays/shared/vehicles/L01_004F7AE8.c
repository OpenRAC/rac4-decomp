/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "pal/particle_table.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

// Kicks up sparks and dust where a vehicle's wheel touches the ground. kind is the kind of ground:
// on 0, 1, 13 and 14 the wheel gets a decal and twice as many sparks, on 14 all of it sits 0.2 higher.
// The detail level (func_004F9738) decides which cloud of dust comes with it.

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad000[0xD0];
    Moby *wheels[4];
    u8 pad0E0[0x190];
    vu0_q contacts[4];
} Vehicle;

typedef struct {
    u8 pad00[0x5C];
    u8 *dust;
} DustTable; /* D_00298A58 as far as 0x5C, which the header only has as padding */

extern s32 func_004F9738(void);
extern void water_ripple_spawn(vu0_q *, s32, s32, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern u8 *particle_spawn_gray_speck(vu0_q *, vu0_q *, s32, s32);

/* The cosine and the sine of an angle. */
static __inline__ void cos_sin(f32 angle, f32 *x, f32 *y) {
    f32 t[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    *x = vec_x(lanes);
    *y = vec_x(__builtin_prot3w(lanes));
    t[0] = *x;
    t[1] = *y;
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q copy, sum;
    vu0_q saved[2];
    s32 state;

    vu0_resize_copy_begin(v, length, vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), copy, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        vu0_wait_times_q(copy, copy, state);
        return copy;
    }
    return vu0_clear_xyz(v);
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* The same with the word of a constant. */
static __inline__ void set_z_word(vu0_q *v, s32 word) {
    *v = vu0_set_z(*v, vu0_const_x(word));
}

static __inline__ void set_xyz(vu0_q *v, vu0_q xyz) {
    *v = vu0_set_xyz(*v, xyz);
}

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

static __inline__ void add_x(vu0_q *v, f32 x) {
    *v = vu0_add_x(*v, vu0_float_x(x));
}

static __inline__ void add_y(vu0_q *v, f32 y) {
    *v = vu0_add_y(*v, vu0_float_x(y));
}

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames(s32 count) {
    s32 from = 6;

    return (count * 5 + 2) / from;
}

/* count + 1 puffs of dust that drift apart from the wheel. */
#define CLOUD(count, spread, rise, from, to, fade0, fade1, life0, life1, small, large, growth) \
    for (i = count; i >= 0; i--) { \
        f32 x, y; \
        u8 *particle; \
 \
        cos_sin(func_00472F70(), &x, &y); \
        set_xyz(&drift, vu0_pack(vu0_pair_floats(y * spread, x * spread), vu0_pair_const(0, 0))); \
        set_z_word(&drift, rise); \
        color = func_00454480(from, to, func_00472EB8(0.0f, 1.0f)); \
        alpha = func_00472E70(fade0, fade1); \
        life = frames(func_00472E70(life0, life1)); \
        particle = func_00494418(&point, &drift, life, color, func_00472E40(3), alpha, 0, small, large, growth, 0); \
        if (particle != 0) { \
            particle[2] = *((DustTable *)&D_00298A58)->dust; \
        } \
    }

void walker_foot_land_effects(void *unused, Vehicle *vehicle, s32 wheel, s32 kind) {
    vu0_q point = *(vehicle->contacts + wheel);
    vu0_q drift;
    s32 hard = 0;
    s32 level;
    s32 i;
    s32 color, alpha, life;

    if (kind == 0 || kind == 14 || kind == 13) {
        hard = 1;
    }
    if (kind == 1) {
        hard = 1;
    }
    level = func_004F9738();
    if (hard) {
        vu0_q at;
        f32 z = vec_z(point);

        if (kind == 14) {
            z += 0.2f;
        }
        at = point;
        set_z(&at, z);
        water_ripple_spawn(&at, 4, 0, 1.5f, 1.05f);
    }
    if (hard || level == 3) {
        vu0_q flat, v, away;
        f32 height;
        s32 count;

        /* from the axle to the point on the ground; v then serves as the start of each spark */
        flat = vu0_sub_xyz(point, vehicle->wheels[wheel]->position);
        flat = vu0_set_z(flat, vu0_const_x(0));
        v = resized(flat, 0.040000003f);
        away = v;
        height = vu0_lane_z(point);
        if (kind == 14) {
            height += 0.2f;
        }
        count = 8;
        if (hard) {
            count = 16;
        }
        for (i = 0; i < count; i++) {
            f32 x, y;
            vu0_q place;
            vu0_q velocity;
            f32 out, up;
            s32 type;

            cos_sin(rand_angle_pal(), &x, &y);
            if (hard) {
                out = rand_range_pal(0.0f, 0.060000002f);
                up = rand_range_pal(0.060000002f, 0.16000001f);
            } else {
                out = rand_range_pal(0.0f, 0.040000003f);
                up = rand_range_pal(0.020000001f, 0.120000005f);
            }
            velocity = vu0_pack(vu0_xy_floats(y * out, x * out), vu0_z_float(up));
            v = point;
            place = v;
            add_to(&velocity, away);
            add_x(&place, vec_x(velocity) * 8.0f);
            add_y(&place, vec_y(velocity) * 8.0f);
            if (hard) {
                set_z(&place, height - rand_range_pal(0.0f, 0.2f));
            }
            type = rand_below_pal(2);
            particle_spawn_gray_speck(&place, &velocity, type, rand_int_pal(0x5A, 0x78));
        }
    }
    switch (level) {
    case 1:
        CLOUD(9, 0.030000001f, 0x3C23D70B, 0x303840, 0x283038, 0x30, 0x40, 0x28, 0x3C, 105000.0f, 210000.0f, 0.00080000004f);
        break;
    case 2:
        CLOUD(14, 0.050000004f, 0x3C75C290, 0x383028, 0x302820, 0x28, 0x40, 0x28, 0x32, 52500.0f, 105000.0f, 0.0048f);
        break;
    case 3:
        CLOUD(9, 0.040000003f, 0x3C75C290, 0x383028, 0x302018, 0x18, 0x28, 0x1E, 0x32, 105000.0f, 210000.0f, 0.0032000002f);
        break;
    default:
        CLOUD(14, 0.060000002f, 0x3BA3D70B, 0x303030, 0x282828, 0x20, 0x30, 0x14, 0x19, 52500.0f, 105000.0f, 0.0016000001f);
        break;
    }
}
