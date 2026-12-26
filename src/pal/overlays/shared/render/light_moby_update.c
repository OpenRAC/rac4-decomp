/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
    s32 i[4];
} Vec4;

typedef struct {
    f32 f0, f4, f8;
    union { s32 w; f32 f; } c;
    vu0_q position;
    u8 *parent;
    u8 intensity_percent, red_start, red_max, red_min, red_rise, red_fall, green_start, green_max, green_min, green_rise, green_fall, blue_start, blue_max, blue_min, blue_rise, blue_fall;
    f32 start_radius, max_radius, min_radius, radius_rise, radius_fall;
    union {
        u64 q;
        struct { s32 w48; u32 w4C; } s;
    } u;
    s32 light_slot;
    f32 red, green, blue, radius;
    s32 parent_index;
    u8 red_pause, green_pause, blue_pause, radius_pause;
    u16 red_period, green_period, blue_period, radius_period, red_timer, green_timer, blue_timer, radius_timer;
    u8 red_pause_timer, green_pause_timer, blue_pause_timer, radius_pause_timer;
} LightVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 p21[0xF];
    u8 b30;
    u8 p31[0x36];
    u8 delay;
    u8 p68[0x44];
    LightVars *vars;
} LightMoby;

typedef struct {
    vu0_q color;
    vu0_q position;
} Light;

extern s32 D_00222E14__pal;
extern Light D_002677C0[];
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_short(s16 *);
extern s32 timer_tick_byte(void *);
extern s32 view_classify_sphere(vu0_q *, f32);
extern void point_light_remove(u32);
extern s32 point_light_add(const void *, f32, f32, f32, f32, f32);
extern void moby_delete_pal(void *);
extern f32 rand_range_pal(f32, f32);

/* A time in frames of the 60 Hz version, in frames of this one. */
static __inline__ s32 frames(s32 n) {
    return (n * 5 + 2) / 6;
}

/* FAKEMATCH: the disc saves $s0, which holds the w word of the offset across the call, with sq. The word is a 32-bit
 * variable (its store is a plain sw), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C
 * form gives both. */
void light_moby_update(LightMoby *self) __attribute__((register_precision(s0, 128)));

