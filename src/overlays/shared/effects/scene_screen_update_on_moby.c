/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q offset;
    vu0_q position;
    f32 angle[4];
    vu0_q color;
    f32 scale;
    f32 size;
    s16 start;
    s16 end;
    s16 fade_in;
    s16 fade_out;
    s32 moby;
    s32 parts[4];
} Screen;

typedef struct {
    s32 start;
    s32 end;
    u8 pad08[0x14 - 8];
    s32 transparent;
} Picture;

typedef struct {
    vu0_q position;
    vu0_q color;
    vu0_q *corners;
    f32 f24;
    f32 f28;
    s32 f2C;
    u8 pad30[8];
    f32 fade;
    void *parts[4];
} SceneScreenState;

typedef struct {
    u8 pad000[0x74];
    s32 time;
    u8 pad078[0x98 - 0x78];
    SceneScreenState *effect;
    u8 pad09C[0x1F0 - 0x9C];
    void *mobys[1];
} Scene;

typedef struct {
    u8 pad00[0x11];
    u8 f11;
    u8 pad12[2];
    f32 f14;
} DrawState;

extern void callback_list_append(void *, void (*)(void), s32);
extern void scene_screen_set_picture(vu0_q *, Picture *, s32);
extern void scene_screen_set_noise(vu0_q *, s32);
extern void scene_screen_draw(void);
extern void scene_screen_draw_noise(void);
extern void scene_screen_get_joint_matrix(vu0_q *, void *, s32);
extern vu0_q scene_screen_default_corner_vectors[4];
extern vu0_q scene_screen_moby_corner_offsets[4];
s32 scene_screen_drawn_time = -1;
vu0_q *scene_screen_default_corners = scene_screen_default_corner_vectors;
vu0_q *scene_screen_corner_offsets = scene_screen_moby_corner_offsets;
extern u8 early_draw_callbacks;
extern DrawState D_0022C690[];
extern Scene scripted_scene[];
extern SceneScreenState scene_screen[];

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

static __inline__ vu0_q set_yz(vu0_q v, vu0_q yz) {
    __asm__("vmove.yz %0, %1" : "+j"(v) : "j"(yz));
    return v;
}

static __inline__ void mul_xyz(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q v = *a;
    vu0_q scale = *b;

    __asm__("vmul.xyz %0, %0, %1" : "+j"(v) : "j"(scale));
    *out = v;
}

static __inline__ vu0_q unit_w(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "=j"(v) : "0"(v));
    return v;
}

static __inline__ void turn_offset(vu0_q *out, vu0_q v, const vu0_q *m) {
    *out = vu0_turn(v, m);
}

static __inline__ void turn_corner(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q turned[1];

    turned[0] = vu0_turn4(v, m);
    *out = turned[0];
}

static __inline__ void set_scaled(vu0_q *out, const vu0_q *in, f32 k) {
    *out = unit_w(vu0_scale_xyz(*in, vu0_float_x(k)));
}

static __inline__ void set_direction(vu0_q *out, vu0_q v) {
    vu0_q *unit = out;

    *unit = v;
    vu0_normalize(unit);
}

