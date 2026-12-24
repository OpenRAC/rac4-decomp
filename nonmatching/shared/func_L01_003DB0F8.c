/* Not matching yet: BYTES 12/3148 (tools/try_func.py func_L01_003DB0F8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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
    u8 b24, b25, b26, b27, b28, b29, b2A, b2B, b2C, b2D, b2E, b2F, b30, b31, b32, b33;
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

extern s32 D_00222D14;
extern Light D_002676C0[];
extern s32 func_004534D0(s32 *);
extern s32 func_00453508(s16 *);
extern s32 func_00453568(void *);
extern s32 func_00453CB0(vu0_q *, f32);
extern void func_00461240(u32);
extern s32 func_00461130(const void *, f32, f32, f32, f32, f32);
extern void func_0046BDD0(void *);
extern f32 func_004725D8(f32, f32);

static __inline__ vu0_q w_of(s32 w) {
    u64 zw;
    s32 a;
    __asm__("dsll32 %1, %2, 0" : "=r"(a), "=r"(zw) : "r"(w));
    return vu0_upper(zw);
}

static __inline__ vu0_q q_mem(f32 lo, f32 hi) {
    vu0_q pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=r,r"(a), "=r,r"(b), "=r,r"(pair) : "r,r"(hi), "r,!m"(lo));
    return pair;
}
static __inline__ vu0_q w_mem(f32 w) {
    u64 zw;
    s32 a;
    __asm__("dsll32 %1, %2, 0" : "=r,r"(a), "=r,r"(zw) : "r,!m"(w));
    return vu0_upper(zw);
}

static __inline__ vu0_q turn_rows(vu0_q v, const vu0_q *m) {
        s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, $vf0, %0w" : "+j"(v) : "l"(acc));
    return v;
}

/* The w lane of a vector as a word. */
static __inline__ vu0_q w_word(vu0_q v) {
    vu0_q upper, w;
    __asm__("pcpyud %0, %2, %2\n\tprot3w %1, %0" : "=&r"(upper), "=r"(w) : "r"(v));
    return w;
}

