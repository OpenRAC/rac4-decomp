/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;        /* position */
    u8 f20;           /* state */
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0x40 - 0x36];
    s32 f40;
    u8 pad44[0x67 - 0x44];
    u8 f67;
    u8 f68;
    u8 pad69;
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    u8 *fAC;          /* vars */
    u8 padB0[0xB8 - 0xB0];
    u8 *fB8;
    s16 fBC;
    u8 padBE[0xC0 - 0xBE];
    vu0_q fC0[3];     /* matrix rows */
} Obj;

typedef struct {
    vu0_q f0;         /* extra position */
    vu0_q f10;        /* velocity */
    u8 pad20[0x30 - 0x20];
    f32 f30[3];
    u8 f3C;
    u8 f3D;
    u8 f3E;
    u8 f3F;
    Obj *f40;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[8];
    s16 f54;
    u8 f56;
    u8 f57;
    u8 pad58[4];
    s32 f5C;          /* trail slot */
    vu0_q f60;
    vu0_q f70;
    vu0_q f80;
    u8 *f90;
    s32 f94;
    u8 *f98;          /* owner player */
    u8 pad9C[8];
    s32 fA4;
    u64 fA8;
} Vars;

/* a byte of the vars block */
#define VAR_U8(v, off) (*(u8 *)((u8 *)(v) + (off)))

typedef struct {
    vu0_q q;
} Vec;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3;
} Message;

typedef struct {
    vu0_q dir;        /* 0xB0 */
    Obj *moby;        /* 0xC0 */
    s32 flags;        /* 0xC4 */
    u8 b8;
    u8 b9;
    u16 cls;
    f32 damage;       /* 0xCC */
    s32 d0;
    s32 d4;
    s32 d8;
} Event;

typedef struct {
    u8 pad0[0x18];
    Obj *f18;
    s32 f1C;
    f32 f20[4];
    u8 pad30[0x10];
    f32 f40[4];
} Track;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 pad_C[4];
    u64 f10;
    u8 pad18[0x258 - 0x18];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Net;

typedef struct {
    vu0_q row[4];
} Trail;

typedef struct {
    u8 pad0[0x2FB0];
    f32 f2FB0;
} Player;

typedef struct {
    u8 pad0[0x2F];
    u8 f2F;
} Item;

extern u32 D_0021DE40;
extern f32 D_L01_00220A40;
extern s32 D_0021E8A4;
extern s32 D_00222B9C;
extern s32 D_00222C28[2];
extern s32 D_00222C50;
extern Trail D_L01_0039C540[];
extern u8 *D_003367B8[];
extern Track D_L01_00242440;
extern Net D_001721E0;
extern s32 D_00212180[];
extern void func_L01_0047AB88(void);
extern void func_L01_0047AB10(void);

