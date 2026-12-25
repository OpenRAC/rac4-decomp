/* cflags: @divpad -mvu0-use-vf0-vf3 */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L01_003DB5A0 nonmatching/pal/shared/func_L01_003DB5A0.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef union {
    vu0_q q;
    f32 f[4];
    s32 w[4];
    u8 b[16];
} Vec;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    Vec offset;
    Vec pos;
    Moby *parent;
    u8 alpha;
    u8 redStart;
    u8 redMax;
    u8 redMin;
    u8 redUp;
    u8 redDown;
    u8 greenStart;
    u8 greenMax;
    u8 greenMin;
    u8 greenUp;
    u8 greenDown;
    u8 blueStart;
    u8 blueMax;
    u8 blueMin;
    u8 blueUp;
    u8 blueDown;
    f32 sizeStart;
    f32 sizeMax;
    f32 sizeMin;
    f32 sizeUp;
    f32 sizeDown;
    s32 life;
    u32 flags;
    s32 light;
    f32 red;
    f32 green;
    f32 blue;
    f32 size;
    s32 parentIndex;
    u8 redHold;
    u8 greenHold;
    u8 blueHold;
    u8 sizeHold;
    u16 redPeriod;
    u16 greenPeriod;
    u16 bluePeriod;
    u16 sizePeriod;
    s16 redTimer;
    s16 greenTimer;
    s16 blueTimer;
    s16 sizeTimer;
    u8 redWait;
    u8 greenWait;
    u8 blueWait;
    u8 sizeWait;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x67 - 0x31];
    u8 delay;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q axes[4];
};

typedef struct {
    vu0_q color;
    vu0_q pos;
} Light;

extern Moby *D_00222E14;
extern Light D_002677C0[];

extern s32 func_00453CE8(s32 *);
extern s32 func_00453D20(s16 *);
extern s32 func_00453D80(u8 *);
extern s32 func_004544C8(vu0_q *, f32);
extern s32 func_00461970(const void *, f32, f32, f32, f32, f32);
extern void func_00461A80(s32);
extern void func_0046C6B0(Moby *);
extern f32 func_00472EB8(f32, f32);

#define FRAMES(n) (((n) * 5 + 2) / 6)

static __inline__ vu0_q set_w(vu0_q v, f32 w) {
    return vu0_set_w(v, vu0_w_float(w));
}

/* The last lane of v in the low word of a quadword; vec_w has the same two steps in front of its mtc1. */
static __inline__ vu0_q last_lane(vu0_q v) {
    vu0_q upper, lane;
    __asm__("pcpyud %0, %2, %2\n\tprot3w %1, %0" : "=&r"(upper), "=r"(lane) : "r"(v));
    return lane;
}

/* v with the word w in its last lane. */
static __inline__ vu0_q with_w(vu0_q v, vu0_q w) {
    Vec r;
    s32 word;

    r.q = v;
    /* FAKEMATCH: reads the low word of the quadword w without an instruction; a cast costs three. */
    __asm__("" : "=r"(word) : "0"(w));
    r.w[3] = word;
    return r.q;
}

static __inline__ f32 around_zero(f32 x) {
    return func_00472EB8(-x, x);
}

