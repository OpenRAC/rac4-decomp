/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* A matrix. */
typedef struct {
    vu0_q r[4];
} Mat;

/* A moby: its place, its alpha, the number of its texture set, its parameter and its matrix. */
typedef struct Part {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0xE];
    s16 f32_;
    u8 pad34[0x2C];
    s32 f60;
    u8 pad64[0x5C];
    Mat basis;
} Moby;

/* Two parts that the hero carries, left and right. */
typedef struct {
    Moby *a;
    Moby *b;
    u8 pad8[0x48];
} Pair;

struct Hero;

/* What a hero can do; f4C says which player owns it. */
typedef struct {
    u8 pad0[0x4C];
    s32 (*get_view_index)(struct Hero *);
} Methods;

/* A clock in frames. */
typedef struct {
    s16 frames;
} Clock;

/* A hero, with its timers, its parts, its state and its owner. */
typedef struct Hero {
    u8 pad0[0x14];
    Methods *methods;
    u8 pad18[0x88];
    vu0_q position;
    u8 padB0[0x40];
    vu0_q fF0;
    u8 pad100[0x50];
    vu0_q f150;
    u8 pad160[0x252];
    s16 respawn_timer;
    u8 pad3B4[0x26];
    s16 hit_pause_timer;
    u8 pad3DC[0x2C];
    Clock f408;
    s16 damage_boost_timer;
    s32 glow_effect_frame;
    u8 pad410[0x1824];
    s32 teleport_pending;
    u8 pad1C38[0x6B8];
    Pair f22F0[6];
    u8 pad24D0[0x10];
    u8 effect_square_positions[0x80];
    u8 effect_square_colors[0x20];
    u8 effect_square_sizes[0x20];
    u8 effect_square_depths[0x20];
    s16 effect_square_count;
    u8 pad25C2[0xA];
    s32 state;
    u8 pad25D0[0x9D];
    u8 is_local;
    u8 pad266E[0x7B2];
    f32 health;
    u8 pad2E24[0xB2];
    u8 f2ED6;
    u8 pad2ED7[0x19];
    Moby *moby;
    s32 vehicle;
    u8 pad2EF8[0x18];
    s32 player_index;
    s32 team;
    u8 pad2F18[0xC];
    f32 max_health;
    u8 pad2F28[0x88];
    f32 damage_multiplier;
    s32 f2FB4;
} Hero;

/* The settings of the game mode: the aiming cone, and whether it fades with the hero. */
typedef struct {
    u8 pad0[0x32];
    s8 f32_;
    u8 pad33;
    s8 f34;
} Mode;

/* The model of the scan shell; f8 is its colour. */
typedef struct {
    u8 pad0[8];
    s32 f8;
} Shell;

/* The numbers of the particle textures. */
typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Textures;

/* The view of each player. */
typedef struct {
    u8 pad0[0xA8];
    u8 camera_mode[4];
} GameSettings;

/* A line between two points; w of the first is its radius, w of the second is 0 for a point. */
typedef struct {
    vu0_q a;
    vu0_q b;
} Segment;

extern vu0_q hero_engine_flame_center_offset[];
extern vu0_q hero_engine_flame_offset_table[];

/* The flames' places and joints, the point that is tested for the view, and the size of the rings. */
vu0_q *hero_engine_flame_offsets = hero_engine_flame_offset_table;
s32 hero_engine_flame_joints[2] = {15, 16};
vu0_q *hero_engine_flame_center_offset_ptr = hero_engine_flame_center_offset;
f32 hero_teleport_ring_size[1] = {13.0f};

/* The player, the time in frames, the game mode and its flags. */
extern s32 current_view;
extern s32 game_frame_count;
extern Mode *match_rules;
extern s32 is_multiplayer;
extern s32 is_offline_arena_level;
extern GameSettings game_settings;
extern s32 screen_info[];
extern s32 quad_draw_context_full;
extern struct {
    s32 *colors;
    void *texcoords;
} D_00222254;
extern s32 D_00222260;
extern s32 D_00222268;
extern vu0_q camera_position_l00_menu[];
extern Textures particle_texture_table;
extern vu0_q facing_square_corners[];
extern u8 quad_texcoord_sets[];
extern Shell D_004CEC40;