extern s32 func_00472E70(s32, s32);
extern void func_00474368(void *, s32, s32);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern s32 func_00453D20(void *);
extern s32 func_00453D80(void *);
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);
extern void func_L01_0047A7A0(void *, vu0_q, vu0_q, f32, f32, f32);
extern void func_L01_0047ABE0(void *, vu0_q *, vu0_q *, f32);
extern void func_004EB800(s32, vu0_q *, s32, s32);
extern void func_004EB7E0(s32);
extern void func_L01_0047AAB8(void *, vu0_q *);
extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern void func_L01_0047AE60(void *);
extern void func_00449A28(void *, void (*)(void), void *);
extern void func_L01_00479FE8(void *);
extern void func_0046C6B0(void *);
extern void func_L01_0055BAE8(void *, vu0_q, void *);
extern s32 func_L01_0055D0F8(void *, void *, f32);
extern f32 func_L01_0063FFE0(void *, s32, f32, f32, f32);
extern f32 func_005499E0(s32, s32, s32, s32);
extern Item *func_00548D28(s32, s32);
extern s32 func_0054BCF0(s32, s32, s32);
extern s32 func_0054BD48(s32, s32);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern Obj *func_004416B0(vu0_q *, vu0_q *, s32, Obj *, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_004748C0(vu0_q, s32, s32, f32, f32);
extern s32 func_0041B550(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_L01_0047AA98(void *, vu0_q *, s32, s32);

/* v with w set to 1. */
static __inline__ vu0_q set_one_w(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* The xyz dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q weight, sum;
    f32 x;
    weight = vu0_ones();
    sum = vu0_sum_slot_xyz(vu0_mul(a, b), weight, &saved[0]);
    x = vu0_read_x(sum);
    saved[0] = sum;
    return x;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), weight, &saved[0]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}


/* x and y of one vector, z and w of another. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Stores x, y and z as three floats. */
static __inline__ void store3(f32 *v, vu0_q q) {
    v[0] = vec_x(q);
    v[1] = vec_y(q);
    v[2] = vec_z(q);
}

/* Whether p lies outside the world. */
static __inline__ s32 isOutside(vu0_q p) {
    s32 r = 0;
    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f ||
        vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

/* The object number that belongs to a player slot, -1 for none. */
static __inline__ s32 ownerOf(s32 index) {
    if (index >= 0 && D_003367B8[index] != 0) {
        index = *(s32 *)(D_003367B8[index] + 0x2F14);
    } else {
        index = -1;
    }
    return index;
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 isPod(Obj *m) {
    s32 r = 0;
    if (m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 inState(Obj *m, s32 state) {
    return m->f20 == state;
}

/* Tests the line from one point to another and wakes a pod that it hits. */
static __inline__ Obj *trace(vu0_q *from, vu0_q *to, s32 mode, Obj *ignore, s32 index) {
    Obj *hit;
    func_004EF038(ownerOf(index));
    hit = func_004416B0(from, to, mode, ignore, 0);
    if (hit != 0) {
        if (isPod(D_L01_00242440.f18) && inState(D_L01_00242440.f18, 3)) {
            func_00474368(D_L01_00242440.f18, 4, -1);
        }
    }
    func_004EF188();
    return hit;
}

/* Writes the part of v along the axis to *along and returns the length of v. */
static __inline__ f32 reach(vu0_q axis, vu0_q v, f32 *along) {
    vu0_q saved[3];
    vu0_q weight, part, sum, root;

    weight = vu0_ones();
    part = vu0_sum_slot_xyz(vu0_mul(axis, v), weight, &saved[0]);
    *along = vu0_read_x(part);
    sum = vu0_sum_slot_xyz(vu0_square(v), weight, &saved[1]);
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    saved[0] = part;
    saved[1] = sum;
    __asm__("vwaitq" : : );
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    saved[2] = root;
    return vu0_read_x(root);
}

/* Writes v times k to *out. */
static __inline__ void scale(vu0_q *out, const vu0_q *v, vu0_q k) {
    *out = vu0_scale_xyz(*v, k);
}

/* Writes the sum of two vectors to *out. */
static __inline__ void add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Finds the ground below a point; returns whether there is any. */
static __inline__ s32 find_ground(vu0_q p, f32 *floor) {
    s32 r = func_0047C6F8(p, 96.0f, floor);

    if (r == -1) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

/* Updates the homing rocket: steers it at its target, moves it, tests what it hits and explodes. */
void func_L01_0047B2C8(Obj *arg0) {
    vu0_q pos;
    Vec off;
    vu0_q side;
    vu0_q trail;
    vu0_q floor;
    vu0_q start;
    vu0_q normal;
    vu0_q away;
    vu0_q surface;
    vu0_q facing;
    vu0_q up;
    vu0_q move;
    Vars *vars;
    vu0_q step;
    Obj *target;
    u8 *player;
    s32 homing;
    f32 turn;
    f32 offLen;
    f32 turnRate;
    f32 turnMax;
    f32 dist;
    f32 range;
    f32 len;
    Obj *hit;
    Obj *ignore;
    s32 mode;
    s32 id;

    vars = (Vars *)arg0->fAC;
    target = vars->f40;
    player = vars->f98;
    if (arg0->f20 == 0) {
        vars->f3C = 0;
        vars->f3D = 0;
        vars->f3F = (func_00472E70(0, 0xA) * 5 + 2) / 6;
        func_00474368(arg0, 1, -1);
    }
    start = arg0->f10;
    homing = 1;
    up = func_0047B5F8(arg0->f10, 1);
    scale(&step, &vars->f10, vu0_load_x(vars->f48));
    add(&vars->f0, &vars->f0, &step);
    pos = vars->f0;
    if (func_00453D20(&vars->f54) != 0 && arg0->f20 < 2) {
        func_00474368(arg0, 2, -1);
    }
    if (vars->fA4 != -1) {
        if (!(vars->fA8 & 0xFF00FF0000000000ULL)) {
            if (VAR_U8(vars, 0xAC) != 2 && VAR_U8(vars, 0xAC) != 4) {
                homing = 0;
            }
        }
    }
    turn = 2.0f;
    turnRate = 0.0366519131f;
    turnMax = 40.0f;
    if (((D_0021DE40 & 3) || (vars->fA8 & 0xFFFF00000000ULL) == 0x200000000ULL) && vars->f54 < 0x12A && vars->f56) {
        vu0_q b;
        vu0_q c;
        f32 *v = vars->f30;

        off.q = vu0_sub_xyz(pos, join(vu0_load_pair(v[0], v[1]), vu0_load_pair(v[2], 0)));
        b = vu0_add_xyz(vu0_add_xyz(pos, off.q), vars->f80);
        if (vars->fA4 != -1 && VAR_U8(vars, 0xAD) == 0) {
            switch (VAR_U8(vars, 0xAC)) {
            case 2:
                turn = -7.0f;
                turnRate = 6.28318530718f;
                turnMax = 360.0f;
                homing = 1;
                break;
            case 3:
                turn = 7.0f;
                break;
            case 4:
                homing = 1;
                turn = 7.0f;
                break;
            }
        }
        c = vu0_sub_xyz(b, arg0->f10);
        range = reach(vars->f60, vu0_from_quad(c), &dist);
        len = length(vu0_sub_xyz(pos, arg0->f10));
        offLen = length(off.q);
        if (turn < dist && range != 0.0f && offLen != 0.0f) {
            func_L01_0047A7A0(arg0, c, up, dist, turnMax, turnRate);
        } else if (dist < 0.0f) {
            VAR_U8(vars, 0xAE) = 1;
            if (vars->fA4 != 0 && VAR_U8(vars, 0xAD) && VAR_U8(vars, 0xAC) == 0) {
                Message m;
                m.f2 = VAR_U8(vars, 0xA8);
                m.f0 = VAR_U8(vars, 0xA4);
                m.f1 = 3;
                if (D_001721E0.f258 == 0) {
                    func_01E9E270(D_001721E0.f7F8, D_001721E0.f8, -1, D_00212180[0], 3, &m);
                }
                VAR_U8(vars, 0xAC) = 3;
            }
        }
        func_L01_0047ABE0(arg0, &pos, &off.q, len);
    } else {
        vu0_q *m;
        vu0_q front;

        func_004EB800((s32)vars->f90, &vars->f60, 0, 0);
        front = vars->f60;
        m = arg0->fC0;
        side = vu0_cross_xyz(front, up, front);
        vu0_normalize(&side);
        m[0] = front;
        m[1] = side;
        m[2] = vu0_cross_xyz(side, front, side);
    }
    store3(vars->f30, pos);
    ((s32 *)arg0->fC0)[3] = 0;
    ((s32 *)arg0->fC0)[7] = 0;
    ((s32 *)arg0->fC0)[11] = 0;
    func_L01_0047AAB8(arg0, &trail);
    {
        Trail *tr = &D_L01_0039C540[vars->f5C];
        s32 i;
        for (i = 3; i > 0; i--) {
            tr->row[i] = tr->row[i - 1];
        }
        tr->row[0] = trail;
    }
    {
        find_ground(set_one_w(arg0->f10), (f32 *)&floor);
    }
    vars->f57++;

    switch (arg0->f20) {
    case 1: {
        Event ev;

        move = arg0->fC0[0];
        move = vu0_scale_xyz(move, vu0_load_x(vars->f48));
        arg0->f10 = vu0_add_xyz(arg0->f10, move);
        if (func_00453D80(&vars->f3F) != 0) {
            func_L01_0047AE60(arg0);
            func_00449A28(&D_00222B9C, func_L01_0047AB88, arg0);
        } else {
            func_00449A28(&D_00222B9C, func_L01_0047AB10, arg0);
        }
        if (isOutside(arg0->f10)) {
            func_004EB7E0((s32)vars->f90);
            func_L01_00479FE8(arg0);
            func_0046C6B0(arg0);
            return;
        }
        vars->f3D++;
        ev.flags = 0x81801;
        ev.moby = arg0;
        if (D_0021E8A4 == 1 && target != 0) {
            ev.damage = func_L01_0063FFE0(player, 0xA, 5.0f, length(vu0_sub_xyz(target->f10, arg0->f10)), 0.0f);
        } else {
            ev.damage = func_005499E0(*(s32 *)(vars->f98 + 0x26E4), 0xA, 0, (s32)((Player *)player)->f2FB0);
        }
        ev.d0 = 1;
        ev.dir = vu0_resize_at(&move, 1.5f);
        ev.dir = vu0_set_w(ev.dir, vu0_w_bits(0x45AFDF66));
        ev.b8 = 3;
        ev.b9 = func_00548D28(0xA, 0)->f2F;
        ev.cls = arg0->fBC;
        ev.d8 = vars->f94;
        id = func_0054BCF0(*(s32 *)(vars->f98 + 0x26E4), 0xA, 4);
        if (id > 0) {
            ev.flags |= 0x20;
            ev.b9 += id;
            ev.dir = vu0_scale_xyz(ev.dir, vu0_float_x(id * D_L01_00220A40 + 1.0f));
        }
        if (func_0054BD48(*(s32 *)(vars->f98 + 0x26E4), 0xA) == 3) {
            ev.flags |= 0x800000;
        }
        if (func_0054BD48(*(s32 *)(vars->f98 + 0x26E4), 0xA) == 7) {
            ev.flags |= 0x80;
        }
        if (func_0054BD48(*(s32 *)(vars->f98 + 0x26E4), 0xA) == 8) {
            ev.flags |= 0x40;
        }
        if (func_0054BD48(*(s32 *)(vars->f98 + 0x26E4), 0xA) == 6) {
            ev.flags |= 0x100;
        }
        if (func_0054BD48(*(s32 *)(vars->f98 + 0x26E4), 0xA) == 5) {
            ev.flags |= 0x400;
        }
        mode = 0;
        ignore = *(Obj **)(vars->f98 + 0x2EF0);
        if (homing == 0) {
            mode = 2;
        } else if (VAR_U8(vars, 0xAC) == 3) {
            ignore = target;
        }
        hit = trace(&start, &arg0->f10, mode, ignore, *(s32 *)(vars->f98 + 0x2F10));
        if (hit == 0) {
            hit = trace(&start, &arg0->f10, 4, ignore, *(s32 *)(vars->f98 + 0x2F10));
        }
        if (hit != 0) {
            normal = *(vu0_q *)&D_L01_00242440.f40;
            vu0_normalize(&normal);
            vars->f70 = normal;
            func_00474368(arg0, 2, -1);
            if (arg0->f20 == 2 && D_L01_00242440.f18 != 0) {
                if (D_L01_00242440.f18 != *(Obj **)(vars->f98 + 0x2EF0) && D_L01_00242440.f18 != (Obj *)arg0->fB8) {
                    arg0->f10 = *(vu0_q *)&D_L01_00242440.f20;
                    if (D_L01_00242440.f18 == target) {
                        vars->f3C = 1;
                    }
                }
                vars->f40 = D_L01_00242440.f18;
            } else if (D_L01_00242440.f1C > 0) {
                arg0->f10 = *(vu0_q *)&D_L01_00242440.f20;
            }
        }
        if (arg0->f67 == 0 && VAR_U8(vars, 0xAC) == 1) {
            func_00474368(arg0, 2, -1);
            *(vu0_q *)&D_L01_00242440.f20 = arg0->f10;
            D_L01_00242440.f1C = -1;
            D_L01_00242440.f18 = arg0;
        }
        if (VAR_U8(vars, 0xAE) && VAR_U8(vars, 0xAC) == 2) {
            func_00474368(arg0, 2, -1);
            *(vu0_q *)&D_L01_00242440.f20 = pos;
            D_L01_00242440.f18 = target;
            D_L01_00242440.f1C = -1;
        }
        break;
    }
    case 2:
        if (vars->fA4 != -1) {
            Message m;
            if (VAR_U8(vars, 0xAD)) {
                m.f0 = VAR_U8(vars, 0xA4);
                m.f2 = VAR_U8(vars, 0xA8);
                m.f1 = vars->f3C ? 2 : 4;
                if (D_001721E0.f258 == 0) {
                    func_01E9E270(D_001721E0.f7F8 | 0x40, D_001721E0.f8, -1, D_00212180[0], 3, &m);
                }
            } else if ((u32)vars->fA8 == (u32)D_001721E0.f10) {
                m.f0 = VAR_U8(vars, 0xA4);
                m.f2 = VAR_U8(vars, 0xA8);
                m.f1 = 1;
                if (D_001721E0.f258 == 0) {
                    func_01E9E270(D_001721E0.f7F8, D_001721E0.f8, -1, D_00212180[0], 3, &m);
                }
            }
        }
        func_004E2EF0(0, 0, arg0);
        facing = func_0047B5F8(arg0->f10, 1);
        {
            s32 blast = 1;
            if (D_L01_00242440.f18 != 0 && D_L01_00242440.f1C <= 0) {
                away = step = vu0_sub_xyz(*(vu0_q *)(vars->f98 + 0x2CD0), arg0->f10);
                vu0_normalize(&away);
            } else {
                surface = *(vu0_q *)&D_L01_00242440.f40;
                vu0_normalize(&surface);
                step = surface;
                if (fabs_asm(dot(step, facing)) >= 0.1f) {
                    blast = 0;
                }
            }
            if (blast) {
                func_004748C0(arg0->f10, 0, 0, 0.5f, 32.0f);
            }
        }
        func_0041B550(arg0->f10, 1, 5, 7, 7, 5, 7, 0, 0.55f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_00222C50);
        func_L01_0047AA98(arg0, &facing, 0, 0);
        func_004EB7E0((s32)vars->f90);
        func_00474368(arg0, 3, -1);
        vars->f54 = 0x1A1;
        arg0->f34 |= 0x41;
        /* fall through */
    case 3:
        func_00449A28(&D_00222B9C, func_L01_0047AB10, arg0);
        if (func_00453D80(&vars->f3D) != 0 && (func_L01_0055D0F8(D_00222C28, (u8 *)vars + 0x2B0, 0.5f) == 0
            || func_00453D20(&vars->f54) != 0)) {
            func_L01_00479FE8(arg0);
            func_0046C6B0(arg0);
            return;
        }
        break;
    }
    arg0->f6A++;
    func_L01_0055BAE8(D_00222C28, arg0->f10, (u8 *)vars + 0x2B0);
}
