/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xBE - 0x20];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0000[0x2EF0];
    Moby *moby;
} Hero;

typedef struct {
    vu0_q vel;
    Moby *owner;
    f32 end_size;
    f32 start_size;
    u8 alpha;
    u8 damage;
    u8 spawn;
} Fire;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u32 color;
    u8 f8;
    u8 f9;
    s16 timer;
    f32 size;
    vu0_q pos;
    Fire fire;
} Particle;

extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_00477B90(f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern Particle *func_L00_0061B1E0(Moby *, vu0_q *, vu0_q *, u32, f32, s32, u8, u8, u8, f32, f32);
extern s32 func_L00_005A7230(vu0_q *, f32, s32, Moby *, void *);
extern void func_00474580(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
u8 D_0021EDF8 = 10;
s32 D_0021EDF4 = 7;
s32 D_0021EDF0 = 0x14;
s32 D_0021EDEC = 10;
f32 D_0021EDE8 = 45.0f;
f32 D_0021EDE4 = 0.4f;
f32 D_0021EDE0 = 0.5f;
extern s32 D_00222290[2];
extern s32 D_00223120[2];
extern Moby *D_00244000[];
extern Hero *D_00343E78[];

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Moves and fades a flame: it bounces off its floor, sheds smoke and smaller flames, and burns the heroes it touches.
 * A smaller flame starts at a random offset: the position stored first is replaced by it. */
void func_L00_0061B358(Particle *p) {
    Fire *fire;
    f32 rate, life, radius;
    u32 alpha;
    vu0_q vel;
    f32 low, fall;

    if (func_00453508(&p->timer)) {
        func_00490AC8(p);
        return;
    }
    fire = &p->fire;
    p->f8 += D_0021EDF8;
    rate = vu0_lane_w(p->pos);
    life = p->timer * rate;
    alpha = (u8)(s32)(fire->alpha * life);
    p->color = (p->color & 0xFFFFFF) | (alpha << 24);
    p->size = fire->start_size + (fire->end_size - fire->start_size) * life;
    radius = p->size / 500000.0f;
    vel = fire->vel;
    low = vec_w(vel);
    fall = vec_z(vel);
    if (low > 0.0f && fall < 0.0f) {
        f32 floor = low + radius;
        f32 rise = floor - fall;

        if (fall * 5.0f < rise) {
            fire->vel = vu0_set_z(vel, vu0_float_x(rise / 5.0f));
        }
        p->pos = vu0_add_xyz(p->pos, fire->vel);
        p->pos = max_z(p->pos, vu0_float_x(floor));
    } else {
        vu0_q step = fire->vel;

        p->pos = vu0_add_xyz(p->pos, step);
    }
    if (fire->spawn != 0 && func_00472560(fire->spawn) == 0) {
        Particle *child;

        if (func_00472560(D_0021EDF4) == 0) {
            vu0_q up = vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(radius * 0.16666667f));

            child = func_L00_0061B1E0(fire->owner, &p->pos, &up, ((s32)(life * 64.0f) << 24) | 0x202020, 0.0f, 0x28, 0, 0, 1, p->size, p->size * 0.8f);
            if (child != 0) {
                child->f3 = 0x44;
            }
        } else {
            vu0_q start, way;
            f32 speed, heading, yaw, pitch;
            s32 time;

            start = p->pos;
            start = func_00477B90(radius);
            speed = D_0021EDE4 * radius;
            heading = func_004539F0(vec_x(fire->vel), vec_y(fire->vel));
            yaw = func_00453B10(heading, func_004725D8(-(D_0021EDE8 * 0.017453292f), D_0021EDE8 * 0.017453292f));
            pitch = func_004539F0(length_xy(fire->vel), vu0_lane_z(fire->vel));
            pitch = func_00453B10(pitch, func_004725D8(0.0f, D_0021EDE8 * 0.017453292f));
            way = func_004FE850(D_00223120, speed, yaw, pitch);
            time = func_00472590(D_0021EDEC, D_0021EDF0);
            child = func_L00_0061B1E0(fire->owner, &start, &way, p->color, 0.0f, time, 0, 0, 0, p->size, p->size * D_0021EDE0);
            if (child != 0) {
                child->f2 = p->f2;
            }
        }
    }
    if (fire->damage != 0 && alpha >= 15) {
        s32 count = func_L00_005A7230(&p->pos, radius, 1, fire->owner, 0);
        s32 i, j;

        for (i = 0; i < count; i++) {
            Hero *hero;
            Moby **hit = &D_00244000[i];

            for (j = 0, hero = D_00343E78[0]; j < 10; j++, hero = D_00343E78[j]) {
                if (hero != 0 && *hit == hero->moby) {
                    func_00474580(*hit, fire->owner, 1, (*hit)->pos, *(vu0_q *)D_00222290, (f32)fire->damage);
                    fire->owner->fBE |= 4;
                }
            }
        }
    }
    p->pos = vu0_set_w(p->pos, vu0_w_float(rate));
}