extern Hero *moby_get_guber(Moby *);
extern s32 func_00525190(Hero *);
extern void moby_get_aim_point(Moby *, vu0_q *, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 lerp_float(f32, f32, f32);
extern s32 color_mix(s32, s32, f32);
extern s32 lerp_int(s32, s32, f32);
extern void tube_draw(void *, void *, s32, s32, s32, s32, f32);
extern void moby_emit_drifting_volume_particles(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern void moby_emit_burn_effects(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern void gs_set_register_cached(void *, s32, s64, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);
extern void round_shell_draw(void *, void *, void *, s32, f32);
extern s32 moby_collect_volumes(Moby *, void *);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q vector_random_in_box(f32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void draw_camera_facing_squares(s32, void *, void *, void *, void *);
extern f32 math_sin(f32);
extern void screen_fill_color(s32, s32, s32, s32);

/* A point between two others. */
static __inline__ void vec_lerp(vu0_q *out, vu0_q a, vu0_q b, f32 t) {
    vu0_q *o = out;
    *o = vu0_lerp_xyz(a, b, vu0_float_x(t));
}

/* The dot product of two directions. */
static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q products = vu0_mul(a, b);
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(products, vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Two pairs of words as a quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Three axes with the first along a direction; the second is square to it and to another one. */
static __inline__ void axes_from(vu0_q *axes, vu0_q front, vu0_q up) {
    s32 acc;

    axes[0] = front;
    axes[1] = vu0_cross_acc(front, up, front, acc);
    axes[2] = vu0_cross_acc(axes[1], front, axes[1], acc);
}

/* The first three rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
}

/* A corner of the square, turned and moved by a matrix. */
static __inline__ void put_corner(vu0_q *out, s32 i, vu0_q *point, const vu0_q *matrix) {
    *point = vu0_turn4(facing_square_corners[i], matrix);
    out[i] = *point;
}

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    D_00222254.colors[0] = color;
    D_00222254.colors[1] = color;
    D_00222254.colors[2] = color;
    D_00222254.colors[3] = color;
}

/* v turned by a unit quaternion. */
#define TURN(v, quat, acc) vu0_spin_acc(v, vu0_scale(quat, vu0_root2_x()), acc)

/* Sets the height of a vector. */
static __inline__ void set_height(vu0_q *v, vu0_q z) {
    *v = vu0_set_z(*v, z);
}

/* A size as the x of a quadword. */
static __inline__ void set_scale(vu0_q *scale, f32 size) {
    *scale = vu0_float_x(size);
}

/* The turn by an angle about a direction. */
static __inline__ void set_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    *quat = vu0_axis_quat(axis, angle);
}

/* The sideways axis of a square. */
static __inline__ void get_side(vu0_q *side, const vu0_q *matrix) {
    *side = matrix[1];
}

/* Fades the engine and the parts of the hero's ship a little. */
static __inline__ void fade_parts(Hero *hero) {
    s32 i;

    hero->moby->opacity -= 8;
    for (i = 0; i < 6; i++) {
        if ((hero->f22F0 + i)->a != 0) {
            (hero->f22F0 + i)->a->opacity -= 8;
        }
        if ((hero->f22F0 + i)->b != 0) {
            (hero->f22F0 + i)->b->opacity -= 8;
        }
    }
}

/* Makes the hero and the parts it carries whole again. */
static __inline__ void show_parts(Hero *hero) {
    s32 i;

    hero->moby->opacity = 0x80;
    for (i = 0; i < 6; i++) {
        if ((hero->f22F0 + i)->a != 0) {
            (hero->f22F0 + i)->a->opacity = 0x80;
        }
        if ((hero->f22F0 + i)->b != 0) {
            (hero->f22F0 + i)->b->opacity = 0x80;
        }
    }
}

/* Draws a square of a size around a place, facing along a direction. */
static __inline__ void draw_quad(const vu0_q *place, const vu0_q *normal, const vu0_q *facing, f32 size) {
    vu0_q up[1];
    vu0_q matrix[4];
    vu0_q front, scale;
    s32 i;

    up[0] = vu0_rotated_axis();
    front = *normal;
    if (fabs_asm(vu0_lane_z(front)) < 0.9f) {
        axes_from(matrix, *facing, up[0]);
    } else {
        axes_from(matrix, front, join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0)));
    }
    set_scale(&scale, size);
    matrix[1] = vu0_scale_xyz(matrix[1], scale);
    matrix[2] = vu0_scale_xyz(matrix[2], scale);
    matrix[3] = vu0_set_w(*place, vu0_w_const(0x3F80));
    for (i = 0; i < 4; i++) {
        put_corner((vu0_q *)quad_draw_context_full, i, up, matrix);
    }
    draw_buffers_submit_quad(&quad_draw_context_full, 1);
}

/* The same square, turned about the direction. */
static __inline__ void draw_quad_turned(const vu0_q *place, const vu0_q *normal, const vu0_q *facing, f32 size, f32 angle) {
    vu0_q up[1];
    vu0_q matrix[4];
    vu0_q front, quat, scale, side, x, y, z;
    s32 i, acc;

    up[0] = vu0_rotated_axis();
    front = *normal;
    set_quat(&quat, front, angle);
    if (fabs_asm(vu0_lane_z(front)) < 0.9f) {
        axes_from(matrix, *facing, up[0]);
    } else {
        axes_from(matrix, front, join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0)));
    }
    get_side(&side, matrix);
    set_scale(&scale, size);
    matrix[1] = vu0_scale_xyz(side, scale);
    matrix[2] = vu0_scale_xyz(matrix[2], scale);
    x = matrix[0];
    x = TURN(x, quat, acc);
    y = matrix[1];
    y = TURN(y, quat, acc);
    z = matrix[2];
    z = TURN(z, quat, acc);
    matrix[3] = vu0_set_w(*place, vu0_w_const(0x3F80));
    set_rows(matrix, x, y, z);
    for (i = 0; i < 4; i++) {
        put_corner((vu0_q *)quad_draw_context_full, i, up, matrix);
    }
    draw_buffers_submit_quad(&quad_draw_context_full, 1);
}