static __inline__ f32 lower(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 higher(f32 a, f32 b) {
    return a < b ? b : a;
}

static __inline__ vu0_q zero_ends(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Sets up the screen effect of a scene for this frame while the scene is inside the time of the screen: fades its size,
 * puts its four corners on a moby and asks for the picture and the noise to be drawn. Also points the scene at the
 * effect and its four extra mobys, or clears that pointer. */
void scene_screen_update_on_moby(Screen *screen, Picture *picture, s32 noise, s32 show_noise, void *moby, s32 extra_value, s32 slot) {
    s32 active = 1;
    s32 i;

    if (scripted_scene[0].time >= screen->start && scripted_scene[0].time <= screen->end) {
        vu0_q basis[3];
        vu0_q size, xy;
        f32 factor;
        s32 first;

        xy = vu0_pair_const_q(0, 0x3F800000);
        size = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0));
        if (scripted_scene[0].time < screen->start + screen->fade_in) {
            f32 fade;
            f32 limit = 0.4f;

            scene_screen[0].fade = fade = higher(lower((f32)(scripted_scene[0].time - screen->start) / (f32)screen->fade_in, 1.0f), 0.001f);
            if (fade < limit) {
                fade = 1.0f - fade / limit;
                fade = 1.0f - fade * fade * fade;
                size = set_yz(size, zero_ends(vu0_zero_and_y(fade), vu0_z_and_zero(fade)));
            }
        } else if (screen->end - screen->fade_out < scripted_scene[0].time) {
            f32 fade, part;

            scene_screen[0].fade = fade = higher(lower((f32)(screen->end - screen->fade_out - scripted_scene[0].time) / (f32)screen->fade_out, -0.001f), -1.0f);
            part = fade * fade * fade + 1.0f;
            size = vu0_set_y(size, vu0_float_x(part));
            part = fade + 1.0f;
            part *= part;
            size = vu0_set_z(size, vu0_float_x(part));
        } else {
            scene_screen[0].fade = 0.0f;
        }
        if (scene_screen[0].corners == 0) {
            scene_screen[0].corners = scene_screen_default_corners;
        }
        euler_basis(basis, screen->angle);
        for (i = 0; i < 4; i++) {
            f32 y = screen->size;
            f32 z;
            vu0_q corner, half;

            if (i < 2) {
                y = -y;
            }
            z = i & 1 ? 1.0f : -1.0f;
            half = vu0_zero_and_y(y);
            corner = vu0_join(half, vu0_z_and_zero(z));
            if (i == 0) {
                vu0_q unit;

                set_direction(&unit, corner);
                factor = 1.0f / fabs_asm(vu0_lane_z(unit));
            }
            mul_xyz(&corner, &corner, &size);
            corner = vu0_add_xyz(corner, screen->offset);
            turn_offset(&scene_screen_corner_offsets[i], corner, basis);
        }
        scene_screen[0].f28 = 1.0f / screen->size;
        scene_screen[0].f24 = D_0022C690[0].f14;
        scene_screen[0].position = screen->position;
        scene_screen[0].color = screen->color;
        if (moby == 0) {
            moby = scripted_scene[0].mobys[screen->moby];
        }
        {
            vu0_q place[4];

            first = slot * 4;
            scene_screen_get_joint_matrix(place, moby, 0);
            for (i = 0; i < 4; i++) {
                vu0_q corner;

                set_scaled(&corner, &scene_screen_corner_offsets[i], screen->scale * factor);
                turn_corner(&scene_screen[0].corners[slot * 4 + i], corner, place);
            }
        }
        if (picture != 0 && picture->start <= scripted_scene[0].time && scripted_scene[0].time <= picture->end) {
            scene_screen_set_picture(&scene_screen[0].corners[first], picture, 0);
            if (scene_screen_drawn_time != scripted_scene[0].time) {
                scene_screen_drawn_time = scripted_scene[0].time;
                callback_list_append(&early_draw_callbacks, scene_screen_draw, 0);
            }
            if (picture->transparent == 0) {
                active = 0;
            }
        }
        if (noise != 0 && show_noise != 0) {
            scene_screen_set_noise(scene_screen[0].corners, noise);
            callback_list_append(&early_draw_callbacks, scene_screen_draw_noise, 0);
            if (D_0022C690[0].f11 != 0) {
                active = 0;
            }
        }
    } else {
        active = 0;
    }
    if (active != 0 && screen->parts[0] >= 0) {
        scripted_scene[0].effect = scene_screen;
        for (i = 0; i < 4; i++) {
            if (screen->parts[i] >= 0) {
                scripted_scene[0].effect->parts[i] = scripted_scene[0].mobys[screen->parts[i]];
            } else {
                scripted_scene[0].effect->parts[i] = 0;
            }
        }
        scripted_scene[0].effect->f2C = extra_value;
    } else {
        scripted_scene[0].effect = 0;
    }
}
