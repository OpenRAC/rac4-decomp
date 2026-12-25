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
    u8 f54;
    u8 f55;
    u8 f56;
    u8 f57;
    u8 pad58[0xA];
    s8 f62;
    u8 pad63[5];
    Pair16 f68;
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
} ScreenEffectSettings;

typedef struct {
    u8 pad0[0x3EF0];
    vu0_q f3EF0;
    vu0_q f3F00;
    u8 pad3F10[8];
    f32 f3F18;
} View;

typedef struct {
    void (*f0)(void);
    s32 (*f4)(void);
    s32 (*f8)(s32);
    f32 (*fC)(void);
    void (*f10)(s32);
    s32 pad14;
    s32 (*f18)(void);
    s32 (*f1C)(void);
    s32 (*f20)(void);
    s32 (*f24)(void);
    s32 (*f28)(s32);
    void (*f2C)(s32, vu0_q, vu0_q, s32 *, s32 *, s32 *, s32);
    void (*f30)(s32, vu0_q, vu0_q, vu0_q, s32, s32, s32, s32, s32 *, u8 *);
    f32 (*f34)(s32);
    s32 (*f38)(s32);
    s32 (*f3C)(s32, void *, vu0_q *, vu0_q *, vu0_q *);
    s32 (*f40)(s32, vu0_q *);
    s32 pad44[2];
    void (*f4C)(f32, vu0_q);
} ScreenEffectObject;

extern ScreenEffectSettings D_004CD450[];
ScreenEffectSettings *D_002202F8 = D_004CD450;
ScreenEffectSettings *D_002202FC = 0;
s32 screen_effect_index = 0;
u8 D_00220328 = 0;
u8 D_00220304 = 1;
extern s32 game_state;
extern s32 game_frame_count;
typedef struct {
    u8 f0;
    u8 f1;
} Pages;
extern Pages D_0021DE38;
extern s32 D_0021DECC;
extern s32 D_0021DED0;
extern s32 D_002230C4;
typedef struct {
    f32 v;
} Ratio;
extern u8 D_00223110;
extern u8 D_00223111;
extern Ratio D_00223114;
extern s32 D_00223084;
extern s32 *dma_packet_ptr;
typedef struct {
    u8 *f0;
    u32 *f4;
    Vec2 *f8[0];
} Draw;
extern Draw D_00222250;
extern u8 D_0023E940[];
extern u8 view_side_planes[];
extern u8 D_0020C6C0[];
extern View snow;