/* Draws a square of a size around a place, facing along a direction. */
static __inline__ void draw_quad_kept(const vu0_q *place, const vu0_q *normal, const vu0_q *facing, f32 size) {
    vu0_q up[1];
    vu0_q matrix[4];
    vu0_q front, scale;
    s32 i;

    up[0] = vu0_rotated_axis();
    front = *normal;
    if (fabs_asm(vec_z(front)) < 0.9f) {
        axes_from(matrix, *facing, up[0]);
    } else {
        axes_from(matrix, front, join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0)));
    }
    set_scale(&scale, size);
    matrix[1] = vu0_scale_xyz(matrix[1], scale);
    matrix[2] = vu0_scale_xyz(matrix[2], scale);
    matrix[3] = vu0_set_w(*place, vu0_w_const(0x3F80));
    for (i = 0; i < 4; i++) {
        put_corner((vu0_q *)quad_draw_context_full, i, up, matrix);
    }
    draw_buffers_submit_quad(&quad_draw_context_full, 1);
}

/* The same square, turned about the direction. */
static __inline__ void draw_quad_kept_turned(const vu0_q *place, const vu0_q *normal, const vu0_q *facing, f32 size, f32 angle) {
    vu0_q up[1];
    vu0_q matrix[4];
    vu0_q front, quat, scale, side, x, y, z;
    s32 i, acc;

    up[0] = vu0_rotated_axis();
    front = *normal;
    set_quat(&quat, front, angle);
    if (fabs_asm(vec_z(front)) < 0.9f) {
        axes_from(matrix, *facing, up[0]);
    } else {
        axes_from(matrix, front, join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0)));
    }
    get_side(&side, matrix);
    set_scale(&scale, size);
    matrix[1] = vu0_scale_xyz(side, scale);
    matrix[2] = vu0_scale_xyz(matrix[2], scale);
    x = matrix[0];
    x = TURN(x, quat, acc);
    y = matrix[1];
    y = TURN(y, quat, acc);
    z = matrix[2];
    z = TURN(z, quat, acc);
    matrix[3] = vu0_set_w(*place, vu0_w_const(0x3F80));
    set_rows(matrix, x, y, z);
    for (i = 0; i < 4; i++) {
        put_corner((vu0_q *)quad_draw_context_full, i, up, matrix);
    }
    draw_buffers_submit_quad(&quad_draw_context_full, 1);
}

/* The part that a value is of another. */
static __inline__ f32 ratio(f32 value, f32 full) {
    return value / full;
}

/* A wave from range down to -range over a period. */
static __inline__ f32 wave(s32 period, f32 half, f32 range) {
    return (half - (f32)(game_frame_count % period)) / half * range;
}

/* The same wave, multiplied before the division. */
static __inline__ f32 wave_scaled(s32 period, f32 half, f32 range) {
    return (half - (f32)(game_frame_count % period)) * range / half;
}

/* A turn between -pi and pi over a period. */
static __inline__ f32 spin_angle(s32 period, f32 half) {
    return (f32)(game_frame_count % period) / half * 3.1415927f - 3.1415927f;
}

