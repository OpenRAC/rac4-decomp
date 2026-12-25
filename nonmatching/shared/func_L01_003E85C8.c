/* Not matching yet: BYTES 138/5524 (98 words differ) (tools/try_func.py func_L01_003E85C8 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf14 */
#include "vu0.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} PlayerOps;

struct Player {
    u8 pad0[0x14];
    PlayerOps *ops;
    u8 pad18[0xA0 - 0x18];
    vu0_q pos;
    u8 padB0[0x266D - 0xB0];
    u8 active;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    void *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 pad;
    s32 id;
    u8 pad2F18[0x31F0 - 0x2F18];
};

typedef struct {
    vu0_q vel;
    vu0_q f10;
    u8 f20;
    u8 pad21;
    u8 f22;
    s32 f23_pad;
} PVarsHead;

typedef struct {
    vu0_q vel;
    vu0_q f10;
    u8 f20;
    u8 pad21;
    u8 f22;
    u8 timer;
    s32 f24;
    f32 f28;
    s32 f2C;
    u8 pad30[8];
    s32 f38;
    Player *owner;
    s32 state;
    s32 team;
    s32 f48;
    u8 pad4C[4];
    vu0_q f50;
} PVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x32 - 0x21];
    s16 f32;
    u16 f34;
    u8 pad36[0xAC - 0x36];
    PVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
    u8 flags;
    u8 padBF[0xC0 - 0xBF];
    vu0_q mtx[3];
} Moby;

typedef struct {
    vu0_q vec;
    s32 source;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 classId;
    f32 damage;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Hit;

typedef struct {
    f32 f[14];
} WeaponData;

typedef struct {
    s32 f0;
    u8 pad4[0x2F0 - 4];
    s32 f2F0;
} Target;

typedef struct {
    vu0_q pos;
    u8 pad10[0x20 - 0x10];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x40 - 0x30];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} Camera;

typedef struct {
    u8 pad0[0x104];
    s32 f104[20];
    s32 f154[20];
    u8 pad1A4[0x2A0 - 0x1A4];
} PlayerStat;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
} CollHit;

typedef struct {
    u8 pad0[0x5C];
    u8 *f5C;
} PartTable;

typedef struct {
    u8 pad0[2];
    u8 f2;
} Part;

extern s32 *D_0021DDA4[1];
extern s32 D_0021E824[1];
extern Player *D_0021E808;
extern Player D_L01_00368F60[];
extern Player *D_003660F8[10];
extern Moby *D_00247800[];
extern Camera D_00230280[];
extern vu0_q D_002301C0[1];
extern s32 D_L01_00222B50[2];
extern s32 D_002239D0;
extern s32 D_00222A98;
extern CollHit D_00242340;
extern u8 *D_00298958[];
extern PlayerStat D_0021B480[];
extern u32 D_00220628;
extern s32 D_00220620;
extern f32 D_L01_00220990;

