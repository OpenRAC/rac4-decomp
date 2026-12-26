/* cflags: -mvu0-use-vf0-vf8 @divpad */
#include "common.h"
#include "vu0_reg.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 time, alpha, streak_alpha, size, streak_len, streak_width;
} Key;

typedef struct {
    s32 joint;
    f32 length;
    f32 size;
    s16 life;
    u8 flip;
    u8 timer;
    union { struct { u32 head, streak; } c; u64 both; } color;
    f32 angle;
    u8 orient;
    u8 trail;
    u8 pad1E;
    u8 trail_orient;
    s32 trail_joint;
    f32 trail_length;
    f32 trail_size;
    f32 trail_angle;
    u32 trail_color;
    u32 trail_streak_color;
    f32 trail_time;
    f32 trail_step;
    vu0_q offset;
    vu0_q dir;
    vu0_q trail_offset;
    vu0_q trail_dir;
} Vars;

/* The zero vector. gcse hashes the line of its asm, and the stack slots follow the hash: lines 21 to 63 give the disc's order. */
static __inline__ vu0_q clear(void) {
    return vu0_clear_here();
}

typedef struct Moby Moby;
struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x10];
    u8 drawn;
    u8 pad32[0x38];
    u16 age;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[4];
    vu0_q basis[3];
};

typedef struct { f32 u, v; } St;
typedef struct { vu0_q side; u8 pad[0x460]; } Camera;

/* Fade of the trail's brightness and size, then width, length and depth of the glow, then length, width and lift of the streak. */
f32 D_00221578 = 0.25f;
f32 D_0022157C = 0.5f;
f32 D_00221580 = 1.0f;
f32 D_00221584 = 0.1f;
f32 D_00221588 = 0.1f;
f32 flash_streak_length_scale = 8.0f;
f32 flash_streak_width_scale = 1.0f;
f32 D_00221594 = 0.1f;

/* The corners and colours of the quad that is drawn. */
typedef struct {
    vu0_q *corners;
    u32 *colors;
} Quad;

extern Quad quad_corners;
extern St *quad_uvs;
extern u8 *moby_array;
extern s32 game_frame_count;
extern s32 current_view;
extern vu0_q camera_position[];
extern Camera D_00230450[];
extern Key flash_draw_life_fraction_keys[];
extern Key flash_draw_age_keys[];
extern vu0_q unit_square_corners[];
extern u8 strip_texcoord_sets[];

extern void moby_delete(void *);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern u32 color_mix(u32, u32, f32);
extern f32 lerp_float(f32, f32, f32);

