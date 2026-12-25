/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad8[0x24 - 8];
    f32 speed;
    u8 pad28[0x78 - 0x28];
    f32 size;
    u8 pad7C[0xBC - 0x7C];
    f32 reach;
    u8 padC0[0xF8 - 0xC0];
    f32 fF8;
    s32 kind;
    u8 pad100[0x120 - 0x100];
    vu0_q push;
    u8 pad130[0x170 - 0x130];
    vu0_q place;
} Light;

extern s32 game_frame_count;
extern s32 current_level;

extern u8 *func_00414BC0(vu0_q *, vu0_q *, u32, f32, f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern vu0_q func_004785C0(f32, f32);
extern void func_004925B0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern u8 *func_00493BD0(vu0_q *, s32, s32, f32, f32);

/* The length of a vector's first two lanes. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Puts four floats into a vector in memory. */
static __inline__ void put_lanes(vu0_q *out, f32 x, f32 y, f32 z, f32 w) {
    *out = vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* Adds to the z lane of a vector in memory. */
static __inline__ void raise(vu0_q *p, vu0_q by) {
    *p = vu0_add_z(*p, by);
}

/* A vector times a factor. */
static __inline__ void put_scaled(vu0_q *out, const vu0_q *v, vu0_q factor) {
    *out = vu0_scale_xyz(*v, factor);
}

/* Sets the w lane of a vector in memory. */
static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Adds to the x lane of a vector in memory. */
static __inline__ void move_x(vu0_q *p, f32 by) {
    *p = vu0_add_x(*p, vu0_float_x(by));
}

/* Adds to the y lane of a vector in memory. */
static __inline__ void move_y(vu0_q *p, f32 by) {
    *p = vu0_add_y(*p, vu0_float_x(by));
}

/* Lights and sparks of a flame: a glow, a row of flares along its reach, and as many sparks thrown out of it as it is
   strong. */
void func_00486E28(s32 seed, Light *light) {
    vu0_q at;
    vu0_q lift = vu0_const_x(0x3D23D70A);
    s32 color = current_level == 4 ? 0x18204030 : 0x18808080;
    s32 count = 0;
    s32 i;

    at = light->place;
    raise(&at, lift);
    if ((game_frame_count & 0xF) == ((seed >> 8) & 0xF)) {
        func_004785C0(-light->size * 0.5f, light->size * 0.5f);
        func_00493BD0(&at, 0, color, light->size * func_00472EB8(0.4f, 0.6f), 5250.0f);
    }
    if (fabs_asm(vu0_lane_z(light->push)) > 0.020000001f) {
        if (!(light->flags & 0x80000)) {
            f32 reach = light->size * 40.0f * fabs_asm(vu0_lane_z(light->push));

            if (light->kind == 14) {
                reach *= 0.5f;
            }
            while (reach > light->size) {
                vu0_q none[1];
                u32 flame = current_level == 4 ? 0x80204030 : 0x80462828;

                none[0] = 0;
                func_00414BC0(&at, none, flame, light->size, reach);
                reach -= 2.0f;
                func_00493BD0(&at, 0, color, light->size, (reach - light->size) * 210000.0f * 0.0333333f);
                count += (s32)(fabs_asm(vu0_lane_z(light->push)) * 25.166666f * light->size);
            }
        }
        func_00493BD0(&at, 0, color, light->size, func_00472EB8(10500.0f, 21000.0f));
        count += (s32)(fabs_asm(vu0_lane_z(light->push)) * 25.166666f * light->size);
    }
    if (length_xy(light->push) > 0.020000001f) {
        if ((game_frame_count & 1) == ((seed >> 8) & 1)) {
            func_004785C0(-light->size * 0.5f, light->size * 0.5f);
            func_00493BD0(&at, 0, color, light->size, 10500.0f);
        }
        count += (s32)(light->fF8 * 4.0f * light->size);
    }
    for (i = 0; i < count; i++) {
        s32 vf15, acc;
        f32 pair[2];
        vu0_q lanes, velocity, change;
        vu0_q from;
        f32 angle, radius, rise, x, y, a, b;
        s32 life, fade;
        u32 start, end;
        s32 kind;

        angle = func_00472F70();
        radius = func_00472EB8(0.0f, light->reach * 0.5f + 0.040000003f);
        lanes = vu0_c60_acc(angle, vf15, acc);
        pair[0] = vec_x(lanes);
        pair[1] = vec_x(__builtin_prot3w(lanes));
        a = pair[0];
        b = pair[1];
        x = b * radius;
        y = a * radius;
        rise = func_00472EB8(0.0f, fabs_asm(vu0_lane_z(light->push)) * 0.8f) + 0.040000003f;
        put_lanes(&velocity, x, y, rise, func_00472EB8(0.1f, 0.3f));
        from = at;
        move_x(&from, func_00472EB8(0.0f, b * light->size * 0.5f));
        move_y(&from, func_00472EB8(0.0f, a * light->size * 0.5f));
        life = (func_00472E70(40, 80) * 5 + 2) / 6;
        fade = (func_00472E70(10, 30) * 5 + 2) / 6;
        put_scaled(&change, &velocity, vu0_lit_x(0.25f));
        raise(&change, vu0_float_x(-(light->speed * 0.00040000002f) * (life + 1)));
        set_w(&change, vu0_w_float_spent(vu0_lane_w_from(&velocity)));
        kind = light->kind;
        start = kind == 14 ? 0x80688040 : 0x80806060;
        end = kind == 14 ? 0x80688040 : 0x60808080;
        if (current_level == 4) {
            end = start = 0x80204030;
        }
        func_004925B0(&from, &velocity, &change, start, end, 1, life, fade, 35);
    }
}