/* Update of a light moby: place it, animate its radius and colour, and keep a light slot. */
void light_moby_update(LightMoby *moby) {
    LightVars *pvars;
    s32 radius_jumped;
    s32 red_jumped = 0;
    s32 green_jumped = 0;
    s32 blue_jumped = 0;
    Vec4 tmp;
    Vec4 sphere;
    vu0_q base;

    if (moby == 0) {
        return;
    }
    pvars = moby->vars;
    radius_jumped = 0;
    if (pvars == 0) {
        return;
    }
    if (moby->state == 0) {
        moby->b30 = 0xFF;
        moby->delay = *((u8 *)pvars + 0x1C);
        pvars->position = moby->position;
        *((u8 *)pvars + 0x1C) = moby->delay;
        pvars->c.w = pvars->u.s.w4C;
        pvars->red_timer = pvars->red_period;
        pvars->green_timer = pvars->green_period;
        pvars->blue_timer = pvars->blue_period;
        pvars->radius_timer = pvars->radius_period;
        pvars->red = (f32)pvars->red_start / 100.0f;
        pvars->green = (f32)pvars->green_start / 100.0f;
        pvars->blue = (f32)pvars->blue_start / 100.0f;
        pvars->radius = pvars->start_radius;
        pvars->light_slot = -1;
        if (pvars->parent_index != -1) {
            pvars->parent = (u8 *)D_00222E14__pal + (pvars->parent_index << 8);
        }
        if (pvars->radius_rise < 0.0f) {
            pvars->radius_rise = -pvars->radius_rise;
        }
        if (pvars->radius_fall < 0.0f) {
            pvars->radius_fall = -pvars->radius_fall;
        }
        moby->state = 1;
    }
    if (moby->delay != 0) {
        moby->delay--;
        return;
    }
    if (pvars->u.s.w48 != -1 && timer_tick_pal(&pvars->u.s.w48)) {
        if (pvars->light_slot != -1) {
            point_light_remove(pvars->light_slot);
            pvars->light_slot = -1;
        }
        moby_delete_pal(moby);
        return;
    }
    sphere.q = moby->position;
    sphere.q = vu0_set_w(sphere.q, vu0_load_w(pvars->radius));
    if (view_classify_sphere(&sphere.q, 255.0f) != -1) {
        base = pvars->parent ? *(vu0_q *)(pvars->parent + 0x10) : pvars->position;
        if (!(pvars->u.s.w4C & 0x800000)) {
            vu0_q offset;
            if (pvars->u.s.w4C & 0x100000) {
                if (pvars->u.s.w4C & 0x200000) {
                    f32 x, y, z;
                    tmp.q = *(vu0_q *)pvars;
                    x = rand_range_pal(-tmp.f[0], tmp.f[0]);
                    y = rand_range_pal(-tmp.f[1], tmp.f[1]);
                    z = rand_range_pal(-tmp.f[2], tmp.f[2]);
                    offset = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
                } else {
                    vu0_q v = *(vu0_q *)pvars;
                    s32 w = vec_w_word(v);
                    f32 r;
                    *(vu0_q *)pvars = vu0_set_w(v, vu0_w_bits(0));
                    r = rand_range_pal(0.0f, 1.0f);
                    offset = vu0_scale_xyz(*(vu0_q *)pvars, vu0_float_x(r));
                    tmp.q = *(vu0_q *)pvars;
                    tmp.i[3] = w;
                    *(vu0_q *)pvars = tmp.q;
                }
            } else {
                vu0_q v = *(vu0_q *)pvars;
                s32 w = vec_w_word(v);
                v = vu0_set_w(v, vu0_w_bits(0));
                *(vu0_q *)pvars = v;
                offset = *(vu0_q *)pvars;
                tmp.q = offset;
                tmp.i[3] = w;
                *(vu0_q *)pvars = tmp.q;
            }
            if ((pvars->u.s.w4C & 0x400000) && pvars->parent != 0) {
                vu0_q *m = (vu0_q *)(pvars->parent + 0xC0);
                offset = vu0_turn_self(offset, m);
            }
            moby->position = vu0_add_xyz(base, offset);
        } else {
            moby->position = base;
        }

        if (pvars->radius_period != 0) {
            if (timer_tick_short((s16 *)&pvars->radius_timer)) {
                pvars->radius_timer = frames(pvars->radius_period);
                if (pvars->u.s.w4C & 4) {
                    pvars->radius = pvars->min_radius;
                    pvars->u.s.w4C &= ~8;
                    radius_jumped = 1;
                }
            }
        }
        if (!(pvars->u.s.w4C & 0x80000)) {
            if ((pvars->u.q & 0x300000000UL) == 0x200000000UL) {
                pvars->u.s.w4C ^= 2;
            }
            if (!(pvars->u.s.w4C & 2)) {
                if (pvars->u.s.w4C & 8) {
                    pvars->radius = pvars->radius - pvars->radius_fall * 1.2f;
                    if (pvars->radius <= pvars->min_radius) {
                        pvars->radius = pvars->min_radius;
                        if (pvars->u.s.w4C & 4) {
                            if (frames(pvars->radius_period) == 0) {
                                pvars->u.s.w4C ^= 8;
                            }
                        }
                    }
                } else {
                    pvars->radius = pvars->radius + pvars->radius_rise * 1.2f;
                    if (pvars->max_radius <= pvars->radius) {
                        pvars->radius = pvars->max_radius;
                        if (!(pvars->u.s.w4C & 1)) {
                            pvars->u.s.w4C ^= 8;
                        } else {
                            pvars->radius_pause_timer = frames(pvars->radius_pause);
                            pvars->u.s.w4C = (pvars->u.s.w4C | 2) ^ 8;
                        }
                    }
                }
            } else {
                if (pvars->radius_pause != 0 && timer_tick_byte(&pvars->radius_pause_timer)) {
                    pvars->u.s.w4C ^= 2;
                }
            }
        } else if (pvars->radius_period == 0 || radius_jumped == 1) {
            pvars->radius = rand_range_pal(pvars->min_radius, pvars->max_radius);
        }

        if (pvars->red_period != 0) {
            if (timer_tick_short((s16 *)&pvars->red_timer)) {
                pvars->red_timer = frames(pvars->red_period);
                pvars->red = (f32)pvars->red_min;
                pvars->u.s.w4C &= ~0x80;
            }
        }
        if (!(pvars->u.s.w4C & 0x10000)) {
            if ((pvars->u.q & 0x3000000000UL) == 0x2000000000UL) {
                pvars->u.s.w4C ^= 0x20;
            }
            if (!(pvars->u.s.w4C & 0x20)) {
                if (pvars->u.s.w4C & 0x80) {
                    pvars->red = pvars->red - (f32)pvars->red_fall / 100.0f * 1.2f;
                    if (pvars->red <= (f32)pvars->red_min / 100.0f) {
                        pvars->red = (f32)pvars->red_min / 100.0f;
                        if (pvars->u.s.w4C & 0x40) {
                            if (pvars->red_period == 0) {
                                pvars->u.s.w4C ^= 0x80;
                            }
                        }
                    }
                } else {
                    pvars->red = pvars->red + (f32)pvars->red_rise / 100.0f * 1.2f;
                    if ((f32)pvars->red_max / 100.0f <= pvars->red) {
                        pvars->red = (f32)pvars->red_max / 100.0f;
                        if (!(pvars->u.s.w4C & 0x10)) {
                            pvars->u.s.w4C ^= 0x80;
                        } else {
                            pvars->red_pause_timer = frames(pvars->red_pause);
                            pvars->u.s.w4C = (pvars->u.s.w4C | 0x20) ^ 0x80;
                        }
                    }
                }
            } else {
                if (pvars->red_pause != 0 && timer_tick_byte(&pvars->red_pause_timer)) {
                    pvars->u.s.w4C ^= 0x20;
                }
            }
        } else if (pvars->red_period == 0 || red_jumped == 1) {
            pvars->red = rand_range_pal((f32)pvars->red_min / 100.0f, (f32)pvars->red_max / 100.0f);
        }

        if (pvars->green_period != 0) {
            if (timer_tick_short((s16 *)&pvars->green_timer)) {
                pvars->green_timer = frames(pvars->green_period);
                pvars->green = (f32)pvars->green_min;
                pvars->u.s.w4C &= ~0x800;
            }
        }
        if (!(pvars->u.s.w4C & 0x20000)) {
            if ((pvars->u.q & 0x30000000000UL) == 0x20000000000UL) {
                pvars->u.s.w4C ^= 0x200;
            }
            if (!(pvars->u.s.w4C & 0x200)) {
                if (pvars->u.s.w4C & 0x800) {
                    pvars->green = pvars->green - (f32)pvars->green_fall / 100.0f * 1.2f;
                    if (pvars->green <= (f32)pvars->green_min / 100.0f) {
                        pvars->green = (f32)pvars->green_min / 100.0f;
                        if (pvars->u.s.w4C & 0x400) {
                            if (pvars->green_period == 0) {
                                pvars->u.s.w4C ^= 0x800;
                            }
                        }
                    }
                } else {
                    pvars->green = pvars->green + (f32)pvars->green_rise / 100.0f * 1.2f;
                    if ((f32)pvars->green_max / 100.0f <= pvars->green) {
                        pvars->green = (f32)pvars->green_max / 100.0f;
                        if (!(pvars->u.s.w4C & 0x100)) {
                            pvars->u.s.w4C ^= 0x800;
                        } else {
                            pvars->green_pause_timer = frames(pvars->green_pause);
                            pvars->u.s.w4C = (pvars->u.s.w4C | 0x200) ^ 0x800;
                        }
                    }
                }
            } else {
                if (pvars->green_pause != 0 && timer_tick_byte(&pvars->green_pause_timer)) {
                    pvars->u.s.w4C ^= 0x200;
                }
            }
        } else if (pvars->green_period == 0 || green_jumped == 1) {
            pvars->green = rand_range_pal((f32)pvars->green_min / 100.0f, (f32)pvars->green_max / 100.0f);
        }

        if (pvars->blue_period != 0) {
            if (timer_tick_short((s16 *)&pvars->blue_timer)) {
                pvars->blue_timer = frames(pvars->blue_period);
                pvars->blue = (f32)pvars->blue_min;
                pvars->u.s.w4C &= ~0x8000;
            }
        }
        if (!(pvars->u.s.w4C & 0x40000)) {
            if ((pvars->u.q & 0x300000000000UL) == 0x200000000000UL) {
                pvars->u.s.w4C ^= 0x2000;
            }
            if (!(pvars->u.s.w4C & 0x2000)) {
                if (pvars->u.s.w4C & 0x8000) {
                    pvars->blue = pvars->blue - (f32)pvars->blue_fall / 100.0f * 1.2f;
                    if (pvars->blue <= (f32)pvars->blue_min / 100.0f) {
                        pvars->blue = (f32)pvars->blue_min / 100.0f;
                        if (pvars->u.s.w4C & 0x4000) {
                            if (pvars->blue_period == 0) {
                                pvars->u.s.w4C ^= 0x8000;
                            }
                        }
                    }
                } else {
                    pvars->blue = pvars->blue + (f32)pvars->blue_rise / 100.0f * 1.2f;
                    if ((f32)pvars->blue_max / 100.0f <= pvars->blue) {
                        pvars->blue = (f32)pvars->blue_max / 100.0f;
                        if (!(pvars->u.s.w4C & 0x1000)) {
                            pvars->u.s.w4C ^= 0x8000;
                        } else {
                            pvars->blue_pause_timer = frames(pvars->blue_pause);
                            pvars->u.s.w4C = (pvars->u.s.w4C | 0x2000) ^ 0x8000;
                        }
                    }
                }
            } else {
                if (pvars->blue_pause != 0 && timer_tick_byte(&pvars->blue_pause_timer)) {
                    pvars->u.s.w4C ^= 0x2000;
                }
            }
        } else if (pvars->blue_period == 0 || blue_jumped == 1) {
            pvars->blue = rand_range_pal((f32)pvars->blue_min / 100.0f, (f32)pvars->blue_max / 100.0f);
        }

        if (pvars->light_slot == -1) {
            pvars->light_slot = point_light_add(&moby->position, pvars->radius * 0.8f, (f32)pvars->intensity_percent / 100.0f, pvars->red, pvars->green, pvars->blue);
        } else {
            Light *light = &D_002677C0[pvars->light_slot];
            light->position = moby->position;
            light->position = vu0_set_w(light->position, vu0_w_float(pvars->radius * 0.8f));
            light->color = vu0_join(vu0_load_pair(pvars->red, pvars->green), vu0_pair_mixed(pvars->blue, (f32)pvars->intensity_percent / 100.0f));
        }
    } else if (pvars->light_slot != -1) {
        point_light_remove(pvars->light_slot);
        pvars->light_slot = -1;
    }
}