extern int func_0047BDC0(vu0_q, f32, f32 *);
extern void func_L01_003E7FC8(Moby *, vu0_q *);
extern void func_L01_003E7D58(Moby *, vu0_q, vu0_q);
extern f32 func_004725D8(f32, f32);
extern void func_L01_003E7B78(vu0_q);
extern vu0_q func_L01_00652B40(void *, vu0_q, vu0_q, s32);
extern f32 func_00472690(void);
extern void func_004534A0(vu0_q *, vu0_q *, vu0_q *);
extern void func_L01_003E7A00(vu0_q, vu0_q, s32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_00453B10(f32, f32);
extern s32 func_0047ED10(s32);
extern s32 func_00472590(s32, s32);
extern void func_L01_005D2798(vu0_q *, vu0_q *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_004932F0(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *func_00494210(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void func_L01_003E9CA0(Moby *);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);
extern void *func_L00_00617B48(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_L01_003E9B60(void *);
extern void func_L01_003E7850(void *);
extern s32 func_0054A788(const u8 *, s32, s32);
extern s32 func_L00_00701450(s32);
extern void func_004EE000(s32);
extern s32 func_L00_005A7230(void *, f32, s32, void *, s32);
extern void func_004EE150(void);
extern void *func_00476690(void *);
extern void func_L00_005F1778(void *, void *, s32);
extern s32 func_L00_005E8130(void *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 func_00548478(s32, s32, s32, s32);
extern f32 func_L01_0063AEE8(void *, s32, f32, f32, f32);
extern Target *func_005112C8(void *);
extern void func_004742B0(void *, void *, s32, vu0_q, f32);
extern void *func_00548D28(s32, s32);
extern s16 func_0054A7E0(u8 *, s32);
extern void func_00474488(void *, Hit *);
extern s32 func_004534D0(s32 *);
extern void func_00473A88(void *, s32, s32);
extern s32 func_00453568(void *);
extern void func_0046BDD0(void *);

/* A vector in the xy plane from its length and the sine and cosine of its angle. */
static __inline__ vu0_q from_angle(f32 length, vu0_q lanes) {
    f32 r[2];
    r[0] = vec_x(lanes);
    r[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_pack(vu0_pair_floats(r[1] * length, r[0] * length), vu0_pair_const(0, 0));
}

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ void set(vu0_q *v, vu0_q x) {
    *v = x;
}

/* The unit vector, zero for a zero vector. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;
    vu0_q saved[2];
    vu0_q sum;
    s32 bits;

    r = v;
    sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);
    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
    vu0_start_unit(sum, &saved[0]);
    if (bits) {
        *unit = vu0_apply_unit_xyz(unit);
    } else {
        vu0_q zero;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        saved[1] = zero;
        r = zero;
    }
    return r;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q sum = vu0_reduce_xyz(vu0_square(v), ones);
    saved[1] = vu0_sqrt_slot_x(sum, &saved[0]);
    return vu0_read_x(saved[1]);
}

static __inline__ f32 dist(vu0_q a, vu0_q b) {
    return length(vu0_sub_xyz(a, b));
}

/* The quaternion of a turn about an axis, from half the angle. */
static __inline__ vu0_q quat(vu0_q axis, vu0_q zero, vu0_q sc) {
    return vu0_sub_y_w(vu0_scale_xyz(axis, sc), zero, sc);
}

static __inline__ vu0_q turn(vu0_q a, vu0_q b) {
    vu0_q *pa = &a;
    vu0_q *pb = &b;
    vu0_q out;
    func_004534A0(&out, pa, pb);
    return out;
}

static __inline__ s32 farther(f32 a, f32 b) {
    s32 r = 1;
    if (!(b < a))
        r = 0;
    return (u8)r;
}

static __inline__ s32 third(f32 d, s16 r) { s32 n = 1; if (!(d < (f32)r / 3.0f)) n = 0; return (u8)n; }
/* A random number between two limits, never below the lower. */
static __inline__ f32 roll(f32 lo, f32 hi) {
    f32 r = func_00472630(lo, hi);
    return r < lo ? lo : r;
}

static __inline__ s32 first_time(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

static __inline__ Target *target_of(Moby *m) {
    Target *t = func_005112C8(m);
    if (t == 0)
        return 0;
    if ((t->f0 & D_00220628) >> D_00220620)
        t = 0;
    return t;
}

static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ s32 id_of(s32 index) {
    if (index >= 0) {
        Player *player = D_003660F8[index];
        if (player != 0)
            return player->id;
        return -1;
    }
    return -1;
}

static __inline__ s32 hits(vu0_q *center, s32 index, Moby *moby, f32 range) {
    s32 count;
    func_004EE000(id_of(index));
    count = func_L00_005A7230(center, range, 0, moby, 0);
    func_004EE150();
    return count;
}

/* One more shot of a weapon that hit something, and one that did not; only for the first two players. */
static __inline__ void count_hits(s32 player, s32 kind) {
    if (player < 2) {
        D_0021B480[player].f104[kind]++;
    }
}

static __inline__ void count_misses(s32 player, s32 kind) {
    if (player < 2) {
        D_0021B480[player].f154[kind]++;
    }
}

static __inline__ vu0_q away(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

void func_L01_003E85C8(Moby *moby) {
    PVars *p = moby->pvars;
    Player *owner = p->owner;
    Player *pl;
    s32 vf15;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        p->f24 = 20;
        p->f28 = 0.6666667f;
        p->f2C = 127;
        p->timer = 40;
        p->state = func_0047BDC0(moby->pos, (f32)moby->f32, 0);
        if (p->state == 0)
            p->state = 1;
        if (p->state == 1) {
            s32 i;
            Player *q;
            pl = D_L01_00368F60;
            for (i = 0, q = pl; i < *D_0021DDA4[0]; i++, q = &pl[i]) {
                if (p->owner == q) {
                    p->state = 3;
                } else if (p->state != 3) {
                    if (D_0021E824[0] == 1 || farther(dist(q->pos, moby->pos), (f32)moby->f32 * 0.5f))
                        p->state = 0;
                }
            }
        }
        if (p->state == -1) {
            s32 i;
            Player *q;
            pl = D_L01_00368F60;
            for (i = 0, q = pl; i < *D_0021DDA4[0]; i++, q = &pl[i]) {
                if (p->owner == q) {
                    p->state = 3;
                } else if (p->state != 3) {
                    if (third(dist(q->pos, moby->pos), moby->f32)) p->state = 0;
                }
            }
        }
        if (p->state == 3)
            p->state = 1;
        if (p->f20 != 0 && p->state != -1) {
            vu0_q *pos = &moby->pos;
            vu0_q zero4;
            vu0_q r;
            vu0_q out;
            vu0_q vel;
            s32 i;
            s32 n;

            f32 angle;
            s32 count;
            s32 color;
            s32 color2;
            s32 c0;
            s32 c1;
            s32 c2;
            s32 c3;

            if (p->state == 1 && p->f48 == 0)
                func_L01_003E7FC8(moby, pos);
            func_L01_003E7D58(moby, (vu0_q)0, p->vel);
            n = (p->state == 1) ? 7 : 3;
            for (i = 0; i < n; i++) {
                vu0_q t;
                vu0_q *mtx = moby->mtx;
                f32 f = func_004725D8(0.0f, 5.0f);
                t = vu0_add_xyz(moby->pos, vu0_scale_xyz(mtx[0], vu0_float_x(f)));
                f = func_004725D8(0.0f, 5.0f);
                func_L01_003E7B78(vu0_add_xyz(t, vu0_scale_xyz(mtx[1], vu0_float_x(f))));
            }
            r = func_L01_00652B40(&D_002239D0, p->vel, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0)), 1);
            {
                f32 half = func_00472690() * 0.5f;
                out = turn(r, quat(p->vel, vu0_clear(), vu0_from_quad(vu0_call_c60(half, vf15))));
            }
            p->f10 = out;
            if (p->state == 1)
                func_L01_003E7A00(moby->pos, out, p->team == 2);
            angle = func_004539F0(vec_x(D_00230280[0].pos) - vec_x(moby->pos), vec_y(D_00230280[0].pos) - vec_y(moby->pos));
            count = (p->state == 1) ? 75 : 25;
            if (p->f48)
                count = 0;
            for (i = 0; i < count; i++) {
                f32 a;
                f32 speed;
                f32 s;
                f32 g;
                s32 life;

                color = 0x3F8080FF;
                color2 = 0x008080FF;
                a = func_00453B10(angle, func_00472630(0.0f, 2.268928f));
                speed = func_004725D8(18.0f, 27.0f) * (1.0f / 60.0f);
                set(&vel, copy_xyz(vel, from_angle(speed, vu0_call_c60(a, vf15))));
                {
                    f32 z = func_004725D8(0.0f, 14.0f) * (1.0f / 60.0f);
                    set(&vel, vu0_set_z(vel, vu0_float_x(z)));
                }
                if (p->team == 2) {
                    color = func_0047ED10(63);
                    color2 = color & 0xFFFFFF;
                }
                s = func_004725D8(0.8f, 1.2f);
                g = (p->state == 1) ? 2.5f : 3.5f;
                life = func_00472590(25, 35);
                func_L01_005D2798(pos, &vel, 30, 0.04f, s, 2.7f, g, color, color2, life, 0);
            }
            c0 = 0xBF204060;
            c1 = 0xC0FFFFFF;
            c2 = 0x46787878;
            c3 = 0x2D787878;
            if (p->team == 2) {
                c0 = func_0047ED10(191);
                c1 = func_0047ED10(224);
                c2 = func_0047ED10(70);
                c3 = func_0047ED10(45);
            }
            func_004932F0(pos, 0x1C, 23.1f, 0.1f, c0, 2, 1, *(vu0_q *)D_L01_00222B50, 0.0f, 1);
            func_004932F0(pos, 0x1C, 16.5f, 0.1f, c0, 2, -1, *(vu0_q *)D_L01_00222B50, 0.0f, 1);
            func_004932F0(pos, 0x1C, 11.55f, 0.1f, c1, 2, 1, *(vu0_q *)D_L01_00222B50, 0.0f, 1);
            func_004932F0(pos, 0x1C, 8.25f, 0.1f, c1, 2, -1, *(vu0_q *)D_L01_00222B50, 0.0f, 1);
            func_00494210(pos, 0x28, 3.96f, 2.8f, c2, 2, 2, (vu0_q *)D_L01_00222B50, 0, 2, 6, 1);
            func_00494210(pos, 0x28, 7.4800005f, 2.8f, c2, 2, -1, (vu0_q *)D_L01_00222B50, 1, 2, 6, 1);
            func_00494210(pos, 0x28, 8.8f, 6.0f, c3, 2, 1, (vu0_q *)D_L01_00222B50, 1, 2, 6, 1);
            if (p->state == 1 && p->f48 == 0)
                func_L01_003E9CA0(moby);
            n = (p->state == 1) ? 100 : 30;
            for (i = 0; i < n; i++) {
                vu0_q v;
                vu0_q v2;
                struct { vu0_q q; } dst;
                vu0_q *mtx = moby->mtx;
                f32 h;
                f32 a;
                f32 speed;
                f32 g;
                s32 color3;
                Part *part;

                h = heading(D_0021E808->pos, D_002301C0[0]);
                roll(1.0f, 2.0f);
                func_004EA1C8(pos, &v, 0);
                v = vu0_resize_copy(v, -0.65f);
                dst.q = vu0_add_xyz(moby->pos, v);
                g = 15.0f;
                if (p->f48 != 0)
                    g = 7.5f;
                a = func_00453B10(h, func_00472630(0.0f, -6.2831855f));
                speed = g * (1.0f / 60.0f);
                set(&v2, copy_xyz(v2, from_angle(speed, vu0_call_c60(a, vf15))));
                if (p->f48 != 0) {
                    f32 f = func_00472630(0.0f, 1.0f / 24.0f);
                    set(&v2, vu0_add_xyz(v2, vu0_scale_xyz(mtx[2], vu0_float_x(f))));
                }
                color3 = 0x4080FF;
                if (p->team == 2)
                    color3 = func_0047ED10(0);
                part = func_L00_00617B48(&dst.q, &v2, func_00472590(20, 40), color3, func_00472590(-2, -4), 0x70, 0, 0, p->state == 1 ? 168000.0f : 294000.0f, p->state == 1 ? 252000.02f : 420000.0f, 0.0f);
                if (part != 0)
                    part->f2 = *D_00298958[23];
            }
        }
        func_004493E8(&D_00222A98, func_L01_003E9B60, moby);
        {
            s32 i;
            for (i = 0, pl = D_003660F8[0]; i < 10; pl = D_003660F8[++i]) {
            if (pl != 0 && pl->active != 0 && p->f48 == 0 && dist(pl->pos, moby->pos) < 15.0f) {
                D_00230280[pl->ops->f4C(pl)].f20 = 0.45f;
                D_00230280[pl->ops->f4C(pl)].f28 = 40;
                D_00230280[pl->ops->f4C(pl)].f2C = 0;
                D_00230280[pl->ops->f4C(pl)].f40 = 0.15f;
                D_00230280[pl->ops->f4C(pl)].f48 = 25;
                D_00230280[pl->ops->f4C(pl)].f2C = 0;
            }
            }
        }
        /* fall through */
    case 1: {
        struct { vu0_q q; } src;
        f32 range;
        s32 level;
        s32 count;

        src.q = vu0_resize_copy(p->f50, (1.0f - (f32)p->f24 / 20.0f) * 10.0f);
        src.q = vu0_add_xyz(src.q, moby->pos);
        range = 7.0f;
        level = func_0054A788(p->owner->inventory, 7, 5);
        if (level > 0) {
            WeaponData w = *(WeaponData *)func_L00_00701450(5);
            range = w.f[6] * (f32)level + 7.0f;
        }
        if (p->team != 0)
            range *= 1.25f;
        if (D_0021E824[0] == 1)
            func_004EE000(owner->id);
        if (first_time(&moby->flags)) {
            count = hits(&src.q, p->owner->pad, moby, range);
        } else {
            count = 0;
        }
        {
            s32 i;
            for (i = 0; i < count; i++) {
                Moby *m = D_00247800[i];
                vu0_q hitpos;
                vu0_q *at;
                vu0_q dir;
                struct { vu0_q q; } d;
                vu0_q point;
                f32 damage;
                s32 cls;
                s32 level2;

                if (func_00476690(m) == 0 && !(D_00247800[i]->f34 & 0x4000))
                    continue;
                if ((p->owner == 0 || D_00247800[i] == p->owner->moby) && D_00247800[i]->classId != 0x1068)
                    continue;
                if (D_00247800[i]->classId == 0xA5A)
                    continue;
                at = &hitpos;
                func_L00_005F1778(D_00247800[i], at, 0);
                dir = unit(p->f50);
                d.q = vu0_sub_xyz(vu0_from_quad(moby->pos), dir);
                cls = D_00247800[i]->classId;
                if (cls != 0x1E41) {
                    if (cls != 0x20C4) {
                        if (fabs_asm(vec_z(moby->pos) - vu0_lane_z(*(vu0_q *)&D_00247800[i]->pos)) > 4.0f)
                            continue;
                    }
                }
                if (cls != 0x20C4 && cls != 0x2008) {
                    s32 blocked = func_L00_005E8130(D_00247800[i]) != 0;
                    s32 seen = func_00441088(&d.q, &hitpos, 2, 0, 0) != 0;
                    if (seen && D_00242340.moby == D_00247800[i]) {
                        seen = 0;
                        hitpos = D_00242340.point;
                    }
                    if (!blocked && seen)
                        continue;
                }
                point = unit(away(d.q, hitpos));
                {
                    vu0_q aim = point;
                    if (D_0021E824[0] == 1 || p->owner == 0) {
                        damage = func_L01_0063AEE8(owner, 7, range, dist(hitpos, d.q), 0.0f);
                    } else {
                        damage = func_00548478((s32)p->owner->inventory, 7, 1, 1);
                    }
                    if (D_0021E824[0] == 1) {
                        Target *t = target_of(D_00247800[i]);
                        if (t != 0 && t->f2F0 == 0 && ((f32 *)&D_00247800[i]->pos)[2] - ((f32 *)&moby->pos)[2] > 0.5f)
                            damage *= 0.2f;
                    }
                    if (damage <= 0.0f)
                        continue;
                    if (p->owner != 0 && p->f22 == 0)
                        continue;
                    {
                    Hit hit;
                    vu0_q raw;
                    func_004742B0(&hit, moby, 0x81801, aim, damage);
                    set(&hit.vec, aim);
                    hit.vec = vu0_set_w(hit.vec, vu0_w_bits(0x45AFDF66));
                hit.f18 = 5;
                hit.f20 = 1;
                hit.f19 = ((u8 *)func_00548D28(7, 0))[0x2F];
                if (D_0021E824[0] == 1)
                    hit.f19 = 3;
                hit.classId = D_00247800[i]->classId;
                hit.f28 = p->f38;
                if (func_0054A7E0(p->owner->inventory, 7) == 3)
                    hit.flags |= 0x800000;
                if (func_0054A7E0(p->owner->inventory, 7) == 7)
                    hit.flags |= 0x80;
                if (func_0054A7E0(p->owner->inventory, 7) == 8)
                    hit.flags |= 0x40;
                if (func_0054A7E0(p->owner->inventory, 7) == 6)
                    hit.flags |= 0x100;
                if (func_0054A7E0(p->owner->inventory, 7) == 5)
                    hit.flags |= 0x400;
                level2 = func_0054A788(p->owner->inventory, 7, 4);
                if (level2 > 0) {
                    hit.flags |= 0x20;
                    hit.f19 += level2;
                    hit.vec = vu0_scale_xyz(hit.vec, vu0_float_x((f32)level2 * D_L01_00220990 + 1.0f));
                }
                if (p->team != 0)
                    hit.flags |= 0x2000000;
                func_00474488(D_00247800[i], &hit);
                }
                }
            }
        }
        {
            s32 mode = D_0021E824[0];
            if (mode == 1)
                func_004EE150();
            if (mode != 1 || D_0021E824[0] != 1) {
                if (count != 0) {
                    count_hits(p->owner->pad, 7);
                } else {
                    count_misses(p->owner->pad, 4);
                }
            }
        }
        if (func_004534D0(&p->f24))
            func_00473A88(moby, 2, -1);
    }
        /* fall through */
    case 2:
        func_004493E8(&D_00222A98, func_L01_003E7850, moby);
        if (func_00453568(&p->timer))
            func_00473A88(moby, 3, -1);
        break;
    case 3:
        func_0046BDD0(moby);
        break;
    }
}
