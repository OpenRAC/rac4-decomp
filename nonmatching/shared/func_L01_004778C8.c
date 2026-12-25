/* Not matching yet: SIZE ours 1060 / disc 1068 (tools/try_func.py func_L01_004778C8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    Vec f0[15];
} Curve;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x100];
    Curve f100[10];
    Moby *fA60[10];
    s32 fA88;
    u8 padA8C[0xA98 - 0xA8C];
    s32 fA98;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0;
};

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Size;

extern void func_00472798(vu0_q *, f32, f32);
extern void *func_00476690(void *);
extern vu0_q func_L01_00592048(vu0_q, vu0_q, vu0_q, vu0_q, f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    vu0_q sum;
    vu0_q product;

    product = vu0_square(v);
    sum = vu0_reduce_xyz(product, vu0_ones());
    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* A vector resized to a length. */
static __inline__ vu0_q resize(const vu0_q *v, f32 length) {
    vu0_q out, r, sum;
    vu0_q saved[2];
    s32 bits, q;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum) : : "lo");
    vu0_resize_begin(v, length, vu0_sum_lo_xyz(vu0_square(out), sum), r, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/* Writes a point of a curve. */
static __inline__ void put_node(Vars *vars, s32 i, s32 j, vu0_q v) {
    *(vu0_q *)&vars->f100[i].f0[j] = v;
}

/* Writes w of a point. */
static __inline__ void set_first(Vec *v, f32 w) {
    v->q = vu0_set_w(v->q, vu0_w_float(w));
}

/* Lays ten curves from the moby to its targets, or to random points in front of it. */
void func_L01_004778C8(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 i;
    s32 j;
    s32 acc;

    for (i = 0; i < 10; i++) {
        vu0_q first;
        vu0_q second;
        vu0_q end;
        vu0_q front;
        vu0_q step;
        vu0_q dir;
        vu0_q p0;
        vu0_q p1;
        vu0_q p2;
        vu0_q p3;
        vu0_q point;
        vu0_q last;
        f32 one;
        Vars *curve;
        f32 total = 4.0f;

        func_00472798(&first, total, total);
        if (vu0_lane_z(first) < 0.0f) {
            second = vu0_scale_z(second, vu0_lit_x(-1.0f));
        }
        func_00472798(&second, total, total);
        if (vec_z(second) < 0.0f) {
            second = vu0_scale_z(second, vu0_lit_x(-1.0f));
        }
        front = moby->fC0;
        if (i < vars->fA88 && vars->fA60[i] != 0) {
            Size *size = func_00476690(vars->fA60[i]);

            end = vars->fA60[i]->f10;
            if (size != 0) {
                end = vu0_add_z(end, vu0_load_x(size->f14));
            }
        } else {
            func_00472798(&end, 5.0f, 10.0f);
            end = vu0_scale_z(end, vu0_lit_x(0.333f));
            end = vu0_add_xyz(end, vu0_add_xyz(moby->f10, vu0_scale_xyz(front, vu0_lit_x(15.0f))));
        }
        dir = vu0_sub_xyz(end, moby->f10);
        length_of(dir);
        step = resize(&dir, 0.3f);
        p0 = vu0_add_xyz(moby->f10, step);
        p1 = vu0_add_xyz(vu0_lerp_acc(moby->f10, end, vu0_const_x(0x3EAA7EFA), acc), first);
        p2 = vu0_lerp_acc(moby->f10, end, vu0_const_x(0x3F2A7EFA), acc);
        p3 = vu0_to_quad(end);
        p2 = vu0_add_xyz(p2, second);
        last = p0;
        curve = (Vars *)((u8 *)vars + i * sizeof(Curve));
        *(vu0_q *)&curve->f100[0].f0[0] = last;
        total = 0.0f;
        for (j = 1; j < vars->fA98; j++) {
            f32 t = (f32)j / (f32)(vars->fA98 - 1);

            point = func_L01_00592048(p0, p1, p2, p3, t * t);
            total += length_of(vu0_sub_xyz(point, last));
            *(vu0_q *)&curve->f100[0].f0[j] = point;
            *(vu0_q *)&curve->f100[0].f0[j] = vu0_set_w(point, vu0_w_float(total));
            last = point;
        }
        one = 1.0f;
        *(vu0_q *)&vars->f100[i].f0[0] = vu0_set_w(*(vu0_q *)&vars->f100[i].f0[0], vu0_w_float(one / ((f32 *)&vars->f100[i].f0[vars->fA98 - 1])[3]));
    }
}
