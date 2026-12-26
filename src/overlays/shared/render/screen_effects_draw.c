/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef union {
    s32 w;
    u8 c[4];
} Col;

typedef struct {
    f32 x, y;
} Vec2;

typedef struct {
    u32 x, y;
} Pair;

typedef struct {
    Pair p[4];
} Rect;

typedef union {
    u16 h;
    u8 b[2];
} Pair16;

typedef struct {
    u8 pad0[0x54];
    u8 tint_red;
    u8 tint_green;
    u8 tint_blue;
    u8 tint_alpha;
    u8 pad58[0xA];
    s8 f62;
    u8 pad63[5];
    Pair16 layer_textures;
    u8 pad6A[0x22];
    u8 f8C;
    u8 pad8D;
    u8 f8E;
    u8 pad8F[0x71];
    s16 f100;
    u8 pad102[6];
    u32 f108;
    u8 pad10C[0x14];
    s32 f120;
} ScreenLayerSettings;

typedef struct {
    u8 pad0[0x3EF0];
    vu0_q f3EF0;
    vu0_q f3F00;
    u8 pad3F10[8];
    f32 f3F18;
} SnowState;

typedef struct {
    void (*f0)(void);
    s32 (*f4)(void);
    s32 (*f8)(s32);
    f32 (*get_fade)(void);
    void (*f10)(s32);
    s32 pad14;
    s32 (*get_surface_count)(void);
    s32 (*f1C)(void);
    s32 (*f20)(void);
    s32 (*f24)(void);
    s32 (*f28)(s32);
    void (*get_surface_strips)(s32, vu0_q, vu0_q, s32 *, s32 *, s32 *, s32);
    void (*build_surface_vertices)(s32, vu0_q, vu0_q, vu0_q, s32, s32, s32, s32, s32 *, u8 *);
    f32 (*get_surface_alpha)(s32);
    s32 (*f38)(s32);
    s32 (*get_surface_axes)(s32, void *, vu0_q *, vu0_q *, vu0_q *);
    s32 (*f40)(s32, vu0_q *);
    s32 pad44[2];
    void (*f4C)(f32, vu0_q);
} ScreenEffectMethods;

extern ScreenLayerSettings screen_layer_settings[];
ScreenLayerSettings *active_screen_layer_settings = screen_layer_settings;
ScreenLayerSettings *screen_effects_last_settings = 0;
s32 screen_effect_index = 0;
u8 screen_effect_override_active = 0;
u8 D_00220304 = 1;
extern s32 game_state;
extern s32 game_frame_count;
typedef struct {
    u8 f0;
    u8 f1;
} ScreenEffectRequest;
extern ScreenEffectRequest D_0021DE38;
extern s32 screen_blur_list_size;
extern s32 D_0021DED0;
extern s32 screen_layer_step_frame;
typedef struct {
    f32 v;
} Ratio;
extern u8 screen_layers_enabled;
extern u8 screen_layers_were_enabled;
extern Ratio screen_layer_fade;
extern s32 screen_overlay_texture_address;
extern s32 *dma_packet_ptr;
typedef struct {
    u8 *vertices;
    u32 *colors;
    Vec2 *projected[0];
} QuadDrawContext;
extern QuadDrawContext quad_draw_context_full;
extern u8 screen_effects_gs_state_cache[];
extern u8 view_side_planes[];
extern u8 screen_blur_packet_list[];
extern SnowState snow;