/* A pulsing light at a fixed place or at a parent object: radius and the three colours each rise, wait and fall on timers. */
void func_L01_003DB5A0(Moby *moby) {
    Vars *vars;
    Point pos;
    vu0_q base;
    vu0_q offset;
    s32 sizeReset, redReset, greenReset, blueReset;

    if (moby == NULL) {
        return;
    }
    vars = moby->vars;
    sizeReset = 0;
    redReset = 0;
    greenReset = 0;
    blueReset = 0;
    if (vars == NULL) {
        return;
    }
    if (moby->state == 0) {
        moby->f30 = 0xFF;
        moby->delay = vars->pos.b[0xC];
        vars->pos.q = moby->pos;
        vars->pos.b[0xC] = moby->delay;
        vars->offset.w[3] = vars->flags;
        vars->redTimer = vars->redPeriod;
        vars->greenTimer = vars->greenPeriod;
        vars->blueTimer = vars->bluePeriod;
        vars->sizeTimer = vars->sizePeriod;
        vars->red = vars->redStart / 100.0f;
        vars->green = vars->greenStart / 100.0f;
        vars->blue = vars->blueStart / 100.0f;
        vars->size = vars->sizeStart;
        vars->light = -1;
        if (vars->parentIndex != -1) {
            vars->parent = &D_00222E14[vars->parentIndex];
        }
        if (vars->sizeUp < 0.0f) {
            vars->sizeUp = -vars->sizeUp;
        }
        if (vars->sizeDown < 0.0f) {
            vars->sizeDown = -vars->sizeDown;
        }
        moby->state = 1;
    }
    if (moby->delay != 0) {
        moby->delay--;
        return;
    }
    if (vars->life != -1 && func_00453CE8(&vars->life)) {
        if (vars->light != -1) {
            func_00461A80(vars->light);
            vars->light = -1;
        }
        func_0046C6B0(moby);
        return;
    }
    pos.q = moby->pos;
    pos.q = vu0_set_w(pos.q, vu0_load_w(vars->size));
    if (func_004544C8(&pos.q, 255.0f) != -1) {
        if (vars->parent != NULL) {
            base = vars->parent->pos;
        } else {
            base = vars->pos.q;
        }
        if (!(vars->flags & 0x800000)) {
            if (vars->flags & 0x100000) {
                if (vars->flags & 0x200000) {
                    Vec range;
                    f32 x, y, z;

                    range.q = vars->offset.q;
                    x = around_zero(range.f[0]);
                    y = around_zero(range.f[1]);
                    z = around_zero(range.f[2]);
                    offset = vu0_join(vu0_pair_mixed(x, y), vu0_pair_mixed(z, 0));
                } else {
                    f32 scale;
                    vu0_q w = last_lane(vars->offset.q);
                    vars->offset.q = vu0_set_w(vars->offset.q, vu0_w_bits(0));
                    scale = func_00472EB8(0.0f, 1.0f);
                    offset = vu0_scale_xyz(vars->offset.q, vu0_float_x(scale));
                    vars->offset.q = with_w(vars->offset.q, w);
                }
            } else {
                vu0_q w = last_lane(vars->offset.q);
                vars->offset.q = vu0_set_w(vars->offset.q, vu0_w_bits(0));
                offset = vars->offset.q;
                vars->offset.q = with_w(vars->offset.q, w);
            }
            if ((vars->flags & 0x400000) && vars->parent != NULL) {
                offset = vu0_turn_self(offset, vars->parent->axes);
            }
            moby->pos = vu0_add_xyz(base, offset);
        } else {
            moby->pos = base;
        }

        if (vars->sizePeriod != 0 && func_00453D20(&vars->sizeTimer)) {
            vars->sizeTimer = FRAMES(vars->sizePeriod);
            if (vars->flags & 4) {
                vars->size = vars->sizeMin;
                vars->flags &= ~8;
                sizeReset = 1;
            }
        }
        if (!(vars->flags & 0x80000)) {
            if (!(vars->flags & 1) && (vars->flags & 2)) {
                vars->flags ^= 2;
            }
            if (!(vars->flags & 2)) {
                if (vars->flags & 8) {
                    vars->size -= vars->sizeDown * 1.2f;
                    if (vars->size <= vars->sizeMin) {
                        vars->size = vars->sizeMin;
                        if ((vars->flags & 4) && FRAMES(vars->sizePeriod) == 0) {
                            vars->flags ^= 8;
                        }
                    }
                } else {
                    vars->size += vars->sizeUp * 1.2f;
                    if (vars->size >= vars->sizeMax) {
                        vars->size = vars->sizeMax;
                        if (!(vars->flags & 1)) {
                            vars->flags ^= 8;
                        } else {
                            vars->flags |= 2;
                            vars->flags ^= 8;
                            vars->sizeWait = FRAMES(vars->sizeHold);
                        }
                    }
                }
            } else if (vars->sizeHold != 0 && func_00453D80(&vars->sizeWait)) {
                vars->flags ^= 2;
            }
        } else if (vars->sizePeriod == 0 || sizeReset == 1) {
            vars->size = func_00472EB8(vars->sizeMin, vars->sizeMax);
        }

        if (vars->redPeriod != 0 && func_00453D20(&vars->redTimer)) {
            vars->redTimer = FRAMES(vars->redPeriod);
            vars->red = vars->redMin;
            vars->flags &= ~0x80;
        }
        if (!(vars->flags & 0x10000)) {
            if (!(vars->flags & 0x10) && (vars->flags & 0x20)) {
                vars->flags ^= 0x20;
            }
            if (!(vars->flags & 0x20)) {
                if (vars->flags & 0x80) {
                    f32 min = vars->redMin / 100.0f;

                    vars->red -= vars->redDown / 100.0f * 1.2f;
                    if (vars->red <= min) {
                        vars->red = min;
                        if ((vars->flags & 0x40) && vars->redPeriod == 0) {
                            vars->flags ^= 0x80;
                        }
                    }
                } else {
                    f32 max = vars->redMax / 100.0f;

                    vars->red += vars->redUp / 100.0f * 1.2f;
                    if (vars->red >= max) {
                        vars->red = max;
                        if (!(vars->flags & 0x10)) {
                            vars->flags ^= 0x80;
                        } else {
                            vars->flags |= 0x20;
                            vars->flags ^= 0x80;
                            vars->redWait = FRAMES(vars->redHold);
                        }
                    }
                }
            } else if (vars->redHold != 0 && func_00453D80(&vars->redWait)) {
                vars->flags ^= 0x20;
            }
        } else if (vars->redPeriod == 0 || redReset == 1) {
            vars->red = func_00472EB8(vars->redMin / 100.0f, vars->redMax / 100.0f);
        }

        if (vars->greenPeriod != 0 && func_00453D20(&vars->greenTimer)) {
            vars->greenTimer = FRAMES(vars->greenPeriod);
            vars->green = vars->greenMin;
            vars->flags &= ~0x800;
        }
        if (!(vars->flags & 0x20000)) {
            if (!(vars->flags & 0x100) && (vars->flags & 0x200)) {
                vars->flags ^= 0x200;
            }
            if (!(vars->flags & 0x200)) {
                if (vars->flags & 0x800) {
                    f32 min = vars->greenMin / 100.0f;

                    vars->green -= vars->greenDown / 100.0f * 1.2f;
                    if (vars->green <= min) {
                        vars->green = min;
                        if ((vars->flags & 0x400) && vars->greenPeriod == 0) {
                            vars->flags ^= 0x800;
                        }
                    }
                } else {
                    f32 max = vars->greenMax / 100.0f;

                    vars->green += vars->greenUp / 100.0f * 1.2f;
                    if (vars->green >= max) {
                        vars->green = max;
                        if (!(vars->flags & 0x100)) {
                            vars->flags ^= 0x800;
                        } else {
                            vars->flags |= 0x200;
                            vars->flags ^= 0x800;
                            vars->greenWait = FRAMES(vars->greenHold);
                        }
                    }
                }
            } else if (vars->greenHold != 0 && func_00453D80(&vars->greenWait)) {
                vars->flags ^= 0x200;
            }
        } else if (vars->greenPeriod == 0 || greenReset == 1) {
            vars->green = func_00472EB8(vars->greenMin / 100.0f, vars->greenMax / 100.0f);
        }

        if (vars->bluePeriod != 0 && func_00453D20(&vars->blueTimer)) {
            vars->blueTimer = FRAMES(vars->bluePeriod);
            vars->blue = vars->blueMin;
            vars->flags &= ~0x8000;
        }
        if (!(vars->flags & 0x40000)) {
            if (!(vars->flags & 0x1000) && (vars->flags & 0x2000)) {
                vars->flags ^= 0x2000;
            }
            if (!(vars->flags & 0x2000)) {
                if (vars->flags & 0x8000) {
                    f32 min = vars->blueMin / 100.0f;

                    vars->blue -= vars->blueDown / 100.0f * 1.2f;
                    if (vars->blue <= min) {
                        vars->blue = min;
                        if ((vars->flags & 0x4000) && vars->bluePeriod == 0) {
                            vars->flags ^= 0x8000;
                        }
                    }
                } else {
                    f32 max = vars->blueMax / 100.0f;

                    vars->blue += vars->blueUp / 100.0f * 1.2f;
                    if (vars->blue >= max) {
                        vars->blue = max;
                        if (!(vars->flags & 0x1000)) {
                            vars->flags ^= 0x8000;
                        } else {
                            vars->flags |= 0x2000;
                            vars->flags ^= 0x8000;
                            vars->blueWait = FRAMES(vars->blueHold);
                        }
                    }
                }
            } else if (vars->blueHold != 0 && func_00453D80(&vars->blueWait)) {
                vars->flags ^= 0x2000;
            }
        } else if (vars->bluePeriod == 0 || blueReset == 1) {
            vars->blue = func_00472EB8(vars->blueMin / 100.0f, vars->blueMax / 100.0f);
        }

        if (vars->light == -1) {
            vars->light = func_00461970(&moby->pos, vars->size * 0.8f, vars->alpha / 100.0f, vars->red, vars->green, vars->blue);
        } else {
            Light *light = &D_002677C0[vars->light];

            light->pos = moby->pos;
            light->pos = set_w(light->pos, vars->size * 0.8f);
            light->color = vu0_join(vu0_load_pair(vars->red, vars->green), vu0_pair_mixed(vars->blue, vars->alpha / 100.0f));
        }
    } else if (vars->light != -1) {
        func_00461A80(vars->light);
        vars->light = -1;
    }
}