extern s32 func_L00_006A9E60(void);
extern s32 func_L00_005A00F8(void);
extern void *class_vtable_get_kind0(s32, s32);
extern void func_004F81E0(void);
extern void view_side_planes_build(void);
extern void level_render_settings_apply(void);
extern void func_004F7ED8(void);
extern void func_004F7FD8(void);
extern void sky_lightning_update(void);
extern void func_00448C68(s32);
extern void func_00448D98(void);
extern void func_0046FD40(void);
extern void gs_state_cache_end(void *);
extern void gs_state_cache_begin(void *);
extern void snow_update_and_draw(void);
extern s32 func_004F86B8(void);
extern void func_L00_0068C370(void);
extern void func_L00_0068C840(void);
extern void func_L00_0068D478(void);
extern s32 func_L00_0068BD20(s32, Col *, Rect *, s32);
extern s32 color_mix(s32, s32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void func_004963C8(void *, void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void func_004F8778(s32, s32, s32, u64, s32, s32, u32, s32);
extern void func_L00_0068DF88(void);
extern void func_L00_0068D9A0(void);

#define REC_COLOR(r) (((r)->f57 << 24) | ((r)->f56 << 16) | ((r)->f55 << 8) | (r)->f54)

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

/* Appends a DMA tag that calls the packet at D_0020C6C0. */
static __inline__ void emit_packet(void) {
    dma_packet_ptr[0] = (D_0021DECC >> 4) | 0x30000000;
    dma_packet_ptr[1] = (s32)D_0020C6C0;
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = (D_0021DECC >> 4) | 0x50000000;
    dma_packet_ptr += 4;
}

/* Reads the extra view's value at +0x3F18. */
static __inline__ f32 view_size(View *view) {
    return view->f3F18;
}

/* Sets the extra view's value at +0x3F18. */
static __inline__ void set_view_size(View *view, f32 size) {
    view->f3F18 = size;
}

/* Sets the w, the alpha, of the extra view's color. */
static __inline__ void set_alpha(f32 alpha) {
    vu0_q *v = &snow.f3F00;
    *v = vu0_set_w(*v, vu0_w_float(alpha));
}

/* Picks the blend mode from the record's blend bytes at +0x8C and +0x8E. */
static __inline__ void set_blend(void) {
    if (D_002202F8->f8C == 0xFF) {
        if (D_002202F8->f8E != 0) {
            gs_set_blend_mode(&D_00222250, 0xB, 1, 1);
        } else {
            gs_set_blend_mode(&D_00222250, 5, 1, 1);
        }
    } else if (D_002202F8->f8C != 0) {
        if (D_002202F8->f8E != 0) {
            gs_set_blend_mode(&D_00222250, 9, 1, 1);
        } else {
            gs_set_blend_mode(&D_00222250, 0, 1, 1);
        }
    } else if (D_002202F8->f8E != 0) {
        gs_set_blend_mode(&D_00222250, 0xA, 1, 1);
    } else {
        gs_set_blend_mode(&D_00222250, 2, 1, 1);
    }
}

/* Draws the level's screen effect for the current settings record: updates the lightning, sets
   up the extra view when the record asks for one, tints and textures the surfaces reported by
   the effect object registered as 0x2022 with the drifting background layers, and copies the
   frame where a warp or mask pass needs it. */
void func_L00_0068E1C0(void) {
    Col colors[2];
    Rect rects[2];
    s32 effect_index;
    s32 i;
    s32 j;
    s32 k;

    if (func_L00_006A9E60() == 0 || func_L00_005A00F8() != 0 || game_state == 2) {
        if (D_0021DE38.f1 != 0) {
            D_00220328 = 1;
            screen_effect_index = -D_0021DE38.f1;
        } else if (D_00220328 != 0) {
            if (screen_effect_index < 0) {
                screen_effect_index = 0;
            }
            D_00220328 = 0;
        }
        effect_index = pick(screen_effect_index);
        if ((u32)effect_index < 0x11) {
            ScreenEffectObject *effect;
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

            D_002202F8 = &D_004CD450[effect_index];
            effect = class_vtable_get_kind0(0x2022, 0x50);
            if (effect != 0) {
                effect->f0();
                D_00223110 = effect->f4();
                D_00223114.v = effect->fC();
                surface_count = effect->f18();
                has_extra_draw = effect->f1C();
                is_active = effect->f20();
                if (is_active != 0) {
                    if (D_002202F8->f57 != 0 || D_002202F8->f68.b[0] != 0) {
                        draw_surfaces = effect->f24();
                    } else {
                        draw_surfaces = 0;
                    }
                } else {
                    draw_surfaces = 0;
                }
                if (D_00223111 != D_00223110) {
                    func_004F81E0();
                }
                if (draw_surfaces != 0 || (D_00223110 == 0 && is_active != 0)) {
                    view_side_planes_build();
                }
                D_00223111 = D_00223110;
            } else {
                surface_count = 0;
                has_extra_draw = 0;
                is_active = 0;
                D_00223114.v = 1.0f;
                D_00223110 = 1;
                draw_surfaces = 0;
            }
            copy_emitted = 0;
            draw_overlay = 1;
            if (D_002202F8->f57 == 0 && D_002202F8->f68.b[0] == 0) {
                draw_overlay = 0;
            }
            mask_drawn = 0;
            if (D_002202F8 != D_002202FC) {
                level_render_settings_apply();
                func_004F7ED8();
                func_004F7FD8();
                func_004F81E0();
                D_002202FC = D_002202F8;
            } else if (game_frame_count < D_002230C4) {
                level_render_settings_apply();
            }
            sky_lightning_update();
            if (D_002202F8->f68.h != 0 || surface_count != 0 || D_002202F8->f100 != 0) {
                func_00448C68(1);
                if (D_002202F8->f100 != 0) {
                    if (D_002202F8->f120 != -1 && D_00220304 != 0) {
                        if (effect != 0 && effect->f40(D_002202F8->f120, &snow.f3EF0) != 0) {
                            if (snow.f3F18 <= 0.0f) {
                                vu0_q saved = get_quad(&snow.f3EF0);
                                snow.f3F18 = (f32)D_002202F8->f100;
                                func_0046FD40();
                                put_quad(&snow.f3EF0, saved);
                            } else {
                                snow.f3F18 = (f32)D_002202F8->f100;
                            }
                        } else {
                            if (D_00223110 != 0) {
                                {
                                    View *view = &snow;
                                    if (view->f3F18 < 0.0f) {
                                        view->f3F18 = (f32)D_002202F8->f100;
                                        func_0046FD40();
                                    } else {
                                        view->f3F18 = (f32)D_002202F8->f100;
                                    }
                                }
                            } else {
                                set_view_size(&snow, -1.0f);
                            }
                            put_quad(&snow.f3EF0, unit_w());
                        }
                    } else {
                        if (D_00223114.v > 0.0f) {
                            {
                                View *view = &snow;
                                if (view->f3F18 < 0.0f) {
                                    view->f3F18 = (f32)D_002202F8->f100;
                                    func_0046FD40();
                                } else {
                                    view->f3F18 = (f32)D_002202F8->f100;
                                }
                            }
                            set_alpha((f32)((D_002202F8->f108 & 0xFF000000) >> 24) * D_00223114.v);
                        } else {
                            snow.f3F18 = -1.0f;
                        }
                        if (snow.f3F18 > 0.0f) {
                            gs_state_cache_end(D_0023E940);
                            snow_update_and_draw();
                            if (func_004F86B8() == 3 && effect != 0) {
                                effect->f4C(snow.f3F18, snow.f3EF0);
                            }
                        }
                    }
                }
            }
            if (draw_surfaces != 0) {
                if (D_0021DECC != 0) {
                    func_L00_0068C370();
                    copy_emitted = 1;
                    emit_packet();
                }
                if (draw_overlay != 0) {
                    func_L00_0068C840();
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
                    if (D_002202F8->f57 != 0) {
                        draw_tint = 1;
                        tint = REC_COLOR(D_002202F8);
                    }
                    if (D_002202F8->f68.b[0] != 0) {
                        if (effect == 0) {
                            func_L00_0068D478();
                        }
                        draw_layers = func_L00_0068BD20(0, colors, rects, 0);
                    }
                    if (draw_tint != 0 || draw_layers != 0) {
                        gs_state_cache_begin(D_0023E940);
                        for (i = surface_count - 1; i >= 0; i--) {
                            if (effect->f28(i) != 0 && effect->f8(i) == 0) {
                                s32 flag = effect->f38(i);
                                if (D_00223110 != 0 || flag != 0) {
                                    f32 alpha = effect->f34(i);
                                    if (!(alpha < 0.01f) && effect->f3C(i, view_side_planes, &origin, &axisX, &axisY) != -1) {
                                        faded_tint = color_mix(0, tint, alpha);
                                        for (k = 0; k < 2; k++) {
                                            faded_layer_colors[k] = color_mix(0, colors[k].w, alpha);
                                        }
                                        effect->f2C(i, axisX, axisY, &first, &total, &step, 1);
                                        for (j = 0; j < total; j += step) {
                                            effect->f30(i, origin, axisX, axisY, first, total, j, step, &vertex_count, D_00222250.f0);
                                            if (vertex_count == 0) {
                                                break;
                                            }
                                            if (draw_tint != 0) {
                                                gs_set_blend_mode(&D_00222250, 0xA, 2, 1);
                                                gs_set_register_cached(&D_00222250, 6, (D_00223084 >> 8) | 0x20010000 | ((u64)0xC000 << 19), 0);
                                                func_004963C8(D_00222250.f0, D_00222250.f8[0], vertex_count);
                                                for (m = 0; m < vertex_count; m++) {
                                                    D_00222250.f4[m] = faded_tint;
                                                }
                                                draw_buffers_submit(&D_00222250, vertex_count, 1, 1);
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
                                                    func_004963C8(D_00222250.f0, D_00222250.f8[0], vertex_count);
                                                }
                                                for (m = 0; m < vertex_count; m++) {
                                                    put_xy(&points[m], &D_00222250.f8[0][m]);
                                                }
                                                set_blend();
                                                gs_set_texture(&D_00222250, D_002202F8->f68.b[0]);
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
                                                        D_00222250.f4[m] = faded_layer_colors[k];
                                                        splat_x(&s, *(&points[m]));
                                                        a = vu0_scale_xyz(get_quad(&edgeA[k]), s);
                                                        a = vu0_add_xyz(get_quad(&quad[k][0]), a);
                                                        b = vu0_scale_xyz(get_quad(&edgeB[k]), s);
                                                        b = vu0_add_xyz(get_quad(&quad[k][2]), b);
                                                        splat_y(&t, *(&points[m]));
                                                        b = vu0_sub_xyz(b, a);
                                                        b = vu0_scale_xyz(b, t);
                                                        tmp = vu0_add_xyz(a, b);
                                                        D_00222250.f8[0][m] = *(Vec2 *)&tmp;
                                                    }
                                                    draw_buffers_submit(&D_00222250, vertex_count, 1, 1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        gs_state_cache_end(D_0023E940);
                    }
                }
            }
            if (effect != 0 && has_extra_draw != 0) {
                gs_state_cache_begin(D_0023E940);
                effect->f10(D_00220304 != 0 ? D_002202F8->f120 : -1);
                gs_state_cache_end(D_0023E940);
            }
            if (D_0021DED0 == 0) {
                if (D_002202F8->f100 != 0 && D_002202F8->f120 != -1 && D_00220304 != 0) {
                    if (view_size(&snow) > 0.0f) {
                        set_alpha((f32)((D_002202F8->f108 & 0xFF000000) >> 24));
                        gs_state_cache_end(D_0023E940);
                        snow_update_and_draw();
                        if (func_004F86B8() == 3 && effect != 0) {
                            effect->f4C(snow.f3F18, snow.f3EF0);
                        }
                    }
                }
            }
            if (copy_emitted == 0 && D_0021DECC != 0) {
                func_L00_0068C370();
                emit_packet();
            }
            if (draw_overlay != 0) {
                func_L00_0068C840();
            }
            if (D_0021DED0 != 0) {
                func_004F8778(D_00223084, 0x100, 0x100, flip(D_002202F8->f57), 1,
                              D_002202F8->f57, (D_002202F8->f56 << 16) | (D_002202F8->f55 << 8) | D_002202F8->f54, 0xFFFF);
            }
            if (D_00223110 == 0 && is_active != 0 && D_002202F8->f57 != 0) {
                func_L00_0068DF88();
                gs_state_cache_begin(D_0023E940);
                mask_drawn = 1;
                colors[0].w = REC_COLOR(D_002202F8);
                if ((s8)D_002202F8->f57 >= 0) {
                    gs_set_blend_mode(&D_00222250, 9, 2, 1);
                } else {
                    gs_set_blend_mode(&D_00222250, 0xA, 2, 1);
                }
                gs_set_register_cached(&D_00222250, 6, (D_00223084 >> 8) | 0x20010000 | ((u64)0xC000 << 19), 0);
                k = 0;
                for (i = 0; i < surface_count; i++) {
                    if (effect->f28(i) != 0 && effect->f3C(i, view_side_planes, &origin, &axisX, &axisY) != -1) {
                        effect->f2C(i, axisX, axisY, &first, &total, &step, 1);
                        for (j = 0; j < total; j += step) {
                            effect->f30(i, origin, axisX, axisY, first, total, j, step, &vertex_count, D_00222250.f0);
                            if (vertex_count == 0) {
                                break;
                            }
                            for (; k < vertex_count; k++) {
                                D_00222250.f4[k] = colors[0].w;
                            }
                            func_004963C8(D_00222250.f0, D_00222250.f8[0], vertex_count);
                            draw_buffers_submit(&D_00222250, vertex_count, 1, 1);
                        }
                    }
                }
                gs_state_cache_end(D_0023E940);
            }
            if (D_0021DED0 != 0 && D_002202F8->f100 != 0 && D_002202F8->f120 != -1) {
                if (view_size(&snow) > 0.0f) {
                    set_alpha((f32)((D_002202F8->f108 & 0xFF000000) >> 24));
                    gs_state_cache_end(D_0023E940);
                    snow_update_and_draw();
                    if (func_004F86B8() == 3 && effect != 0) {
                        effect->f4C(snow.f3F18, snow.f3EF0);
                    }
                }
            }
            if (D_00223114.v > 0.0f || D_002202F8->f62 >= 0) {
                func_L00_0068D9A0();
            }
            if (D_002202F8->f68.b[0] != 0 && D_00223110 == 0 && is_active != 0) {
                if (mask_drawn == 0) {
                    func_L00_0068DF88();
                }
                gs_state_cache_begin(D_0023E940);
                set_blend();
                gs_set_texture(&D_00222250, D_002202F8->f68.b[0]);
                if (effect == 0) {
                    func_L00_0068D478();
                }
                if (func_L00_0068BD20(0, colors, rects, 0) != 0) {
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
                        if (effect->f28(i) != 0 && effect->f3C(i, view_side_planes, &origin, &axisX, &axisY) != -1) {
                            effect->f2C(i, axisX, axisY, &first, &total, &step, 0);
                            for (j = 0; j < total; j += step) {
                                effect->f30(i, origin, axisX, axisY, first, total, j, step, &vertex_count, D_00222250.f0);
                                if (vertex_count == 0) {
                                    break;
                                }
                                func_004963C8(D_00222250.f0, D_00222250.f8[0], vertex_count);
                                for (m = 0; m < vertex_count; m++) {
                                    put_xy(&points[m], &D_00222250.f8[0][m]);
                                }
                                for (k = 0; k < 2; k++) {
                                    for (m = 0; m < vertex_count; m++) {
                                        vu0_q s;
                                        vu0_q a;
                                        vu0_q b;
                                        vu0_q t;
                                        D_00222250.f4[m] = colors[k].w;
                                        splat_x(&s, *(&points[m]));
                                        a = vu0_scale_xyz(get_quad(&edgeA[k]), s);
                                        a = vu0_add_xyz(get_quad(&quad[k][0]), a);
                                        b = vu0_scale_xyz(get_quad(&edgeB[k]), s);
                                        b = vu0_add_xyz(get_quad(&quad[k][2]), b);
                                        splat_y(&t, *(&points[m]));
                                        b = vu0_sub_xyz(b, a);
                                        b = vu0_scale_xyz(b, t);
                                        a = vu0_add_xyz(a, b);
                                        D_00222250.f8[0][m].x = vec_x(a);
                                        D_00222250.f8[0][m].y = vec_y(a);
                                    }
                                    draw_buffers_submit(&D_00222250, vertex_count, 1, 1);
                                }
                            }
                        }
                    }
                }
                gs_state_cache_end(D_0023E940);
            }
            if (D_002202F8->f68.h != 0 || surface_count != 0 || D_002202F8->f100 != 0) {
                func_00448D98();
            }
        }
    }
}