extern s32 func_L00_006A9E60(void);
extern s32 func_L00_005A00F8(void);
extern void *class_vtable_get_kind0(s32, s32);
extern void screen_effects_update_enabled(void);
extern void view_side_planes_build(void);
extern void level_render_settings_apply(void);
extern void screen_effects_build_alpha_ramp(void);
extern void screen_blur_build_list(void);
extern void sky_lightning_update(void);
extern void texture_uploads_frame_begin(s32);
extern void dma_close_draw_section(void);
extern void rain_init(void);
extern void gs_state_cache_end(void *);
extern void gs_state_cache_begin(void *);
extern void snow_update_and_draw(void);
extern s32 func_004F86B8(void);
extern void screen_downscale_copy(void);
extern void screen_effect_draw_downscaled(void);
extern void screen_layers_update_wave_motion(void);
extern s32 screen_layer_build(s32, Col *, Rect *, s32);
extern s32 color_mix(s32, s32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void view_project_points(void *, void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void screen_draw_buffer_overlay(s32, s32, s32, u64, s32, s32, u32, s32);
extern void screen_depth_alpha_mask_draw(void);
extern void screen_layers_update_and_draw(void);

#define REC_COLOR(r) (((r)->tint_alpha << 24) | ((r)->tint_blue << 16) | ((r)->tint_green << 8) | (r)->tint_red)

/* The point (0, 0, 0, 1). */
static __inline__ vu0_q unit_w(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0, 0x3F800000);
    return pcpyld_asm(zw, xy);
}

/* A vector with its x and y taken from another. */
static __inline__ vu0_q set_xy(vu0_q q, vu0_q v) {
    __asm__("vmove.xy %0, %1" : "+j"(q) : "j"(v));
    return q;
}

#define make_xy(x, y) pcpyld_asm(vu0_pair_const_q(0, 0), vu0_load_pair(x, y))

/* Spreads a vector's x over a whole vector. */
static __inline__ void splat_x(vu0_q *out, vu0_q v) {
    *out = vu0_float_x(vec_x(v));
}

/* Spreads a vector's y over a whole vector. */
static __inline__ void splat_y(vu0_q *out, vu0_q v) {
    *out = vu0_float_x(vec_y(v));
}

#define edge(from, to)                                                   \
    __extension__({                                                      \
        vu0_q from_ = (from);                                            \
        vu0_q to_ = (to);                                                \
        vu0_sub_xyz(to_, from_);                                         \
    })

/* Stores a two-float point in a vector's x and y. */
static __inline__ void put_xy(vu0_q *v, Vec2 *p) {
    *v = set_xy(*v, make_xy(p->x, p->y));
}

/* Maps a signed selector to an index: v - 1, or the complement of v when negative. */
static __inline__ s32 pick(s32 v) {
    s32 r = v - 1;
    if (v < 0) {
        r = ~v;
    }
    return r;
}

/* Returns bit 7 of the value inverted, as 0 or 1 for a byte. */
static __inline__ u64 flip(u64 a) {
    return (a ^ 0x80) >> 7;
}

/* Stores a vector. */
static __inline__ void put_quad(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Loads a vector. */
static __inline__ vu0_q get_quad(vu0_q *v) {
    return *v;
}

/* Appends a DMA tag that calls the packet at `screen_blur_packet_list`. */
static __inline__ void emit_packet(void) {
    dma_packet_ptr[0] = (screen_blur_list_size >> 4) | 0x30000000;
    dma_packet_ptr[1] = (s32)screen_blur_packet_list;
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = (screen_blur_list_size >> 4) | 0x50000000;
    dma_packet_ptr += 4;
}

/* Reads the extra view's value at +0x3F18. */
static __inline__ f32 view_size(SnowState *view) {
    return view->f3F18;
}

/* Sets the extra view's value at +0x3F18. */
static __inline__ void set_view_size(SnowState *view, f32 size) {
    view->f3F18 = size;
}

/* Sets the w, the alpha, of the extra view's color. */
static __inline__ void set_alpha(f32 alpha) {
    vu0_q *v = &snow.f3F00;
    *v = vu0_set_w(*v, vu0_w_float(alpha));
}

/* Picks the blend mode from the record's blend bytes at +0x8C and +0x8E. */
static __inline__ void set_blend(void) {
    if (active_screen_layer_settings->f8C == 0xFF) {
        if (active_screen_layer_settings->f8E != 0) {
            gs_set_blend_mode(&quad_draw_context_full, 0xB, 1, 1);
        } else {
            gs_set_blend_mode(&quad_draw_context_full, 5, 1, 1);
        }
    } else if (active_screen_layer_settings->f8C != 0) {
        if (active_screen_layer_settings->f8E != 0) {
            gs_set_blend_mode(&quad_draw_context_full, 9, 1, 1);
        } else {
            gs_set_blend_mode(&quad_draw_context_full, 0, 1, 1);
        }
    } else if (active_screen_layer_settings->f8E != 0) {
        gs_set_blend_mode(&quad_draw_context_full, 0xA, 1, 1);
    } else {
        gs_set_blend_mode(&quad_draw_context_full, 2, 1, 1);
    }
}

/* Draws the level's screen effect for the current settings record: updates the lightning, sets
   up the extra view when the record asks for one, tints and textures the surfaces reported by
   the effect object registered as 0x2022 with the drifting background layers, and copies the
   frame where a warp or mask pass needs it. */
void screen_effects_draw(void) {
    Col colors[2];
    Rect rects[2];
    s32 effect_index;
    s32 i;
    s32 j;
    s32 k;

    if (func_L00_006A9E60() == 0 || func_L00_005A00F8() != 0 || game_state == 2) {
        if (D_0021DE38.f1 != 0) {
            screen_effect_override_active = 1;
            screen_effect_index = -D_0021DE38.f1;
        } else if (screen_effect_override_active != 0) {
            if (screen_effect_index < 0) {
                screen_effect_index = 0;
            }
            screen_effect_override_active = 0;
        }
        effect_index = pick(screen_effect_index);
        if ((u32)effect_index < 0x11) {
            ScreenEffectMethods *effect;
            s32 m;
            s32 draw_surfaces;
            s32 has_extra_draw;
            s32 is_active;
            s32 copy_emitted;
            s32 draw_overlay;
            s32 mask_drawn;
            s32 surface_count;
            vu0_q origin;
            vu0_q axisX;
            vu0_q axisY;
            s32 first;
            s32 total;
            s32 step;
            vu0_q tmp;
            s32 vertex_count;

            active_screen_layer_settings = &screen_layer_settings[effect_index];
            effect = class_vtable_get_kind0(0x2022, 0x50);
            if (effect != 0) {
                effect->f0();
                screen_layers_enabled = effect->f4();
                screen_layer_fade.v = effect->get_fade();
                surface_count = effect->get_surface_count();
                has_extra_draw = effect->f1C();
                is_active = effect->f20();
                if (is_active != 0) {
                    if (active_screen_layer_settings->tint_alpha != 0 || active_screen_layer_settings->layer_textures.b[0] != 0) {
                        draw_surfaces = effect->f24();
                    } else {
                        draw_surfaces = 0;
                    }
                } else {
                    draw_surfaces = 0;
                }
                if (screen_layers_were_enabled != screen_layers_enabled) {
                    screen_effects_update_enabled();
                }
                if (draw_surfaces != 0 || (screen_layers_enabled == 0 && is_active != 0)) {
                    view_side_planes_build();
                }
                screen_layers_were_enabled = screen_layers_enabled;
            } else {
                surface_count = 0;
                has_extra_draw = 0;
                is_active = 0;
                screen_layer_fade.v = 1.0f;
                screen_layers_enabled = 1;
                draw_surfaces = 0;
            }
            copy_emitted = 0;
            draw_overlay = 1;
            if (active_screen_layer_settings->tint_alpha == 0 && active_screen_layer_settings->layer_textures.b[0] == 0) {
                draw_overlay = 0;
            }
            mask_drawn = 0;
            if (active_screen_layer_settings != screen_effects_last_settings) {
                level_render_settings_apply();
                screen_effects_build_alpha_ramp();
                screen_blur_build_list();
                screen_effects_update_enabled();
                screen_effects_last_settings = active_screen_layer_settings;
            } else if (game_frame_count < screen_layer_step_frame) {
                level_render_settings_apply();
            }
            sky_lightning_update();
            if (active_screen_layer_settings->layer_textures.h != 0 || surface_count != 0 || active_screen_layer_settings->f100 != 0) {
                texture_uploads_frame_begin(1);
                if (active_screen_layer_settings->f100 != 0) {
                    if (active_screen_layer_settings->f120 != -1 && D_00220304 != 0) {
                        if (effect != 0 && effect->f40(active_screen_layer_settings->f120, &snow.f3EF0) != 0) {
                            if (snow.f3F18 <= 0.0f) {
                                vu0_q saved = get_quad(&snow.f3EF0);
                                snow.f3F18 = (f32)active_screen_layer_settings->f100;
                                rain_init();
                                put_quad(&snow.f3EF0, saved);
                            } else {
                                snow.f3F18 = (f32)active_screen_layer_settings->f100;
                            }
                        } else {
                            if (screen_layers_enabled != 0) {
                                {
                                    SnowState *view = &snow;
                                    if (view->f3F18 < 0.0f) {
                                        view->f3F18 = (f32)active_screen_layer_settings->f100;
                                        rain_init();
                                    } else {
                                        view->f3F18 = (f32)active_screen_layer_settings->f100;
                                    }
                                }
                            } else {
                                set_view_size(&snow, -1.0f);
                            }
                            put_quad(&snow.f3EF0, unit_w());
                        }
                    } else {
                        if (screen_layer_fade.v > 0.0f) {
                            {
                                SnowState *view = &snow;
                                if (view->f3F18 < 0.0f) {
                                    view->f3F18 = (f32)active_screen_layer_settings->f100;
                                    rain_init();
                                } else {
                                    view->f3F18 = (f32)active_screen_layer_settings->f100;
                                }
                            }
                            set_alpha((f32)((active_screen_layer_settings->f108 & 0xFF000000) >> 24) * screen_layer_fade.v);
                        } else {
                            snow.f3F18 = -1.0f;
                        }
                        if (snow.f3F18 > 0.0f) {
                            gs_state_cache_end(screen_effects_gs_state_cache);
                            snow_update_and_draw();
                            if (func_004F86B8() == 3 && effect != 0) {
                                effect->f4C(snow.f3F18, snow.f3EF0);
                            }
                        }
                    }
                }
            }
            if (draw_surfaces != 0) {
                if (screen_blur_list_size != 0) {
                    screen_downscale_copy();
                    copy_emitted = 1;
                    emit_packet();
                }
                if (draw_overlay != 0) {
                    screen_effect_draw_downscaled();
                }
                {
                    s32 draw_tint;
                    s32 draw_layers;
                    u32 tint;
                    s32 faded_tint;
                    s32 faded_layer_colors[2];
                    vu0_q points[150];

                    draw_tint = 0;
                    draw_layers = 0;
                    tint = 0;
                    {
                        s32 n;
                        for (n = 149; n != -1; n--) {
                        }
                    }
                    if (active_screen_layer_settings->tint_alpha != 0) {
                        draw_tint = 1;
                        tint = REC_COLOR(active_screen_layer_settings);
                    }
                    if (active_screen_layer_settings->layer_textures.b[0] != 0) {
                        if (effect == 0) {
                            screen_layers_update_wave_motion();
                        }
                        draw_layers = screen_layer_build(0, colors, rects, 0);
                    }
                    if (draw_tint != 0 || draw_layers != 0) {
                        gs_state_cache_begin(screen_effects_gs_state_cache);
                        for (i = surface_count - 1; i >= 0; i--) {
                            if (effect->f28(i) != 0 && effect->f8(i) == 0) {
                                s32 flag = effect->f38(i);
                                if (screen_layers_enabled != 0 || flag != 0) {
                                    f32 alpha = effect->get_surface_alpha(i);
                                    if (!(alpha < 0.01f) && effect->get_surface_axes(i, view_side_planes, &origin, &axisX, &axisY) != -1) {
                                        faded_tint = color_mix(0, tint, alpha);
                                        for (k = 0; k < 2; k++) {
                                            faded_layer_colors[k] = color_mix(0, colors[k].w, alpha);
                                        }
                                        effect->get_surface_strips(i, axisX, axisY, &first, &total, &step, 1);
                                        for (j = 0; j < total; j += step) {
                                            effect->build_surface_vertices(i, origin, axisX, axisY, first, total, j, step, &vertex_count, quad_draw_context_full.vertices);
                                            if (vertex_count == 0) {
                                                break;
                                            }
                                            if (draw_tint != 0) {
                                                gs_set_blend_mode(&quad_draw_context_full, 0xA, 2, 1);
                                                gs_set_register_cached(&quad_draw_context_full, 6, (screen_overlay_texture_address >> 8) | 0x20010000 | ((u64)0xC000 << 19), 0);
                                                view_project_points(quad_draw_context_full.vertices, quad_draw_context_full.projected[0], vertex_count);
                                                for (m = 0; m < vertex_count; m++) {
                                                    quad_draw_context_full.colors[m] = faded_tint;
                                                }
                                                draw_buffers_submit(&quad_draw_context_full, vertex_count, 1, 1);
                                            }
                                            if (draw_layers != 0) {
                                                vu0_q edgeA[2];
                                                vu0_q edgeB[2];
                                                vu0_q quad[2][4];
                                                s32 n;

                                                for (n = 1; n != -1; n--) {
                                                }
                                                for (n = 1; n != -1; n--) {
                                                }
                                                for (n = 1; n != -1; n--) {
                                                    s32 q;
                                                    for (q = 3; q != -1; q--) {
                                                    }
                                                }
                                                if (draw_tint == 0) {
                                                    view_project_points(quad_draw_context_full.vertices, quad_draw_context_full.projected[0], vertex_count);
                                                }
                                                for (m = 0; m < vertex_count; m++) {
                                                    put_xy(&points[m], &quad_draw_context_full.projected[0][m]);
                                                }
                                                set_blend();
                                                gs_set_texture(&quad_draw_context_full, active_screen_layer_settings->layer_textures.b[0]);
                                                for (k = 0; k < 2; k++) {
                                                    for (m = 0; m < 4; m++) {
                                                        vu0_q v = vu0_zero();
                                                        put_quad(&quad[k][m], v);
                                                        v = set_xy(v, make_xy(rects[k].p[m].x, rects[k].p[m].y));
                                                        *(&quad[k][m]) = v;
                                                    }
                                                    *(&edgeA[k]) = edge(*(&quad[k][0]), *(&quad[k][1]));
                                                    *(&edgeB[k]) = edge(*(&quad[k][2]), *(&quad[k][3]));
                                                }
                                                for (k = 0; k < 2; k++) {
                                                    for (m = 0; m < vertex_count; m++) {
                                                        vu0_q s;
                                                        vu0_q a;
                                                        vu0_q b;
                                                        vu0_q t;
                                                        quad_draw_context_full.colors[m] = faded_layer_colors[k];
                                                        splat_x(&s, *(&points[m]));
                                                        a = vu0_scale_xyz(get_quad(&edgeA[k]), s);
                                                        a = vu0_add_xyz(get_quad(&quad[k][0]), a);
                                                        b = vu0_scale_xyz(get_quad(&edgeB[k]), s);
                                                        b = vu0_add_xyz(get_quad(&quad[k][2]), b);
                                                        splat_y(&t, *(&points[m]));
                                                        b = vu0_sub_xyz(b, a);
                                                        b = vu0_scale_xyz(b, t);
                                                        tmp = vu0_add_xyz(a, b);
                                                        quad_draw_context_full.projected[0][m] = *(Vec2 *)&tmp;
                                                    }
                                                    draw_buffers_submit(&quad_draw_context_full, vertex_count, 1, 1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        gs_state_cache_end(screen_effects_gs_state_cache);
                    }
                }
            }
            if (effect != 0 && has_extra_draw != 0) {
                gs_state_cache_begin(screen_effects_gs_state_cache);
                effect->f10(D_00220304 != 0 ? active_screen_layer_settings->f120 : -1);
                gs_state_cache_end(screen_effects_gs_state_cache);
            }
            if (D_0021DED0 == 0) {
                if (active_screen_layer_settings->f100 != 0 && active_screen_layer_settings->f120 != -1 && D_00220304 != 0) {
                    if (view_size(&snow) > 0.0f) {
                        set_alpha((f32)((active_screen_layer_settings->f108 & 0xFF000000) >> 24));
                        gs_state_cache_end(screen_effects_gs_state_cache);
                        snow_update_and_draw();
                        if (func_004F86B8() == 3 && effect != 0) {
                            effect->f4C(snow.f3F18, snow.f3EF0);
                        }
                    }
                }
            }
            if (copy_emitted == 0 && screen_blur_list_size != 0) {
                screen_downscale_copy();
                emit_packet();
            }
            if (draw_overlay != 0) {
                screen_effect_draw_downscaled();
            }
            if (D_0021DED0 != 0) {
                screen_draw_buffer_overlay(screen_overlay_texture_address, 0x100, 0x100, flip(active_screen_layer_settings->tint_alpha), 1,
                              active_screen_layer_settings->tint_alpha, (active_screen_layer_settings->tint_blue << 16) | (active_screen_layer_settings->tint_green << 8) | active_screen_layer_settings->tint_red, 0xFFFF);
            }
            if (screen_layers_enabled == 0 && is_active != 0 && active_screen_layer_settings->tint_alpha != 0) {
                screen_depth_alpha_mask_draw();
                gs_state_cache_begin(screen_effects_gs_state_cache);
                mask_drawn = 1;
                colors[0].w = REC_COLOR(active_screen_layer_settings);
                if ((s8)active_screen_layer_settings->tint_alpha >= 0) {
                    gs_set_blend_mode(&quad_draw_context_full, 9, 2, 1);
                } else {
                    gs_set_blend_mode(&quad_draw_context_full, 0xA, 2, 1);
                }
                gs_set_register_cached(&quad_draw_context_full, 6, (screen_overlay_texture_address >> 8) | 0x20010000 | ((u64)0xC000 << 19), 0);
                k = 0;
                for (i = 0; i < surface_count; i++) {
                    if (effect->f28(i) != 0 && effect->get_surface_axes(i, view_side_planes, &origin, &axisX, &axisY) != -1) {
                        effect->get_surface_strips(i, axisX, axisY, &first, &total, &step, 1);
                        for (j = 0; j < total; j += step) {
                            effect->build_surface_vertices(i, origin, axisX, axisY, first, total, j, step, &vertex_count, quad_draw_context_full.vertices);
                            if (vertex_count == 0) {
                                break;
                            }
                            for (; k < vertex_count; k++) {
                                quad_draw_context_full.colors[k] = colors[0].w;
                            }
                            view_project_points(quad_draw_context_full.vertices, quad_draw_context_full.projected[0], vertex_count);
                            draw_buffers_submit(&quad_draw_context_full, vertex_count, 1, 1);
                        }
                    }
                }
                gs_state_cache_end(screen_effects_gs_state_cache);
            }
            if (D_0021DED0 != 0 && active_screen_layer_settings->f100 != 0 && active_screen_layer_settings->f120 != -1) {
                if (view_size(&snow) > 0.0f) {
                    set_alpha((f32)((active_screen_layer_settings->f108 & 0xFF000000) >> 24));
                    gs_state_cache_end(screen_effects_gs_state_cache);
                    snow_update_and_draw();
                    if (func_004F86B8() == 3 && effect != 0) {
                        effect->f4C(snow.f3F18, snow.f3EF0);
                    }
                }
            }
            if (screen_layer_fade.v > 0.0f || active_screen_layer_settings->f62 >= 0) {
                screen_layers_update_and_draw();
            }
            if (active_screen_layer_settings->layer_textures.b[0] != 0 && screen_layers_enabled == 0 && is_active != 0) {
                if (mask_drawn == 0) {
                    screen_depth_alpha_mask_draw();
                }
                gs_state_cache_begin(screen_effects_gs_state_cache);
                set_blend();
                gs_set_texture(&quad_draw_context_full, active_screen_layer_settings->layer_textures.b[0]);
                if (effect == 0) {
                    screen_layers_update_wave_motion();
                }
                if (screen_layer_build(0, colors, rects, 0) != 0) {
                    vu0_q edgeA[2];
                    vu0_q edgeB[2];
                    vu0_q points[150];
                    vu0_q quad[2][4];
                    s32 n;

                    for (n = 1; n != -1; n--) {
                    }
                    for (n = 1; n != -1; n--) {
                    }
                    for (n = 149; n != -1; n--) {
                    }
                    for (n = 1; n != -1; n--) {
                        s32 q;
                        for (q = 3; q != -1; q--) {
                        }
                    }
                    for (k = 0; k < 2; k++) {
                        for (m = 0; m < 4; m++) {
                            vu0_q v = vu0_zero();
                            put_quad(&quad[k][m], v);
                            v = set_xy(v, make_xy(rects[k].p[m].x, rects[k].p[m].y));
                            *(&quad[k][m]) = v;
                        }
                        *(&edgeA[k]) = edge(*(&quad[k][0]), *(&quad[k][1]));
                        *(&edgeB[k]) = edge(*(&quad[k][2]), *(&quad[k][3]));
                    }
                    for (i = 0; i < surface_count; i++) {
                        if (effect->f28(i) != 0 && effect->get_surface_axes(i, view_side_planes, &origin, &axisX, &axisY) != -1) {
                            effect->get_surface_strips(i, axisX, axisY, &first, &total, &step, 0);
                            for (j = 0; j < total; j += step) {
                                effect->build_surface_vertices(i, origin, axisX, axisY, first, total, j, step, &vertex_count, quad_draw_context_full.vertices);
                                if (vertex_count == 0) {
                                    break;
                                }
                                view_project_points(quad_draw_context_full.vertices, quad_draw_context_full.projected[0], vertex_count);
                                for (m = 0; m < vertex_count; m++) {
                                    put_xy(&points[m], &quad_draw_context_full.projected[0][m]);
                                }
                                for (k = 0; k < 2; k++) {
                                    for (m = 0; m < vertex_count; m++) {
                                        vu0_q s;
                                        vu0_q a;
                                        vu0_q b;
                                        vu0_q t;
                                        quad_draw_context_full.colors[m] = colors[k].w;
                                        splat_x(&s, *(&points[m]));
                                        a = vu0_scale_xyz(get_quad(&edgeA[k]), s);
                                        a = vu0_add_xyz(get_quad(&quad[k][0]), a);
                                        b = vu0_scale_xyz(get_quad(&edgeB[k]), s);
                                        b = vu0_add_xyz(get_quad(&quad[k][2]), b);
                                        splat_y(&t, *(&points[m]));
                                        b = vu0_sub_xyz(b, a);
                                        b = vu0_scale_xyz(b, t);
                                        a = vu0_add_xyz(a, b);
                                        quad_draw_context_full.projected[0][m].x = vec_x(a);
                                        quad_draw_context_full.projected[0][m].y = vec_y(a);
                                    }
                                    draw_buffers_submit(&quad_draw_context_full, vertex_count, 1, 1);
                                }
                            }
                        }
                    }
                }
                gs_state_cache_end(screen_effects_gs_state_cache);
            }
            if (active_screen_layer_settings->layer_textures.h != 0 || surface_count != 0 || active_screen_layer_settings->f100 != 0) {
                dma_close_draw_section();
            }
        }
    }
}