/* Update of a light moby: place it, animate its radius and colour, and keep a light slot. */
void func_L01_003DB0F8(LightMoby *self) {
    LightVars *pvars;
    s32 radius_jumped;
    s32 red_jumped = 0;
    s32 green_jumped = 0;
    s32 blue_jumped = 0;
    Vec4 tmp;
    Vec4 sphere;
    vu0_q base;

    if (self == 0) {
        return;
    }
    pvars = self->vars;
    radius_jumped = 0;
    if (pvars == 0) {
        return;
    }
    if (self->state == 0) {
        self->b30 = 0xFF;
        self->delay = *((u8 *)pvars + 0x1C);
        pvars->position = self->position;
        *((u8 *)pvars + 0x1C) = self->delay;
        pvars->c.w = pvars->u.s.w4C;
        pvars->red_timer = pvars->red_period;
        pvars->green_timer = pvars->green_period;
        pvars->blue_timer = pvars->blue_period;
        pvars->radius_timer = pvars->radius_period;
        pvars->red = (f32)pvars->b25 / 100.0f;
        pvars->green = (f32)pvars->b2A / 100.0f;
        pvars->blue = (f32)pvars->b2F / 100.0f;
        pvars->radius = pvars->start_radius;
        pvars->light_slot = -1;
        if (pvars->parent_index != -1) {
            pvars->parent = (u8 *)D_00222D14 + (pvars->parent_index << 8);
        }
        if (pvars->radius_rise < 0.0f) {
            pvars->radius_rise = -pvars->radius_rise;
        }
        if (pvars->radius_fall < 0.0f) {
            pvars->radius_fall = -pvars->radius_fall;
        }
        self->state = 1;
    }
    if (self->delay != 0) {
        self->delay--;
        return;
    }
    if (pvars->u.s.w48 != -1 && func_004534D0(&pvars->u.s.w48)) {
        if (pvars->light_slot != -1) {
            func_00461240(pvars->light_slot);
            pvars->light_slot = -1;
        }
        func_0046BDD0(self);
        return;
    }
    sphere.q = self->position;
    sphere.q = vu0_set_w(sphere.q, w_of(*(s32 *)&pvars->radius));
    if (func_00453CB0(&sphere.q, 255.0f) != -1) {
        base = pvars->parent ? *(vu0_q *)(pvars->parent + 0x10) : pvars->position;
        if (!(pvars->u.s.w4C & 0x800000)) {
            vu0_q offset;
            if (pvars->u.s.w4C & 0x100000) {
                if (pvars->u.s.w4C & 0x200000) {
                    f32 x, y, z;
                    tmp.q = *(vu0_q *)pvars;
                    x = func_004725D8(-tmp.f[0], tmp.f[0]);
                    y = func_004725D8(-tmp.f[1], tmp.f[1]);
                    z = func_004725D8(-tmp.f[2], tmp.f[2]);
                    offset = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
                } else {
                    vu0_q v = *(vu0_q *)pvars;
                    vu0_q w = w_word(v);
                    f32 r;
                    *(vu0_q *)pvars = vu0_set_w(v, vu0_w_bits(0));
                    r = func_004725D8(0.0f, 1.0f);
                    tmp.q = *(vu0_q *)pvars;
                    offset = vu0_from_quad(tmp.q);
                    vu0_store_x(&tmp.f[3], w);
                    offset = vu0_scale_xyz(offset, vu0_float_x(r));
                    *(vu0_q *)pvars = tmp.q;
                }
            } else {
                vu0_q v = *(vu0_q *)pvars;
                vu0_q w = w_word(v);
                v = vu0_set_w(v, vu0_w_bits(0));
                *(vu0_q *)pvars = v;
                offset = *(vu0_q *)pvars;
                tmp.q = offset;
                vu0_store_x(&tmp.f[3], w);
                *(vu0_q *)pvars = tmp.q;
            }
            if ((pvars->u.s.w4C & 0x400000) && pvars->parent != 0) {
                vu0_q *m = (vu0_q *)(pvars->parent + 0xC0);
                offset = turn_rows(offset, m);
            }
            self->position = vu0_add_xyz(base, offset);
        } else {
            self->position = base;
        }

        if (pvars->radius_period != 0) {
            if (func_00453508((s16 *)&pvars->radius_timer)) {
                pvars->radius_timer = pvars->radius_period;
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
                    pvars->radius = pvars->radius - pvars->radius_fall;
                    if (pvars->radius <= pvars->min_radius) {
                        pvars->radius = pvars->min_radius;
                        if (pvars->u.s.w4C & 4) {
                            if (pvars->radius_period == 0) {
                                pvars->u.s.w4C ^= 8;
                            }
                        }
                    }
                } else {
                    pvars->radius = pvars->radius + pvars->radius_rise;
                    if (pvars->max_radius <= pvars->radius) {
                        pvars->radius = pvars->max_radius;
                        if (!(pvars->u.s.w4C & 1)) {
                            pvars->u.s.w4C ^= 8;
                        } else {
                            pvars->radius_pause_timer = pvars->radius_pause;
                            pvars->u.s.w4C = (pvars->u.s.w4C | 2) ^ 8;
                        }
                    }
                }
            } else {
                if (pvars->radius_pause != 0 && func_00453568(&pvars->radius_pause_timer)) {
                    pvars->u.s.w4C ^= 2;
                }
            }
        } else if (pvars->radius_period == 0 || radius_jumped == 1) {
            pvars->radius = func_004725D8(pvars->min_radius, pvars->max_radius);
        }

        if (pvars->red_period != 0) {
            if (func_00453508((s16 *)&pvars->red_timer)) {
                pvars->red_timer = pvars->red_period;
                pvars->red = (f32)pvars->b27;
                pvars->u.s.w4C &= ~0x80;
            }
        }
        if (!(pvars->u.s.w4C & 0x10000)) {
            if ((pvars->u.q & 0x3000000000UL) == 0x2000000000UL) {
                pvars->u.s.w4C ^= 0x20;
            }
            if (!(pvars->u.s.w4C & 0x20)) {
                if (pvars->u.s.w4C & 0x80) {
                    pvars->red = pvars->red - (f32)pvars->b29 / 100.0f;
                    if (pvars->red <= (f32)pvars->b27 / 100.0f) {
                        pvars->red = (f32)pvars->b27 / 100.0f;
                        if (pvars->u.s.w4C & 0x40) {
                            if (pvars->red_period == 0) {
                                pvars->u.s.w4C ^= 0x80;
                            }
                        }
                    }
                } else {
                    pvars->red = pvars->red + (f32)pvars->b28 / 100.0f;
                    if ((f32)pvars->b26 / 100.0f <= pvars->red) {
                        pvars->red = (f32)pvars->b26 / 100.0f;
                        if (!(pvars->u.s.w4C & 0x10)) {
                            pvars->u.s.w4C ^= 0x80;
                        } else {
                            pvars->red_pause_timer = pvars->red_pause;
                            pvars->u.s.w4C = (pvars->u.s.w4C | 0x20) ^ 0x80;
                        }
                    }
                }
            } else {
                if (pvars->red_pause != 0 && func_00453568(&pvars->red_pause_timer)) {
                    pvars->u.s.w4C ^= 0x20;
                }
            }
        } else if (pvars->red_period == 0 || red_jumped == 1) {
            pvars->red = func_004725D8((f32)pvars->b27 / 100.0f, (f32)pvars->b26 / 100.0f);
        }

        if (pvars->green_period != 0) {
            if (func_00453508((s16 *)&pvars->green_timer)) {
                pvars->green_timer = pvars->green_period;
                pvars->green = (f32)pvars->b2C;
                pvars->u.s.w4C &= ~0x800;
            }
        }
        if (!(pvars->u.s.w4C & 0x20000)) {
            if ((pvars->u.q & 0x30000000000UL) == 0x20000000000UL) {
                pvars->u.s.w4C ^= 0x200;
            }
            if (!(pvars->u.s.w4C & 0x200)) {
                if (pvars->u.s.w4C & 0x800) {
                    pvars->green = pvars->green - (f32)pvars->b2E / 100.0f;
                    if (pvars->green <= (f32)pvars->b2C / 100.0f) {
                        pvars->green = (f32)pvars->b2C / 100.0f;
                        if (pvars->u.s.w4C & 0x400) {
                            if (pvars->green_period == 0) {
                                pvars->u.s.w4C ^= 0x800;
                            }
                        }
                    }
                } else {
                    pvars->green = pvars->green + (f32)pvars->b2D / 100.0f;
                    if ((f32)pvars->b2B / 100.0f <= pvars->green) {
                        pvars->green = (f32)pvars->b2B / 100.0f;
                        if (!(pvars->u.s.w4C & 0x100)) {
                            pvars->u.s.w4C ^= 0x800;
                        } else {
                            pvars->green_pause_timer = pvars->green_pause;
                            pvars->u.s.w4C = (pvars->u.s.w4C | 0x200) ^ 0x800;
                        }
                    }
                }
            } else {
                if (pvars->green_pause != 0 && func_00453568(&pvars->green_pause_timer)) {
                    pvars->u.s.w4C ^= 0x200;
                }
            }
        } else if (pvars->green_period == 0 || green_jumped == 1) {
            pvars->green = func_004725D8((f32)pvars->b2C / 100.0f, (f32)pvars->b2B / 100.0f);
        }

        if (pvars->blue_period != 0) {
            if (func_00453508((s16 *)&pvars->blue_timer)) {
                pvars->blue_timer = pvars->blue_period;
                pvars->blue = (f32)pvars->b31;
                pvars->u.s.w4C &= ~0x8000;
            }
        }
        if (!(pvars->u.s.w4C & 0x40000)) {
            if ((pvars->u.q & 0x300000000000UL) == 0x200000000000UL) {
                pvars->u.s.w4C ^= 0x2000;
            }
            if (!(pvars->u.s.w4C & 0x2000)) {
                if (pvars->u.s.w4C & 0x8000) {
                    pvars->blue = pvars->blue - (f32)pvars->b33 / 100.0f;
                    if (pvars->blue <= (f32)pvars->b31 / 100.0f) {
                        pvars->blue = (f32)pvars->b31 / 100.0f;
                        if (pvars->u.s.w4C & 0x4000) {
                            if (pvars->blue_period == 0) {
                                pvars->u.s.w4C ^= 0x8000;
                            }
                        }
                    }
                } else {
                    pvars->blue = pvars->blue + (f32)pvars->b32 / 100.0f;
                    if ((f32)pvars->b30 / 100.0f <= pvars->blue) {
                        pvars->blue = (f32)pvars->b30 / 100.0f;
                        if (!(pvars->u.s.w4C & 0x1000)) {
                            pvars->u.s.w4C ^= 0x8000;
                        } else {
                            pvars->blue_pause_timer = pvars->blue_pause;
                            pvars->u.s.w4C = (pvars->u.s.w4C | 0x2000) ^ 0x8000;
                        }
                    }
                }
            } else {
                if (pvars->blue_pause != 0 && func_00453568(&pvars->blue_pause_timer)) {
                    pvars->u.s.w4C ^= 0x2000;
                }
            }
        } else if (pvars->blue_period == 0 || blue_jumped == 1) {
            pvars->blue = func_004725D8((f32)pvars->b31 / 100.0f, (f32)pvars->b30 / 100.0f);
        }

        if (pvars->light_slot == -1) {
            pvars->light_slot = func_00461130(&self->position, pvars->radius * 0.8f, (f32)pvars->b24 / 100.0f, pvars->red, pvars->green, pvars->blue);
        } else {
            Light *light = &D_002676C0[pvars->light_slot];
            light->position = self->position;
            light->position = vu0_set_w(light->position, vu0_w_float(pvars->radius * 0.8f));
            light->color = vu0_join(vu0_load_pair(pvars->red, pvars->green), q_mem(pvars->blue, (f32)pvars->b24 / 100.0f));
        }
    } else if (pvars->light_slot != -1) {
        func_00461240(pvars->light_slot);
        pvars->light_slot = -1;
    }
}
