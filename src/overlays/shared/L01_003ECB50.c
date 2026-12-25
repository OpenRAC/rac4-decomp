/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0_acc.h"

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0000[0x2CD0];
    vu0_q position;
} Player;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Claw;

typedef struct {
    u8 pad00[0x14];
    Claw *claw;
    f32 swing;
    f32 wavelength;
    f32 amplitude;
    Player *player;
    f32 scroll;
    s32 texture;
    u32 color;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern u8 D_00222B10[4];
extern u8 *D_00298A2C[];
extern u64 func_00448F98(s32, s32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00472630(f32, f32);
extern vu0_q func_00477B90(f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00453B10(f32, f32);
extern s32 func_00472590(s32, s32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_00452E98(const vu0_q *, s32, u32, s32, f32, f32, f32);
extern f32 func_00453BA0(f32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);

/* Copies a vector. */
static __inline__ void copy(vu0_q *dst, const vu0_q *src) {
    *dst = *src;
}

/* Sets x and y of a vector to a speed in the direction of angle, z to 0. */
static __inline__ void flat_velocity(vu0_q *dst, f32 angle, f32 speed) {
    f32 pair[2];
    f32 s, c;
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    s = pair[0] * speed;
    c = pair[1] * speed;
    *dst = vu0_set_xyz(*dst, vu0_pack(vu0_pair_floats(c, s), vu0_pair_const(0, 0)));
}

/* The length of a vector in the x of a quadword. */
static __inline__ vu0_q length_quad(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_sqrt_in_slot(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
}

/* The vector at v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resized_at(const vu0_q *v, f32 length) {
    s32 acc;

    return vu0_resize_at_acc(v, length, &acc);
}

/* The same with a second copy of the vector, which the sum is made from. state stands for ACC while the squares are
   added up and for Q from then on. */
static __inline__ vu0_q resized_copy(const vu0_q *v, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q r, copy, out, sum, scale;
    vu0_q saved[2];
    const vu0_q *source = &copy;
    s32 word, state;

    r = *v;
    copy = r; /* read by its address below: the sum works on a copy, the product on r */
    word = vu0_word(length);
    scale = vu0_word_x(word);
    out = *source;
    sum = vu0_sum_acc(vu0_square(out), weight, state);
    vu0_rsqrt_by(scale, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        out = vu0_times_q_last(r, state);
    } else {
        out = vu0_clear_xyz(out);
    }
    return out;
}

/* resized_copy of a vector by value. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    return resized_copy(&v, length);
}

/* Draws the swingshot's cable as a wavy ribbon from the claw to the weapon, twice in different widths and colours, with
   sparks and glows at the claw. */
void func_L01_003ECB50(Moby *moby) {
    Quad quad;
    Vector end, start, velocity;
    Vector cur;
    vu0_q dir, side, bent, off, to, root, from;
    Vars *vars;
    Player *player;
    s32 i, n, spin;
    f32 heading, width, length, t, step, wave, fade, amplitude, size, speed, rise;
    u8 *spark;
    u64 texture;

    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    if (vars == 0) {
        return;
    }
    player = vars->player;
    for (n = 3; n != -1; n--) { /* an empty loop, as on the disc */
    }
    vars->scroll += 0.2f;
    if (vars->scroll >= 3.0f) {
        vars->scroll = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            vars->texture = 14;
            vars->color = 0x3020FF20;
            width = 0.11f;
        } else {
            vars->texture = 0x45;
            vars->color = 0x80208040;
            width = 0.05f;
        }
        texture = func_00448F98(vars->texture, 1);
        {
            u64 test = 0xFF9000000260UL, clamp = 0xFF00000044UL;

            quad.color[3] = vars->color;
            quad.color[2] = vars->color;
            quad.color[1] = vars->color;
            quad.color[0] = vars->color;
            quad.registers[1] = texture;
            quad.registers[2] = test;
            quad.registers[3] = clamp;
            quad.registers[0] = 0;
        }
        quad.uv[0][0] = vars->scroll + 0.0f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = vars->scroll + 1.0f;
        quad.uv[1][1] = 0.0f;
        quad.uv[2][0] = vars->scroll + 0.0f;
        quad.uv[2][1] = 1.0f;
        quad.uv[3][0] = vars->scroll + 1.0f;
        quad.uv[3][1] = 1.0f;
        func_0046C978(moby, 1, &end.q);
        copy(&start.q, &vars->claw->position);
        cur.q = start.q;
        heading = func_004539F0(vec_x(player->position) - vec_x(moby->position),
                                vec_y(player->position) - vec_y(moby->position));
        spin = func_00472630(2.0f, 5.0f);
        func_00477B90(0.01f);
        size = func_004725D8(0.4f, 0.6f);
        speed = func_004725D8(4.5f, 6.0f);
        flat_velocity(&velocity.q, func_00453B10(heading, func_00472630(0.0f, 1.3962634f)), speed * (1.0f / 60.0f));
        rise = func_004725D8(0.0f, 0.5f) * (1.0f / 60.0f);
        velocity.q = vu0_set_z(velocity.q, vu0_float_x(rise));
        func_L00_00617B48(&start.q, &velocity.q, func_00472590(15, 25), 0x40FF7F, spin, 0x7F, 0x7F, size * 210000.0f,
                          2100.0f, 0.0044444446f, 6);
        spin = -(spin * 2);
        n = func_00472590(15, 25);
        size *= 3.0f;
        spark = func_L00_00617B48(&start.q, &velocity.q, n, 0xFF20, spin, 0x30, 0x30, size * 210000.0f, 4200.0f,
                                  0.0044444446f, 0);
        if (spark) {
            spark[2] = *D_00298A2C[0];
        }
        func_00452E98(&start.q, 0x31, 0x2F208040, 1, 0.25f, 0.125f, 0.0f);
        func_00452E98(&start.q, 0x31, 0x2F208040, 1, 0.4f, 0.124f, 0.0f);
        func_00452E98(&start.q, 0xB, 0x2F007F00, 1, 0.55f, 0.123f, 0.0f);
        from = start.q;
        dir = vu0_sub_xyz(end.q, from);
        root = length_quad(dir);
        quad.corner[0] = start.q;
        quad.corner[2] = start.q;
        quad.corner[0] = vu0_sub_z(quad.corner[0], vu0_float_here(width));
        quad.corner[2] = vu0_add_z(quad.corner[2], vu0_float_here(width));
        length = vu0_read_x(root);
        bent = vu0_sub_z(dir, vu0_const_x(0x3DCCCCCD));
        side = vu0_cross_xyz(dir, bent, dir);
        vu0_cross_held(side, dir); /* nobody reads it: the disc keeps only its first step */
        amplitude = func_00453928(func_00453BA0(vars->swing));
        t = 0.0f;
        while (t < length) {
            step = 0.4f;
            if (length - t < step) {
                step = length - t;
            }
            t += step;
            fade = func_00453940(t * 3.1415927f / length);
            wave = func_00453940(func_00453BA0(t * 3.1415927f / vars->wavelength)) * fade * amplitude * vars->amplitude;
            dir = resized_at(&dir, step);
            cur.q = vu0_add_xyz(cur.q, dir);
            quad.corner[1] = cur.q;
            quad.corner[3] = cur.q;
            to = vu0_sub_xyz(player->position, cur.q);
            off = vu0_cross_xyz(to, dir, to);
            off = vu0_resize_at(&off, width);
            quad.corner[1] = vu0_add_xyz(quad.corner[1], off);
            quad.corner[3] = vu0_sub_xyz(quad.corner[3], off);
            bent = resized(side, wave);
            quad.corner[1] = vu0_add_xyz(quad.corner[1], bent);
            quad.corner[3] = vu0_add_xyz(quad.corner[3], bent);
            func_0044DB58(D_00222B10, &quad, 0, 1);
            start.q = cur.q;
            quad.corner[0] = quad.corner[1];
            quad.corner[2] = quad.corner[3];
        }
    }
}