/* The four quarters of the screen frame, mirrored. */
static __inline__ void draw_frame(s32 width, s32 height, u64 texture) {
    s32 x = (s32)(width * 0.5f);
    s32 y = (s32)(height * 0.5f);

    gfx_draw_sprite(0, 0, x, y, 0, 0, 0xFF, 0xFF,
                  ((s32)(fabs_asm(wave(120, 60.0f, 0.4f)) * 64.0f) << 24) | 0xFFFFFF, texture);
    gfx_draw_sprite(width, 0, -x, y, 0, 0, 0xFF, 0xFF,
                  ((s32)(fabs_asm(wave(120, 60.0f, 0.4f)) * 64.0f) << 24) | 0xFFFFFF, texture);
    gfx_draw_sprite(0, height, x, -y, 0, 0, 0xFF, 0xFF,
                  ((s32)(fabs_asm(wave(120, 60.0f, 0.4f)) * 64.0f) << 24) | 0xFFFFFF, texture);
    gfx_draw_sprite(width, height, -x, -y, 0, 0, 0xFF, 0xFF,
                  ((s32)(fabs_asm(wave(120, 60.0f, 0.4f)) * 64.0f) << 24) | 0xFFFFFF, texture);
}

/* Starts one spark at a point. */
static __inline__ u8 *spark(vu0_q *point, vu0_q *speed, s32 life, f32 size, s32 spin, s32 alpha, f32 reach, s32 glow) {
    return particle_type_61_spawn(point, speed, life, 0x204080, spin, alpha, alpha, size * 210000.0f, reach,
                             -0.00083333335f, glow);
}

/* Puts a point where another one is; its w becomes 1. */
static __inline__ void set_point(vu0_q *point, vu0_q at) {
    *point = at;
    *point = vu0_set_w_one(*point);
}

/* Three rows of a matrix. */
static __inline__ void copy_xyz(vu0_q *m, const vu0_q *axes) {
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
}

/* Whether somebody plays the hero here. */
static __inline__ s32 owned(const Hero *hero) {
    return hero->is_local;
}

/* FAKEMATCH: the disc saves $s7, which holds the word of the root of 2, with sq. The word is a 32-bit variable, and GCC
 * saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void hero_draw_effects(Moby *p) __attribute__((register_precision(s7, 128)));

/* Draws what surrounds a player's hero: the aiming cone, the screen frame, the scan shell, the two teleport rings with
 * their sparks and the engine flames. */
