/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
} Object;

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    f32 f10;
    f32 f14;
    u8 pad18[4];
    s32 f1C;
    u8 pad20[0x12];
    u8 f32;
    u8 pad33[3];
    u16 f36;
    u8 pad38[0x54 - 0x38];
    Object *f54;
    u8 pad58[4];
    Object *f5C;
    u8 pad60[0x78 - 0x60];
    f32 f78;
    u8 pad7C[0xE0 - 0x7C];
    f32 fE0;
    f32 fE4;
    s32 fE8;
    s32 fEC;
    u8 padF0[4];
    s32 fF4;
    f32 fF8;
    s32 fFC;
    u8 pad100[0x40];
    vu0_q f140;
    u8 pad150[0x20];
    vu0_q f170;
    vu0_q f180;
} Ground;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
    u8 pad1C[4];
    vu0_q f20;
    u8 pad30[0x10];
    vu0_q f40;
} Hit;

extern Hit D_00239740;
extern s32 D_0021DDB8;
extern s32 func_00483368(void *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00445488(void);
extern f32 func_004539F0(f32, f32);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

static __inline__ f32 slope(vu0_q normal) {
    return func_004539F0(vec_z(normal), length_xy(normal));
}

static __inline__ vu0_q *hit_point(void) {
    return &D_00239740.f20;
}

static __inline__ vu0_q *hit_normal(void) {
    return &D_00239740.f40;
}

static __inline__ Object *hit_object(void) {
    return D_00239740.f18;
}

static __inline__ vu0_q up_axis(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

/* Keeps the height, object and slope of the last hit. */
static __inline__ void set_ground(Ground *m) {
    m->fE4 = vu0_lane_z(*hit_point());
    m->f54 = hit_object();
    m->fE0 = slope(*hit_normal());
    m->f140 = *hit_normal();
}

static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    x = x > high ? high : x;
    return x < low ? low : x;
}

/* Keeps the last hit and how deep it lies in the reach around the point: 1 at its centre, 0 at its edge. */
static __inline__ void set_depth(Ground *m, f32 z, vu0_q *pos) {
    m->fF8 = 1.0f - fabs_asm(z - (vu0_lane_z(*pos) + m->f78)) / m->f78;
    m->f180 = *hit_normal();
    m->f170 = *hit_point();
    m->fF8 = clamp(m->fF8, 0.0f, 1.0f);
}

/* A collision mask with a kind of surface in its second byte. */
static __inline__ s32 pick(s32 mask, s32 kind) {
    return mask | (kind << 8);
}

/* Finds the ground, or the liquid over it, below a point and stores its height, slope and object. */
void func_00483650(void *self, Ground *m, vu0_q *pos, f32 height) {
    vu0_q start, end;
    s32 mask;
    s32 solid;

    start = *pos;
    start = vu0_add_z(start, vu0_float_x(m->f10 + 0.1f));
    if (height <= 0.0f) {
        if (m->fF4 > 0 || func_00483368(self)) {
            height = m->f14 + 16.0f;
        } else {
            height = m->f14 + 2.0f;
        }
    }
    end = *pos;
    end = vu0_sub_z(end, vu0_float_x(height));
    mask = 4;
    if (m->f32 >= 3) {
        if (m->f0 & 0x4000) {
            mask |= 0x10;
        }
    } else if (m->f0 & 0x2000) {
        mask |= 0x10;
    }
    if (m->f0 & 0x200) {
        mask |= 2;
    }
    solid = 0;
    if (m->f5C != 0) {
        solid = m->f5C->f98 != 0;
    }
    if (solid) {
        m->f5C->f98 = 0;
    }
    m->f36++;
    m->f54 = 0;
    m->fE8 = -1;
    m->fF8 = 0.0f;
    if (func_00441088(&start, &end, mask, self, 0)) {
        s32 kind = func_00445488();

        m->fE8 = kind;
        if ((m->f0 & 0x1000) && kind >= 0 && ((m->f1C >> kind) & 1)) {
            m->fFC = kind;
            set_depth(m, vu0_lane_z(*hit_point()), pos);
            m->f36++;
            if (func_00441088(&start, &end, pick(mask | 0x20, kind), self, 0)) {
                set_ground(m);
            } else {
                m->f54 = 0;
                m->fE0 = 0.0f;
                m->fE4 = vu0_load_f((f32 *)&m->f170 + 2) - 0.2f;
                m->f140 = up_axis();
            }
        } else if (m->fE8 == 14) {
            set_ground(m);
            m->fFC = m->fE8;
            set_depth(m, m->fE4 + 0.2f, pos);
            m->f170 = vu0_add_z(m->f170, vu0_const_x(0x3E4CCCCD));
        } else {
            set_ground(m);
            m->fFC = -1;
            m->fF8 = 0.0f;
        }
    } else {
        m->f140 = 0;
        m->fE4 = 0.0f;
        m->f54 = 0;
        m->fE8 = -1;
        m->fFC = -1;
        m->fE0 = 0.0f;
        m->fF8 = 0.0f;
    }
    if (solid) {
        m->f5C->f98 = m->f5C->f24->f10;
    }
    m->fEC = D_0021DDB8;
}
