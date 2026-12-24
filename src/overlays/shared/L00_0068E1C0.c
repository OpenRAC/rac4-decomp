/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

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
} Rec;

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
} Menu;

extern Rec D_004CD450[];
Rec *D_002202F8 = D_004CD450;
Rec *D_002202FC = 0;
s32 D_002202DC = 0;
u8 D_00220328 = 0;
u8 D_00220304 = 1;
extern s32 D_0021DDB4;
extern s32 D_0021DDB8;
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
extern s32 *D_00222EE0;
typedef struct {
    u8 *f0;
    u32 *f4;
    Vec2 *f8[0];
} Draw;
extern Draw D_00222250;
extern u8 D_0023E940[];
extern u8 D_00336070[];
extern u8 D_0020C6C0[];
extern View D_00270EC0;

extern s32 func_L00_006A9E60(void);
extern s32 func_L00_005A00F8(void);
extern void *func_0046D408(s32, s32);
extern void func_004F81E0(void);
extern void func_L00_0068DBF8(void);
extern void func_004F8228(void);
extern void func_004F7ED8(void);
extern void func_004F7FD8(void);
extern void func_L00_0068AF08(void);
extern void func_00448C68(s32);
extern void func_00448D98(void);
extern void func_0046FD40(void);
extern void func_0044D150(void *);
extern void func_0044CFE8(void *);
extern void func_L00_005E1E20(void);
extern s32 func_004F86B8(void);
extern void func_L00_0068C370(void);
extern void func_L00_0068C840(void);
extern void func_L00_0068D478(void);
extern s32 func_L00_0068BD20(s32, Col *, Rect *, s32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044DE80(void *, s32, u64, s32);
extern void func_004963C8(void *, void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_004F8778(s32, s32, s32, u64, s32, s32, u32, s32);
extern void func_L00_0068DF88(void);
extern void func_L00_0068D9A0(void);

#define REC_COLOR(r) (((r)->f57 << 24) | ((r)->f56 << 16) | ((r)->f55 << 8) | (r)->f54)

static __inline__ vu0_q unit_w(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0, 0x3F800000);
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q set_xy(vu0_q q, vu0_q v) {
    __asm__("vmove.xy %0, %1" : "+j"(q) : "j"(v));
    return q;
}

#define make_xy(x, y) pcpyld_asm(vu0_pair_const_q(0, 0), vu0_load_pair(x, y))

static __inline__ void splat_x(vu0_q *out, vu0_q v) {
    *out = vu0_float_x(vec_x(v));
}

static __inline__ void splat_y(vu0_q *out, vu0_q v) {
    *out = vu0_float_x(vec_y(v));
}

#define edge(from, to)                                                   \
    __extension__({                                                      \
        vu0_q from_ = (from);                                            \
        vu0_q to_ = (to);                                                \
        vu0_sub_xyz(to_, from_);                                         \
    })

static __inline__ void put_xy(vu0_q *v, Vec2 *p) {
    *v = set_xy(*v, make_xy(p->x, p->y));
}

static __inline__ s32 pick(s32 v) {
    s32 r = v - 1;
    if (v < 0) {
        r = ~v;
    }
    return r;
}

static __inline__ u64 flip(u64 a) {
    return (a ^ 0x80) >> 7;
}

static __inline__ void put_quad(vu0_q *out, vu0_q v) {
    *out = v;
}

static __inline__ vu0_q get_quad(vu0_q *v) {
    return *v;
}

static __inline__ void emit_packet(void) {
    D_00222EE0[0] = (D_0021DECC >> 4) | 0x30000000;
    D_00222EE0[1] = (s32)D_0020C6C0;
    D_00222EE0[2] = 0;
    D_00222EE0[3] = (D_0021DECC >> 4) | 0x50000000;
    D_00222EE0 += 4;
}

static __inline__ f32 view_size(View *view) {
    return view->f3F18;
}

static __inline__ void set_view_size(View *view, f32 size) {
    view->f3F18 = size;
}

static __inline__ void set_alpha(f32 alpha) {
    vu0_q *v = &D_00270EC0.f3F00;
    *v = vu0_set_w(*v, vu0_w_float(alpha));
}

static __inline__ void set_blend(void) {
    if (D_002202F8->f8C == 0xFF) {
        if (D_002202F8->f8E != 0) {
            func_0044D2B8(&D_00222250, 0xB, 1, 1);
        } else {
            func_0044D2B8(&D_00222250, 5, 1, 1);
        }
    } else if (D_002202F8->f8C != 0) {
        if (D_002202F8->f8E != 0) {
            func_0044D2B8(&D_00222250, 9, 1, 1);
        } else {
            func_0044D2B8(&D_00222250, 0, 1, 1);
        }
    } else if (D_002202F8->f8E != 0) {
        func_0044D2B8(&D_00222250, 0xA, 1, 1);
    } else {
        func_0044D2B8(&D_00222250, 2, 1, 1);
    }
}

/* Draws the multiplayer menu widgets and their view for the current menu record. */
void func_L00_0068E1C0(void) {
    Col col[2];
    Rect rect[2];
    s32 idx;
    s32 i;
    s32 j;
    s32 k;

    if (func_L00_006A9E60() == 0 || func_L00_005A00F8() != 0 || D_0021DDB4 == 2) {
        if (D_0021DE38.f1 != 0) {
            D_00220328 = 1;
            D_002202DC = -D_0021DE38.f1;
        } else if (D_00220328 != 0) {
            if (D_002202DC < 0) {
                D_002202DC = 0;
            }
            D_00220328 = 0;
        }
        idx = pick(D_002202DC);
        if ((u32)idx < 0x11) {
            Menu *menu;
            s32 m;
            s32 show;
            s32 hasBg;
            s32 isOpen;
            s32 emitted;
            s32 draw;
            s32 drawn;
            s32 count;
            vu0_q origin;
            vu0_q axisX;
            vu0_q axisY;
            s32 first;
            s32 total;
            s32 step;
            vu0_q tmp;
            s32 verts;

            D_002202F8 = &D_004CD450[idx];
            menu = func_0046D408(0x2022, 0x50);
            if (menu != 0) {
                menu->f0();
                D_00223110 = menu->f4();
                D_00223114.v = menu->fC();
                count = menu->f18();
                hasBg = menu->f1C();
                isOpen = menu->f20();
                if (isOpen != 0) {
                    if (D_002202F8->f57 != 0 || D_002202F8->f68.b[0] != 0) {
                        show = menu->f24();
                    } else {
                        show = 0;
                    }
                } else {
                    show = 0;
                }
                if (D_00223111 != D_00223110) {
                    func_004F81E0();
                }
                if (show != 0 || (D_00223110 == 0 && isOpen != 0)) {
                    func_L00_0068DBF8();
                }
                D_00223111 = D_00223110;
            } else {
                count = 0;
                hasBg = 0;
                isOpen = 0;
                D_00223114.v = 1.0f;
                D_00223110 = 1;
                show = 0;
            }
            emitted = 0;
            draw = 1;
            if (D_002202F8->f57 == 0 && D_002202F8->f68.b[0] == 0) {
                draw = 0;
            }
            drawn = 0;
            if (D_002202F8 != D_002202FC) {
                func_004F8228();
                func_004F7ED8();
                func_004F7FD8();
                func_004F81E0();
                D_002202FC = D_002202F8;
            } else if (D_0021DDB8 < D_002230C4) {
                func_004F8228();
            }
            func_L00_0068AF08();
            if (D_002202F8->f68.h != 0 || count != 0 || D_002202F8->f100 != 0) {
                func_00448C68(1);
                if (D_002202F8->f100 != 0) {
                    if (D_002202F8->f120 != -1 && D_00220304 != 0) {
                        if (menu != 0 && menu->f40(D_002202F8->f120, &D_00270EC0.f3EF0) != 0) {
                            if (D_00270EC0.f3F18 <= 0.0f) {
                                vu0_q saved = get_quad(&D_00270EC0.f3EF0);
                                D_00270EC0.f3F18 = (f32)D_002202F8->f100;
                                func_0046FD40();
                                put_quad(&D_00270EC0.f3EF0, saved);
                            } else {
                                D_00270EC0.f3F18 = (f32)D_002202F8->f100;
                            }
                        } else {
                            if (D_00223110 != 0) {
                                {
                                    View *view = &D_00270EC0;
                                    if (view->f3F18 < 0.0f) {
                                        view->f3F18 = (f32)D_002202F8->f100;
                                        func_0046FD40();
                                    } else {
                                        view->f3F18 = (f32)D_002202F8->f100;
                                    }
                                }
                            } else {
                                set_view_size(&D_00270EC0, -1.0f);
                            }
                            put_quad(&D_00270EC0.f3EF0, unit_w());
                        }
                    } else {
                        if (D_00223114.v > 0.0f) {
                            {
                                View *view = &D_00270EC0;
                                if (view->f3F18 < 0.0f) {
                                    view->f3F18 = (f32)D_002202F8->f100;
                                    func_0046FD40();
                                } else {
                                    view->f3F18 = (f32)D_002202F8->f100;
                                }
                            }
                            set_alpha((f32)((D_002202F8->f108 & 0xFF000000) >> 24) * D_00223114.v);
                        } else {
                            D_00270EC0.f3F18 = -1.0f;
                        }
                        if (D_00270EC0.f3F18 > 0.0f) {
                            func_0044D150(D_0023E940);
                            func_L00_005E1E20();
                            if (func_004F86B8() == 3 && menu != 0) {
                                menu->f4C(D_00270EC0.f3F18, D_00270EC0.f3EF0);
                            }
                        }
                    }
                }
            }
            if (show != 0) {
                if (D_0021DECC != 0) {
                    func_L00_0068C370();
                    emitted = 1;
                    emit_packet();
                }
                if (draw != 0) {
                    func_L00_0068C840();
                }
                {
                    s32 fill;
                    s32 bar;
                    u32 color;
                    s32 bgColor;
                    s32 barColor[2];
                    vu0_q points[150];

                    fill = 0;
                    bar = 0;
                    color = 0;
                    {
                        s32 n;
                        for (n = 149; n != -1; n--) {
                        }
                    }
                    if (D_002202F8->f57 != 0) {
                        fill = 1;
                        color = REC_COLOR(D_002202F8);
                    }
                    if (D_002202F8->f68.b[0] != 0) {
                        if (menu == 0) {
                            func_L00_0068D478();
                        }
                        bar = func_L00_0068BD20(0, col, rect, 0);
                    }
                    if (fill != 0 || bar != 0) {
                        func_0044CFE8(D_0023E940);
                        for (i = count - 1; i >= 0; i--) {
                            if (menu->f28(i) != 0 && menu->f8(i) == 0) {
                                s32 flag = menu->f38(i);
                                if (D_00223110 != 0 || flag != 0) {
                                    f32 alpha = menu->f34(i);
                                    if (!(alpha < 0.01f) && menu->f3C(i, D_00336070, &origin, &axisX, &axisY) != -1) {
                                        bgColor = func_00453C68(0, color, alpha);
                                        for (k = 0; k < 2; k++) {
                                            barColor[k] = func_00453C68(0, col[k].w, alpha);
                                        }
                                        menu->f2C(i, axisX, axisY, &first, &total, &step, 1);
                                        for (j = 0; j < total; j += step) {
                                            menu->f30(i, origin, axisX, axisY, first, total, j, step, &verts, D_00222250.f0);
                                            if (verts == 0) {
                                                break;
                                            }
                                            if (fill != 0) {
                                                func_0044D2B8(&D_00222250, 0xA, 2, 1);
                                                func_0044DE80(&D_00222250, 6, (D_00223084 >> 8) | 0x20010000 | ((u64)0xC000 << 19), 0);
                                                func_004963C8(D_00222250.f0, D_00222250.f8[0], verts);
                                                for (m = 0; m < verts; m++) {
                                                    D_00222250.f4[m] = bgColor;
                                                }
                                                func_0044D938(&D_00222250, verts, 1, 1);
                                            }
                                            if (bar != 0) {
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
                                                if (fill == 0) {
                                                    func_004963C8(D_00222250.f0, D_00222250.f8[0], verts);
                                                }
                                                for (m = 0; m < verts; m++) {
                                                    put_xy(&points[m], &D_00222250.f8[0][m]);
                                                }
                                                set_blend();
                                                func_0044D538(&D_00222250, D_002202F8->f68.b[0]);
                                                for (k = 0; k < 2; k++) {
                                                    for (m = 0; m < 4; m++) {
                                                        vu0_q v = vu0_zero();
                                                        put_quad(&quad[k][m], v);
                                                        v = set_xy(v, make_xy(rect[k].p[m].x, rect[k].p[m].y));
                                                        *(&quad[k][m]) = v;
                                                    }
                                                    *(&edgeA[k]) = edge(*(&quad[k][0]), *(&quad[k][1]));
                                                    *(&edgeB[k]) = edge(*(&quad[k][2]), *(&quad[k][3]));
                                                }
                                                for (k = 0; k < 2; k++) {
                                                    for (m = 0; m < verts; m++) {
                                                        vu0_q s;
                                                        vu0_q a;
                                                        vu0_q b;
                                                        vu0_q t;
                                                        D_00222250.f4[m] = barColor[k];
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
                                                    func_0044D938(&D_00222250, verts, 1, 1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        func_0044D150(D_0023E940);
                    }
                }
            }
            if (menu != 0 && hasBg != 0) {
                func_0044CFE8(D_0023E940);
                menu->f10(D_00220304 != 0 ? D_002202F8->f120 : -1);
                func_0044D150(D_0023E940);
            }
            if (D_0021DED0 == 0) {
                if (D_002202F8->f100 != 0 && D_002202F8->f120 != -1 && D_00220304 != 0) {
                    if (view_size(&D_00270EC0) > 0.0f) {
                        set_alpha((f32)((D_002202F8->f108 & 0xFF000000) >> 24));
                        func_0044D150(D_0023E940);
                        func_L00_005E1E20();
                        if (func_004F86B8() == 3 && menu != 0) {
                            menu->f4C(D_00270EC0.f3F18, D_00270EC0.f3EF0);
                        }
                    }
                }
            }
            if (emitted == 0 && D_0021DECC != 0) {
                func_L00_0068C370();
                emit_packet();
            }
            if (draw != 0) {
                func_L00_0068C840();
            }
            if (D_0021DED0 != 0) {
                func_004F8778(D_00223084, 0x100, 0x100, flip(D_002202F8->f57), 1,
                              D_002202F8->f57, (D_002202F8->f56 << 16) | (D_002202F8->f55 << 8) | D_002202F8->f54, 0xFFFF);
            }
            if (D_00223110 == 0 && isOpen != 0 && D_002202F8->f57 != 0) {
                func_L00_0068DF88();
                func_0044CFE8(D_0023E940);
                drawn = 1;
                col[0].w = REC_COLOR(D_002202F8);
                if ((s8)D_002202F8->f57 >= 0) {
                    func_0044D2B8(&D_00222250, 9, 2, 1);
                } else {
                    func_0044D2B8(&D_00222250, 0xA, 2, 1);
                }
                func_0044DE80(&D_00222250, 6, (D_00223084 >> 8) | 0x20010000 | ((u64)0xC000 << 19), 0);
                k = 0;
                for (i = 0; i < count; i++) {
                    if (menu->f28(i) != 0 && menu->f3C(i, D_00336070, &origin, &axisX, &axisY) != -1) {
                        menu->f2C(i, axisX, axisY, &first, &total, &step, 1);
                        for (j = 0; j < total; j += step) {
                            menu->f30(i, origin, axisX, axisY, first, total, j, step, &verts, D_00222250.f0);
                            if (verts == 0) {
                                break;
                            }
                            for (; k < verts; k++) {
                                D_00222250.f4[k] = col[0].w;
                            }
                            func_004963C8(D_00222250.f0, D_00222250.f8[0], verts);
                            func_0044D938(&D_00222250, verts, 1, 1);
                        }
                    }
                }
                func_0044D150(D_0023E940);
            }
            if (D_0021DED0 != 0 && D_002202F8->f100 != 0 && D_002202F8->f120 != -1) {
                if (view_size(&D_00270EC0) > 0.0f) {
                    set_alpha((f32)((D_002202F8->f108 & 0xFF000000) >> 24));
                    func_0044D150(D_0023E940);
                    func_L00_005E1E20();
                    if (func_004F86B8() == 3 && menu != 0) {
                        menu->f4C(D_00270EC0.f3F18, D_00270EC0.f3EF0);
                    }
                }
            }
            if (D_00223114.v > 0.0f || D_002202F8->f62 >= 0) {
                func_L00_0068D9A0();
            }
            if (D_002202F8->f68.b[0] != 0 && D_00223110 == 0 && isOpen != 0) {
                if (drawn == 0) {
                    func_L00_0068DF88();
                }
                func_0044CFE8(D_0023E940);
                set_blend();
                func_0044D538(&D_00222250, D_002202F8->f68.b[0]);
                if (menu == 0) {
                    func_L00_0068D478();
                }
                if (func_L00_0068BD20(0, col, rect, 0) != 0) {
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
                            v = set_xy(v, make_xy(rect[k].p[m].x, rect[k].p[m].y));
                            *(&quad[k][m]) = v;
                        }
                        *(&edgeA[k]) = edge(*(&quad[k][0]), *(&quad[k][1]));
                        *(&edgeB[k]) = edge(*(&quad[k][2]), *(&quad[k][3]));
                    }
                    for (i = 0; i < count; i++) {
                        if (menu->f28(i) != 0 && menu->f3C(i, D_00336070, &origin, &axisX, &axisY) != -1) {
                            menu->f2C(i, axisX, axisY, &first, &total, &step, 0);
                            for (j = 0; j < total; j += step) {
                                menu->f30(i, origin, axisX, axisY, first, total, j, step, &verts, D_00222250.f0);
                                if (verts == 0) {
                                    break;
                                }
                                func_004963C8(D_00222250.f0, D_00222250.f8[0], verts);
                                for (m = 0; m < verts; m++) {
                                    put_xy(&points[m], &D_00222250.f8[0][m]);
                                }
                                for (k = 0; k < 2; k++) {
                                    for (m = 0; m < verts; m++) {
                                        vu0_q s;
                                        vu0_q a;
                                        vu0_q b;
                                        vu0_q t;
                                        D_00222250.f4[m] = col[k].w;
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
                                    func_0044D938(&D_00222250, verts, 1, 1);
                                }
                            }
                        }
                    }
                }
                func_0044D150(D_0023E940);
            }
            if (D_002202F8->f68.h != 0 || count != 0 || D_002202F8->f100 != 0) {
                func_00448D98();
            }
        }
    }
}
