/* Not matching yet: BYTES 16/1328 (8 words differ) (tools/try_func.py func_L00_00619EA8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

/* What a swirling particle keeps: lengths are in 1/128, the two colours have four bits a channel. */
typedef struct {
    u16 first_color;
    u16 last_color;
    s8 turns;
    u8 angle;
    u8 first_radius;
    u8 last_radius;
    s16 way_x;
    s16 way_y;
    s16 way_z;
    u16 first_size;
    s16 place_x;
    s16 place_y;
    s16 place_z;
    u16 last_size;
    s16 side_x;
    s16 side_y;
    s16 side_z;
    u16 life;
} Swirl;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 age;
    f32 size;
    vu0_q position;
    Swirl swirl;
} Particle;

extern f32 func_00453BA0(f32);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_004756A8(s32, s32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_00490AC8(Particle *);

/* A colour of four bits a channel as one of eight. */
static __inline__ s32 wide_color(s32 color)
{
    return (((s16)color >> 12) << 28) | (((s16)color >> 8 & 0xFF) << 20) | (((s16)color >> 4 & 0xFF) << 12) | ((color & 0xFF) << 4);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_own_ones(vu0_square(v)), saved));
}

/* The vector (x, y, z, 0). */
static __inline__ vu0_q vector(f32 x, f32 y, f32 z)
{
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* A sixteenth of a byte. */
static __inline__ f32 sixteenth(s32 value)
{
    return value * 0.0625f;
}

static __inline__ f32 radius_at(s32 from, s32 to, f32 t)
{
    return func_004756D0(from * 0.0625f, to * 0.0625f, t);
}

static __inline__ s32 blend_color(s32 from, s32 to, f32 t)
{
    return func_00453C68(wide_color(from), wide_color(to), t);
}

/* A signed number of six bits. */
static __inline__ s32 signed_six(s32 bits)
{
    if (bits & 0x20) {
        bits = -(bits ^ 0x20);
    }
    return bits;
}

static __inline__ void turn_by(Particle *p, s32 spin)
{
    u8 *angle = &p->angle;
    u8 old = *angle;

    if (spin & 0x20) {
        spin = -(spin ^ 0x20);
    }
    *angle = old + spin;
}

static __inline__ u8 spun(u8 angle, s32 spin)
{
    if (spin & 0x20) {
        spin = -(spin ^ 0x20);
    }
    return angle + spin;
}

static __inline__ void add_to(u8 *angle, s32 spin)
{
    *angle += spin;
}

static __inline__ s32 signed_six2(u32 bits)
{
    s32 value = bits;

    if (value & 0x20) {
        value ^= 0x20;
        value = -value;
    }
    return value;
}

/* Moves a particle along its way and around it: the angle and the distance from the way run from their first to their last
 * value over its life, as its colour and its size do. The w lane of side is read before it is set, as on the disc. */
void func_L00_00619EA8(Particle *p)
{
    vu0_q side;
    vu0_q quat;
    vu0_q unit;
    vu0_q way;
    Swirl *s = &p->swirl;
    s32 life = s->life & 0x3FF;
    s32 bits;
    s32 last_bits;
    vu0_q move, held;
    vu0_q *at, *turn;
    
    f32 t, step, radius, first, angle;

    p->age++;
    if (p->age >= life) {
        func_00490AC8(p);
        return;
    }
    t = (f32)p->age / (f32)life;
    way = vu0_pack(vu0_xy_floats((f32)s->way_x * 0.0078125f, (f32)s->way_y * 0.0078125f), vu0_z_float((f32)s->way_z * 0.0078125f));
    step = length(way) / (f32)life;
    p->position = vu0_set_xyz(p->position, vector((f32)s->place_x * 0.0078125f, (f32)s->place_y * 0.0078125f, (f32)s->place_z * 0.0078125f));
    move = vu0_resize_at(&way, step);
    p->position = vu0_add_xyz(p->position, move);
    s->place_x = (s32)(vec_x(p->position) * 128.0f);
    s->place_y = (s32)(vu0_lane_y(p->position) * 128.0f);
    s->place_z = (s32)(vu0_lane_z(p->position) * 128.0f);
    radius = func_004756D0(sixteenth(s->first_radius), sixteenth(s->last_radius), t);
    first = (f32)s->angle * 1.40625f * 0.017453292f;
    angle = func_00453BA0(func_004756D0(-3.1415927f, 3.1415927f, (f32)s->turns * 0.0625f * t) + first);
    at = &side;
    side = vu0_set_xyz(side, vector(radius * ((f32)s->side_x * 0.0078125f), radius * ((f32)s->side_y * 0.0078125f), radius * ((f32)s->side_z * 0.0078125f)));
    held = side;
    unit = way;
    turn = &quat;
    vu0_normalize(&unit);
    
    *turn = vu0_axis_quat(unit, angle * 0.5f);
    *at = vu0_spin_back(held, vu0_scale(quat, vu0_root2_x()));
    p->position = vu0_add_xyz(p->position, side);
    p->color = blend_color(s->first_color, s->last_color, t);
    p->size = (f32)func_004756A8(s->first_size << 6, s->last_size << 6, t);
    bits = s->life >> 10;
    if (bits & 0x20) {
        bits ^= 0x20;
        bits = -bits;
    }
    p->angle += bits;
}