void hero_draw_effects(Moby *moby) {
    Hero *hero = moby_get_guber(moby);
    vu0_q up;
    vu0_q *lanes, *row;

    if (hero == 0) {
        return;
    }
    /* The aiming cone, or the frame around the screen. */
    if (is_multiplayer == 1 && match_rules->f32_ != 0 && hero->team == 1 && hero->f2ED6 == 0) {
        if ((hero->is_local != 0 && (current_view != hero->methods->get_view_index(hero) || func_00525190(hero) != 2)) || owned(hero) == 0) {
            vu0_q m[4];
            vu0_q pos;
            vu0_q *view;
            vu0_q *r = m;
            vu0_q *k;
            vu0_q *out;
            vu0_q scale;
            f32 charge, f, size, phase;
            s32 color, n;

            charge = hero->health / hero->max_health;
            charge = charge < 1.0f ? charge : 1.0f;
            charge = charge > 0.0f ? charge : 0.0f;
            view = &camera_position_l00_menu[2];
            lanes = moby->basis.r;
            f = fabs_asm(dot_xyz(view[0], lanes[2]));
            moby_get_aim_point(moby, &pos, 0);
            out = &m[2];
            *out = vu0_sub_xyz(pos, view[-2]);
            m[0] = vector_lerp(lanes[2], view[2], f);
            m[1] = vu0_cross_xyz(r[2], m[0], r[2]);
            *out = vu0_resize_copy(r[2], 0.3f);
            if (hero->is_local != 0 && current_view == hero->methods->get_view_index(hero)) {
                vu0_q *k = m;

                row = &m[1];
                *row = vu0_resize_copy(k[1], 0.9f);
                *k = vu0_resize_copy(m[0], lerp_float(1.0f, 0.9f, f));
                color = color_mix(0x404070C0, 0x404040FF, charge);
            } else {
                vu0_q *k = m;

                row = &m[1];
                *row = vu0_resize_copy(k[1], 1.25f);
                *k = vu0_resize_copy(m[0], lerp_float(1.5f, 1.25f, f));
                color = color_mix(0x804070C0, 0xFF4040FF, charge);
            }
            k = m;
            m[3] = vu0_add_xyz(pos, k[2]);
            if (match_rules->f34 != 0) {
                f = ratio(moby->opacity, 102.4f);
                f = f < 1.0f ? f : 1.0f;
                f = f > 0.05f ? f : 0.05f;
                color = color_mix(color & 0xFFFFFF, color, f);
            }
            n = lerp_int(60, 15, charge);
            scale = vu0_const_x(0x3FC00000);
            m[0] = vu0_scale_xyz(m[0], scale);
            m[1] = vu0_scale_xyz(m[1], scale);
            m[2] = vu0_scale_xyz(m[2], scale);
            phase = (f32)(game_frame_count % n) / (f32)n;
            tube_draw(&D_00222268, k, 0x53, color, 4, 0, phase);
            if (hero->glow_effect_frame != game_frame_count) {
                hero->glow_effect_frame = game_frame_count;
                color = color_mix(0xFF608080, 0xFF608080, charge);
                if (match_rules->f34 != 0) {
                    f = ratio(moby->opacity, 96.0f);
                    f = f < 1.0f ? f : 1.0f;
                    f = f > 0.05f ? f : 0.05f;
                    color = color_mix(0, color, f);
                }
                size = lerp_float(0.1f, 0.7f, charge);
                moby_emit_drifting_volume_particles(&D_00222260, moby, hero->f150, 0xFFFF, color, 2, 3, size);
            }
        }
    } else if (hero->damage_boost_timer != 0 && 1.0f < hero->damage_multiplier && hero->vehicle == 0) {
        hero->glow_effect_frame = game_frame_count;
        if (game_settings.camera_mode[hero->player_index] != 2 || hero->is_local == 0 || (is_multiplayer == 0 && is_offline_arena_level == 1)) {
            moby_emit_burn_effects(&D_00222260, moby, vu0_scale_xyz(hero->f150, vu0_const_x(0x3F000000)), 0xFFFF, 0.9f, moby->f60, 0);
        } else if (hero->hit_pause_timer == 0 && hero->is_local != 0 && current_view == hero->methods->get_view_index(hero)) {
            s32 width = screen_info[0];
            s32 height = screen_info[1];

            gs_set_register_cached(&quad_draw_context_full, 0x47, 0x513F1, 0);
            gs_set_register_cached(&quad_draw_context_full, 0x42, 0x800000006ALL, 0);
            draw_frame(width, height, texture_cache_get_tex0(0x42, 1));
            gs_set_register_cached(&quad_draw_context_full, 0x42, 0x8000000054LL, 0);
            gfx_draw_sprite(0, 0, width, height, 10, 8, 0x1EC, 0x1B0,
                          ((s32)(fabs_asm(wave_scaled(120, 60.0f, 0.5f)) * 1794.0f) << 24) | 0x44080,
                          texture_cache_get_tex0(0x10, 1));
        }
    }
    /* The scan shell. */
    if (hero->f408.frames != 0 && hero->f2FB4 == 3 && hero->vehicle == 0) {
        if (game_settings.camera_mode[hero->player_index] != 2 || hero->is_local == 0 || hero->methods->get_view_index(hero) != current_view ||
            (is_multiplayer == 0 && is_offline_arena_level == 1)) {
            vu0_q m[4];
            vu0_q pos;
            vu0_q one;
            f32 f;
            Clock time;

            moby_get_aim_point(moby, &pos, 0);
            one = vu0_const_x(0x3F800000);
            row = moby->basis.r;
            m[2] = vu0_scale_xyz(row[2], one);
            m[0] = vu0_scale_xyz(row[0], one);
            m[1] = vu0_scale_xyz(row[1], one);
            m[3] = pos;
            time = hero->f408;
            if (time.frames < 30.0f) {
                D_004CEC40.f8 = (D_004CEC40.f8 & 0xFFFFFF) + (lerp_int(0, 0xFF, ratio(time.frames, 30.0f)) << 24);
            } else if (time.frames < 255.0f) {
                s32 i = 4;

                /* One at each step of 60, falling to nothing 15 before and after it. */
                f = 1.0f;
                do {
                    s32 start = (s32)(i * 60.0f);
                    s32 now = time.frames;

                    if (now < start + 15.0f && now >= start) {
                        { f32 frames = 15.0f; f = (f32)(now - start) / frames; }
                        break;
                    }
                    if (time.frames < start && time.frames >= start - 15.0f) {
                        f = ratio(time.frames - (start - 15.0f), 15.0f);
                        f = 1.0f - f;
                        break;
                    }
                } while (--i > 0);
                D_004CEC40.f8 = (D_004CEC40.f8 & 0xFFFFFF) + (lerp_int(0x40, 0xFF, f) << 24);
            } else {
                D_004CEC40.f8 = (D_004CEC40.f8 & 0xFFFFFF) + 0xFF000000;
            }
            { f32 frames = 30000.0f; f = (f32)(game_frame_count % 30000) / frames; }
            if (is_multiplayer != 1 || hero->teleport_pending == 0) {
                round_shell_draw(&D_00222268, m, &D_004CEC40, 0xB, f);
            }
        } else if (hero->hit_pause_timer == 0 && hero->is_local != 0 && current_view == hero->methods->get_view_index(hero)) {
            s32 width = screen_info[0];
            s32 height = screen_info[1];
            u64 texture;

            gs_set_register_cached(&quad_draw_context_full, 0x47, 0x513F1, 0);
            gs_set_register_cached(&quad_draw_context_full, 0x42, 0x800000006ALL, 0);
            draw_frame(width, height, texture_cache_get_tex0(0x42, 1));
            gs_set_register_cached(&quad_draw_context_full, 0x42, 0x8000000054LL, 0);
            texture = texture_cache_get_tex0(0x10, 1);
            gfx_draw_sprite(0, 0, width, height, 10, 8, 0x1EC, 0x1B0,
                          ((s32)((wave_scaled(120, 60.0f, 0.5f) + 0.5f) * 112.0f) << 24) | 0x804020,
                          texture);
        }
    }
    /* The first teleport ring and its sparks. */
    if (hero->state == 0x92) {
        s32 count, i, color;
        u32 spr = 0x70000000;
        f32 turned;

        count = moby_collect_volumes(hero->moby, 0);
        if (count != 0) {
            Segment *entry = (Segment *)spr;

            for (i = 0; i < count; i++, entry++) {
                vu0_q a = entry->a;
                vu0_q b = entry->b;
                f32 radius = vec_w(a);
                u8 *particle;

                if (vec_w(b) == 0.0f) {
                    vu0_q point;
                    vu0_q speed;
                    s32 spin;
                    f32 size;

                    set_point(&point, a);
                    vector_random_speed(&speed, 0.0f, radius);
                    point = vu0_add_xyz(point, speed);
                    spin = rand_range_signed(2.0f, 5.0f);
                    size = rand_range(0.8f, 1.3f) * radius;
                    vector_random_speed(&speed, 0.0f, radius * 0.4f);
                    particle_type_61_spawn(&point, &speed, rand_int(10, 15), 0x204080, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f,
                                      -0.00083333335f, 1);
                    spin = -(spin * 2);
                    particle = spark(&point, &speed, rand_int(10, 15), size * 6.0f, spin, 0x30, 4200.0f, 0);
                } else {
                    vu0_q point;
                    vu0_q speed;
                    s32 spin;
                    f32 size;
                    f32 reach;

                    vec_lerp(&point, vu0_set_w_one(a), vu0_set_w_one(b), rand_range(0.0f, 1.0f));
                    reach = radius * 0.4f;
                    {
                        vu0_q step = vector_random_in_box(reach);

                        point = vu0_add_xyz(point, step);
                    }
                    spin = rand_range_signed(2.0f, 5.0f);
                    size = rand_range(0.8f, 1.3f) * radius;
                    vector_random_speed(&speed, 0.0f, reach);
                    particle_type_61_spawn(&point, &speed, rand_int(10, 15), 0x204080, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f,
                                      -0.00083333335f, 1);
                    spin = -(spin * 2);
                    particle = spark(&point, &speed, rand_int(10, 15), size * 6.0f, spin, 0x30, 4200.0f, 0);
                }
                if (particle != 0) {
                    particle[2] = particle_texture_table.fD4[0];
                }
            }
        }
        if (hero->respawn_timer >= 0x23) {
            hero_teleport_ring_size[0] = 13.0f;
        }
        {
        vu0_q axis, facing;
        vu0_q pos;

        up = vu0_rotated_axis();
        {
            vu0_q kept[1];

            kept[0] = up;
        }
        axis = up;
        facing = up;
        /* The slot of this constant on the stack follows its source line (gcse orders its table by it): the call has to
         * stay within lines 704 to 825 of the file. */
        set_height(&up, vu0_const_x(0x3DCCCCCD));
        pos = vu0_add_xyz(hero->fF0, up);
        gs_set_texture(&quad_draw_context_full, 0x55);
        gs_set_blend_mode(&quad_draw_context_full, 0, 4, 1);
        color = ((hero->respawn_timer * 3) << 24) | 0x1040FF;
        set_colors(color);
        copy_aligned(D_00222254.texcoords, entry(quad_texcoord_sets, 3), 0x20);
        draw_quad(&pos, &axis, &facing, hero_teleport_ring_size[0]);
        turned = spin_angle(240, 120.0f) * 0.5f;
        draw_quad_turned(&pos, &axis, &facing, hero_teleport_ring_size[0], turned);
        {
            struct {
                f32 angle;
            } spin;

            spin.angle = spin_angle(240, 120.0f);
            turned = -spin.angle * 0.5f;
        }
        draw_quad_turned(&pos, &axis, &facing, hero_teleport_ring_size[0], turned);
        }
        hero_teleport_ring_size[0] *= 0.905f;
        if (hero->moby->opacity != 0) {
            fade_parts(hero);
        }
    }
    /* The second teleport ring and its sparks. */
    if (hero->state == 0x93) {
        s32 count, i, color;
        u32 spr = 0x70000000;
        f32 turned;

        show_parts(hero);
        {
        vu0_q axis, facing;
        vu0_q pos;

        up = vu0_rotated_axis();
        axis = up;
        facing = up;
        {
            vu0_q kept[1];

            kept[0] = up;
        }
        set_height(&up, vu0_const_x(0x3F000000));
        pos = vu0_add_xyz(hero->position, up);
        gs_set_texture(&quad_draw_context_full, 0x55);
        gs_set_blend_mode(&quad_draw_context_full, 1, 4, 1);
        color = ((hero->respawn_timer * 12) << 24) | 0x1040FF;
        set_colors(color);
        copy_aligned(D_00222254.texcoords, entry(quad_texcoord_sets, 3), 0x20);
        draw_quad_kept(&pos, &axis, &facing, hero_teleport_ring_size[0]);
        turned = spin_angle(240, 120.0f) * 0.5f;
        draw_quad_kept_turned(&pos, &axis, &facing, hero_teleport_ring_size[0], turned);
        {
            struct {
                f32 angle;
            } spin;

            spin.angle = spin_angle(240, 120.0f);
            turned = -spin.angle * 0.5f;
        }
        draw_quad_kept_turned(&pos, &axis, &facing, hero_teleport_ring_size[0], turned);
        }
        hero_teleport_ring_size[0] *= 1.1f;
        count = moby_collect_volumes(hero->moby, 0);
        if (count != 0) {
            Segment *entry = (Segment *)spr;

            for (i = 0; i < count; i++, entry++) {
                vu0_q a = entry->a;
                vu0_q b = entry->b;
                f32 radius = vec_w(a);
                u8 *particle;

                if (vec_w(b) == 0.0f) {
                    vu0_q point;
                    vu0_q speed;
                    s32 spin;
                    f32 size;

                    set_point(&point, a);
                    vector_random_speed(&speed, 0.0f, radius);
                    point = vu0_add_xyz(point, speed);
                    spin = rand_range_signed(2.0f, 5.0f);
                    size = rand_range(0.8f, 1.3f) * radius;
                    speed = vu0_sub_xyz(hero->fF0, point);
                    vector_random_speed(&speed, 0.0f, radius * 0.4f);
                    particle_type_61_spawn(&point, &speed, rand_int(10, 15), 0x204080, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f,
                                      -0.00083333335f, 1);
                    spin = -(spin * 2);
                    particle = spark(&point, &speed, rand_int(10, 15), size * 6.0f, spin, 0x30, 4200.0f, 0);
                } else {
                    vu0_q point;
                    vu0_q speed;
                    s32 spin;
                    f32 size;
                    f32 reach;

                    vec_lerp(&point, vu0_set_w_one(a), vu0_set_w_one(b), rand_range(0.0f, 1.0f));
                    reach = radius * 0.4f;
                    {
                        vu0_q step = vector_random_in_box(reach);

                        point = vu0_add_xyz(point, step);
                    }
                    spin = rand_range_signed(2.0f, 5.0f);
                    size = rand_range(0.8f, 1.3f) * radius;
                    speed = vu0_sub_xyz(hero->fF0, point);
                    vector_random_speed(&speed, 0.0f, reach);
                    particle_type_61_spawn(&point, &speed, rand_int(10, 15), 0x204080, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f,
                                      -0.00083333335f, 1);
                    spin = -(spin * 2);
                    particle = spark(&point, &speed, rand_int(10, 15), size * 6.0f, spin, 0x30, 4200.0f, 0);
                }
                if (particle != 0) {
                    particle[2] = particle_texture_table.fD4[0];
                }
            }
        }
        if (hero->respawn_timer <= 0) {
            hero_teleport_ring_size[0] = 13.0f;
        }
    }
    /* The engine flames. */
    if (hero->state == 0x7D) {
        vu0_q center;

        center = vu0_turn_point(hero_engine_flame_center_offset_ptr[0], moby->basis.r, moby->position);
        if (effect_sphere_is_visible(&D_00222268, &center, moby->f32_, 5.0f) != -1) {
            vu0_q m[4];
            vu0_q q[4];
            vu0_q *rows = m;
            f32 scroll, side_mul, len_mul, alpha_mul;
            s32 i, j;

            {
                f32 frames = 6.0f;

                /* FAKEMATCH: the disc sets i = 0 before it copies the 0.5f that is hoisted out of the loops, so its first
                 * scheduling pass had one more instruction in front of them, which left no code. The empty asm is that
                 * instruction: a copy of the 6.0f that combine would fold into its load. */
                __asm__("" : "=f"(frames) : "0"(frames));
                scroll = (f32)(game_frame_count % 6) / frames;
            }
            side_mul = lerp_float(0.75f, 1.0f, 1.0f);
            len_mul = lerp_float(0.0f, 1.0f, 1.0f);
            alpha_mul = lerp_float(0.5f, 1.0f, 1.0f);
            copy_xyz(rows, moby->basis.r);
            vu0_store_axis3(rows);
            lanes = m;
            for (i = 0; i < 2; i++) {
                s32 odd = i & 1;

                moby_joint_world_position(moby, hero_engine_flame_joints[i], &m[3]);
                m[3] = vu0_add_xyz(m[3], vu0_turn(hero_engine_flame_offsets[i], moby->basis.r));
                for (j = 0; j < 4; j++) {
                    f32 age, length, side;
                    s32 color, alpha, lo;

                    { f32 step = (f32)((game_frame_count + j * 5) % 20), frames = 20.0f; age = step / frames; }
                    if ((u8)odd) {
                        age += 0.5f;
                        if (1.0f < age) {
                            age -= 1.0f;
                        }
                    }
                    age *= age;
                    side = (age * -0.2f + 0.25f) * side_mul;
                    { f32 burnt = age * 2.5f; length = burnt * len_mul + 0.5f; }
                    color = color_mix(0xA0305070, 0x904080FF, age);
                    lo = color & 0xFFFFFF;
                    alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul);
                    color = lo | (alpha << 24);
                    {
                        vu0_q s = vu0_float_x(side);


                        rows = q;
                        q[0] = vu0_scale_xyz(lanes[2], s);
                        q[1] = vu0_scale_xyz(lanes[1], s);
                        q[2] = vu0_scale_xyz(m[0], vu0_float_x(length));
                        q[3] = vu0_sub_xyz(lanes[3], q[2]);
                    }
                    tube_draw(&D_00222268, rows, 0x15, color, 5, 1, scroll + age + (f32)odd * 0.5f);
                }
            }
        }
    }
    if (hero->is_local != 0) {
        if (hero->effect_square_count != 0) {
            draw_camera_facing_squares(hero->effect_square_count, hero->effect_square_positions, hero->effect_square_colors, hero->effect_square_sizes, hero->effect_square_depths);
        }
        if (hero->methods->get_view_index(hero) == current_view && hero->hit_pause_timer != 0) {
            f32 frames = 18.0f; s32 shade = (s32)((math_sin(hero->hit_pause_timer * 3.1415927f / frames) * 0.5f + 0.5f) * 80.0f);

            gs_set_register_cached(&quad_draw_context_full, 0x47, 0x3360B, 0);
            gs_set_register_cached(&quad_draw_context_full, 0x42, 0x8000000044LL, 0);
            screen_fill_color(0xAA, 0, 0, shade);
            gs_set_register_cached(&quad_draw_context_full, 0x47, 0x5360B, 0);
        }
    }
}