/* Entry i of the texture table. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* A value between -1 and 1 that depends on n only. */
static __inline__ f32 noise(s32 n) {
    n = (n << 13) ^ n;
    return 1.0f - (f32)((n * (n * n * 0x3D73 + 0xC0AE5) + 0x5208DD0D) & 0x7FFFFFFF) / 1073741824.0f;
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* Corner i of a square. */
static __inline__ vu0_q corner(s32 i) {
    return unit_square_corners[i];
}

/* The point v turned and moved by the rows of m; the first row comes by value. */
static __inline__ void put(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, first, m[1], m[2], m[3], acc);
    *out = r[0];
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* The vector at v turned by the quaternion at quat. */
static __inline__ void turn_to(vu0_q *out, const vu0_q *v, const vu0_q *quat, s32 *acc) {
    *out = vu0_spin_acc(*v, vu0_scale_root2_apart(*quat), *acc);
}

static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

static __inline__ void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* The point at from moved along dir by far. */
static __inline__ void move_ahead(vu0_q *out, const vu0_q *from, const vu0_q *dir, vu0_q far) {
    vu0_q ahead = vu0_scale_xyz(*dir, far);

    add_to(out, from, &ahead);
}

static __inline__ s32 camera_offset(s32 i) {
    return i * sizeof(Camera);
}

/* The value between two keys. */
static __inline__ f32 mix(f32 a, f32 b, f32 t) {
    return lerp_float(a, b, t);
}

/* A quad facing the camera, turned by an angle, moved towards the camera by depth. */
static __inline__ void billboard(const vu0_q *at, f32 angle, f32 width, f32 height, f32 depth) {
    vu0_q m[4];
    vu0_q from, view, side, up, quat, right;
    s32 i, acc;

    from = *at;
    view = vu0_sub_xyz(camera_position[0], from);
    vu0_normalize_reg(&view);
    angle = angle * 0.5f;
    quat = vu0_axis_quat_reg(view, angle, clear());
    side = cross(view, *(const vu0_q *)((u8 *)D_00230450 + camera_offset(current_view)), view, &acc);
    up = cross(side, view, side, &acc);
    turn_to(&view, &view, &quat, &acc);
    turn_to(&side, &side, &quat, &acc);
    turn_to(&up, &up, &quat, &acc);
    side = vu0_resize_at_reg(&side, width, &acc);
    right = side;
    side = vu0_resize_at_reg(&up, height, &acc);
    up = side;
    side = vu0_resize_at_reg(&view, depth, &acc);
    side = vu0_set_w_one(vu0_add_xyz(side, *at));
    set_rows(m, view, right, up, side);
    for (i = 0; i < 4; i++) {
        const vu0_q *rows = m;

        put(&quad_corners.corners[i], corner(i), rows[0], rows);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* A quad between two points, width across the view, lifted towards the camera. */
static __inline__ void streak(vu0_q *start, vu0_q *end, f32 width, f32 lift) {
    const vu0_q *eye = &camera_position[0];
    vu0_q from, view, way, side, up, sum, diff, half;
    s32 acc;

    from = *start;
    view = vu0_sub_xyz(*eye, from);
    sub_to(&way, end, start);
    side = cross(way, view, way, &acc);
    way = vu0_resize_own_word(&side, width);
    half = way;
    way = view; /* FAKEMATCH: nothing reads it. With way unchanged gcse puts it in place of half, and the disc has the copy. */
    up = vu0_resize_at_reg(&view, -lift, &acc);
    diff = vu0_sub_xyz(up, half);
    side = vu0_add_xyz(half, up);
    sum = side;
    add_to(&quad_corners.corners[0], start, &sum);
    add_to(&quad_corners.corners[1], start, &diff);
    add_to(&quad_corners.corners[2], end, &sum);
    add_to(&quad_corners.corners[3], end, &diff);
    draw_buffers_submit_quad(&quad_corners, 1);
}

static __inline__ void set_colors(u32 color) {
    quad_corners.colors[0] = color;
    quad_corners.colors[1] = color;
    quad_corners.colors[2] = color;
    quad_corners.colors[3] = color;
}

/* The streak's texture, or its mirror image. */
static __inline__ void set_streak_texture(u8 flip) {
    if (flip) {
        copy_aligned(quad_uvs, entry(strip_texcoord_sets, 4), 0x20);
    } else {
        copy_aligned(quad_uvs, entry(strip_texcoord_sets, 3), 0x20);
    }
}

/* The z axis. */
static __inline__ vu0_q z_axis(void) {
    vu0_q r[1];

    r[0] = vu0_rotated_axis();
    return r[0];
}

/* The basis of a shot: its direction, then two normals, from the parent's up axis or the z axis. */
#define ORIENT(row, parent, dir)                                        \
    {                                                                   \
        vu0_q *unit, x;                                                 \
        s32 acc;                                                        \
                                                                        \
        row[0] = dir;                                                   \
        if (parent != 0) {                                              \
            row[1] = cross(dir, parent->basis[2], dir, &acc);           \
        } else {                                                        \
            row[1] = cross(dir, z_axis(), dir, &acc);                   \
        }                                                               \
        unit = &row[1];                                                 \
        vu0_normalize_by(unit, vu0_ones_reg());                         \
        x = row[0];                                                     \
        row[2] = cross(row[1], x, row[1], &acc);                        \
        unit = &row[2];                                                 \
        vu0_normalize_by(unit, vu0_ones_reg());                         \
    }

static __inline__ void copy_basis(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

static __inline__ void copy_matrix(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}

/* FAKEMATCH: the disc saves $s2 (the word of a width) and $s4 (the word of the root of 2) with sq. Both are 32-bit variables, and GCC saves with sq
 * only a register that an insn sets in a 128-bit mode: no C form gives both. (The compiler drops the first attribute of a list.) */
void flash_draw(Moby *moby) __attribute__((register_precision(s2, 128))) __attribute__((register_precision(s2, 128))) __attribute__((register_precision(s4, 128)));

/* Draws a shot's glow: the head, the streak and the fading trail behind it. */
void flash_draw(Moby *moby) {
    Vars *vars;
    Key *key, *next_key;
    f32 life_fraction, key_fraction;
    f32 size, width, len, depth, alpha;
    f32 w1, w2, a;
    u32 color;
    vu0_q end;
    s32 seed;

    if (moby == 0) {
        return;
    }
    if (moby->state == 0xFE) {
        return;
    }
    if (moby->state == 0xFD) {
        return;
    }
    if (moby->parent != 0) {
        if (moby->parent->state == 0xFE) {
            return;
        }
        if (moby->parent->state == 0xFD) {
            return;
        }
    }
    if (moby->parent->drawn == 0) {
        return;
    }
    vars = moby->vars;
    key = 0;
    next_key = 0;
    seed = game_frame_count * (((u8 *)moby - moby_array) >> 8);
    life_fraction = (f32)moby->age / (f32)vars->life;
    key_fraction = 0.0f;
    if (vars->color.both != 0) {
        s32 i = 0;

        while (flash_draw_life_fraction_keys[i + 1].time < life_fraction) {
            i++;
        }
        key = &flash_draw_life_fraction_keys[i];
        next_key = &flash_draw_life_fraction_keys[i + 1];
        key_fraction = (life_fraction - key->time) / (next_key->time - key->time);
        if (vars->joint >= 0) {
            vu0_q m[4];

            if (moby->parent == 0 || moby->parent->state == 0xFE || moby->parent->state == 0xFD) {
                moby_delete(moby);
                return;
            }
            moby_joint_world_matrix(moby->parent, vars->joint, m);
            put_at(&moby->pos, &vars->offset, m);
            if (vars->orient) {
                vu0_q dir;

                put_at(&dir, &vars->dir, m);

                ORIENT(moby->basis, moby->parent, dir);
            } else {
                copy_basis(moby->basis, m);
            }
        }
    }
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    if (vars->color.c.head != 0) {
        size = mix(key->size, next_key->size, key_fraction);
        width = D_00221580 * vars->size * size;
        len = D_00221584 * vars->size;
        depth = D_00221588 * vars->size;
        alpha = mix(key->alpha, next_key->alpha, key_fraction);
        if (1.0f < alpha) {
            s32 i;

            color = vars->color.c.head & 0xFF000000;
            for (i = 0; i < 3; i++) {
                s32 c = (s32)(vars->color.c.head & (0xFF << (i * 8))) >> (i * 8);

                c = (s32)((f32)c * alpha);
                if (c >= 0x100) {
                    c = 0xFF;
                }
                color |= c << (i * 8);
            }
        } else {
            color = color_mix(vars->color.c.head & 0xFF000000, vars->color.c.head, alpha);
        }
        set_colors(color);
        gs_set_texture(&quad_corners, 0x41);
        copy_aligned(quad_uvs, entry(strip_texcoord_sets, 3), 0x20);
        move_ahead(&end, &moby->pos, &moby->basis[0], vu0_float_here(len));
        billboard(&end, vars->angle, width, width, depth);
        {
            w1 = width * (noise(seed++) * 0.45f + 0.5f);
            w2 = width * (noise(seed++) * 0.45f + 0.5f);
            a = noise(seed++) * 3.14159274f;
            billboard(&end, a, w1, w2, depth);
        }
    }
    if (vars->color.c.streak != 0) {
        len = flash_streak_length_scale * vars->length * mix(key->streak_len, next_key->streak_len, key_fraction);
        width = flash_streak_width_scale * vars->size * mix(key->streak_width, next_key->streak_width, key_fraction);
        depth = D_00221594 * vars->size;
        alpha = mix(key->streak_alpha, next_key->streak_alpha, key_fraction);
        if (1.0f < alpha) {
            s32 i;

            color = vars->color.c.streak & 0xFF000000;
            for (i = 0; i < 3; i++) {
                s32 c = (s32)(vars->color.c.streak & (0xFF << (i * 8))) >> (i * 8);

                c = (s32)((f32)c * alpha);
                if (c >= 0x100) {
                    c = 0xFF;
                }
                color |= c << (i * 8);
            }
        } else {
            color = color_mix(vars->color.c.streak & 0xFF000000, vars->color.c.streak, alpha);
        }
        set_colors(color);
        gs_set_texture(&quad_corners, 0x3F);
        set_streak_texture(vars->flip);
        move_ahead(&end, &moby->pos, &moby->basis[0], vu0_float_x(len));
        streak(&moby->pos, &end, width, depth);
    }
    if (vars->trail) {
        vu0_q m[4];
        f32 fade, fade2;

        fade = lerp_float(1.0f, D_00221578, life_fraction);
        fade2 = lerp_float(1.0f, D_0022157C, life_fraction);
        {
            if (vars->trail_joint >= 0) {
                vu0_q pm[4];

                moby_joint_world_matrix(moby->parent, vars->trail_joint, pm);
                put_at(&m[3], &vars->trail_offset, pm);
                if (vars->trail_orient) {
                    vu0_q dir;

                    put_at(&dir, &vars->trail_dir, pm);

                    ORIENT(m, moby->parent, dir);
                } else {
                    copy_matrix(m, pm);
                }
            } else {
                copy_basis(m, moby->basis);
                vu0_store_axis(&m[3]);
                m[3] = vars->trail_offset;
            }
        }
        {
            f32 s = 0.0f;
            s32 i = 0;

            while (s < life_fraction && s + vars->trail_time < 1.0f) {
                f32 age;
                s32 n;

                if (s + vars->trail_time < life_fraction) {
                    s += vars->trail_step;
                    i++;
                    continue;
                }
                age = (life_fraction - s) / vars->trail_time;
                n = 0;
                while (flash_draw_age_keys[n + 1].time < age) {
                    n++;
                }
                key = &flash_draw_age_keys[n];
                next_key = &flash_draw_age_keys[n + 1];
                key_fraction = (age - key->time) / (next_key->time - key->time);
                size = mix(key->size, next_key->size, key_fraction);
                width = D_00221580 * vars->trail_size * size * fade2;
                len = D_00221584 * vars->trail_size * fade2;
                depth = D_00221588 * vars->trail_size * fade2;
                alpha = mix(key->alpha, next_key->alpha, key_fraction);
                color = color_mix(vars->trail_color & 0xFF000000, vars->trail_color, alpha * fade);
                set_colors(color);
                gs_set_texture(&quad_corners, 0x41);
                copy_aligned(quad_uvs, entry(strip_texcoord_sets, 3), 0x20);
                move_ahead(&end, &m[3], &m[0], vu0_float_x(len));
                billboard(&end, vars->trail_angle, width, width, depth);
                {
                    w1 = width * (noise(seed++) * 0.45f + 0.5f);
                    w2 = width * (noise(seed++) * 0.45f + 0.5f);
                    a = noise(seed++) * 3.14159274f;
                    billboard(&end, a, w1, w2, depth);
                }
                {
                    len = flash_streak_length_scale * vars->trail_length * mix(key->streak_len, next_key->streak_len, key_fraction) * fade2;
                    width = flash_streak_width_scale * vars->trail_size * mix(key->streak_width, next_key->streak_width, key_fraction) * fade2;
                    depth = D_00221594 * vars->trail_size * fade2;
                    alpha = mix(key->streak_alpha, next_key->streak_alpha, key_fraction);
                    color = color_mix(vars->trail_streak_color & 0xFF000000, vars->trail_streak_color, alpha * fade);
                    set_colors(color);
                    gs_set_texture(&quad_corners, 0x3F);
                    set_streak_texture(i & 1);
                    move_ahead(&end, &m[3], &m[0], vu0_float_x(len));
                    { vu0_q *from = &m[3]; streak(from, &end, width, depth); }
                }
                s += vars->trail_step;
                i++;
            }
        }
    }
}
