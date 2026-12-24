/* cflags: @divpad -fno-gcse -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[5];
    u8 kind;
} Track;

typedef struct {
    u8 pad00[4];
    Track *f04;
} Sequence;

typedef struct {
    u8 pad00[0x18];
    Sequence *f18;
} Layer;

typedef struct {
    u8 pad00[0x48];
    Layer *layers[1];
} Skeleton;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    Skeleton *f24;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x54 - 0x36];
    u8 layer;
    u8 f55;
    u8 pad56[0xC0 - 0x56];
    vu0_q basis[3];
    f32 angle[2];
    f32 yaw;
    f32 pad;
} Moby;

typedef struct {
    union {
        u64 all;
        struct {
            s32 low;
            s32 high;
        } part;
    } flags;
    u8 pad08[4];
    s32 f0C;
    u8 pad10[0x2C - 0x10];
    f32 f2C;
    u8 pad30[2];
    u8 f32;
    u8 f33;
    u8 pad34;
    u8 f35;
    u8 pad36[0x5C - 0x36];
    Moby *held;
    u8 pad60[0x70 - 0x60];
    s32 time;
    u8 pad74[0xAC - 0x74];
    f32 fAC;
    u8 padB0[0xCC - 0xB0];
    f32 fCC;
    f32 fD0;
    f32 fD4;
    u8 padD8[0xEC - 0xD8];
    s32 fEC;
    u8 padF0[8];
    f32 fF8;
    u8 padFC[0x104 - 0xFC];
    f32 f104;
    s16 f108;
    u8 pad10A[0x120 - 0x10A];
    vu0_q velocity;
    u8 pad130[0x190 - 0x130];
    vu0_q f190;
} Attachment;

extern Attachment *func_004765F0(Moby *);
extern void func_00484F68(Moby *, Attachment *);
extern void func_00486188(Moby *, Attachment *);
extern void func_00483650(Moby *, Attachment *, vu0_q *, f32);
extern void func_00486D58(Moby *);
extern void func_004873E8(Moby *, Attachment *, Moby *);
extern void func_00481100(Moby *, u8, s32);
extern s32 func_00488828(Moby *);
extern vu0_q func_0047AA40(Moby *, vu0_q, const vu0_q *);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern void func_004FDD10(vu0_q *);
extern void func_004861E8(Moby *, Attachment *);
extern void *func_00476628(Moby *);
extern void func_0048D038(void *, vu0_q *);
extern void func_0048EBC0(vu0_q *, vu0_q *);
extern void func_0048DCC8(void *, vu0_q *, vu0_q *);
extern s32 D_0021DDB8;
extern s32 D_00222010[2];

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = make_row(cy * cz, cz * sxsy + cx * sz, -cxsy * cz + sx * sz);
    part->basis[1] = make_row(-cy * sz, cx * cz - sxsy * sz, cz * sx + cxsy * sz);
    part->basis[2] = make_row(sy, -cy * sx, cx * cy);
}

static __inline__ Track *layer_track(Moby *moby) {
    return moby->f24->layers[moby->layer]->f18->f04;
}

static __inline__ void level_out(f32 *angle) {
    angle[0] = 0.0f;
    angle[1] = 0.0f;
}

static __inline__ vu0_q cross(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*b, *a, *b);
}

static __inline__ vu0_q cross_up(const vu0_q *a) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return vu0_cross_xyz(*a, up[0], *a);
}

/* Runs a creature's movement for one frame: its ground check, its animation, its turn and what it carries. */
s32 func_00486E68(Moby *moby) {
    Attachment *data = func_004765F0(moby);

    if (data == 0) {
        return 0;
    }
    if (data->time >= D_0021DDB8) {
        return 0;
    }
    if (data->f33 != 0 && !(data->flags.part.high & 0x100)) {
        func_00484F68(moby, data);
    }
    if ((data->flags.part.high & 0x30) && (moby->f55 & 2)) {
        data->f0C = 1;
    }
    if (data->f32 != 0 && !(data->flags.part.high & 0x100)) {
        func_00486188(moby, data);
    }
    if (data->fEC < D_0021DDB8) {
        func_00483650(moby, data, &moby->position, 0.0f);
    }
    if (data->fF8 > 0.0f || data->fCC > 0.0f || (data->flags.part.high & 0x80000)) {
        func_00486D58(moby);
    }
    if (data->f0C != 0 && !(data->flags.part.high & 0x100) && data->f35 == 0) {
        s32 kind;
        Track *track;

        func_004873E8(moby, data, moby);
        kind = data->f33;
        if (kind != 0 && layer_track(moby)->kind != kind) {
            if (data->held != 0) {
                track = layer_track(data->held);
            } else {
                track = layer_track(moby);
            }
            if (track->kind != kind) {
                func_00481100(moby, data->f33, 1);
            }
        }
    }
    if (!(data->flags.part.low & 0x20000)) {
        if (data->held != 0) {
            moby->yaw = data->fD0;
            data->held->yaw = data->fD4;
        } else {
            moby->yaw = data->fD4;
        }
    }
    if (func_00488828(moby) == 0 && (data->flags.all & 0x10000040000) == 0x40000 && moby->f31 != 0) {
        vu0_q *basis = moby->basis;
        vu0_q step = func_0047AA40(moby, data->velocity, 0);

        moby->basis[0] = func_004FE850(D_00222010, 1.0f, moby->yaw, -(vec_x(step) / data->fAC) * data->f2C);
        moby->basis[1] = cross_up(&moby->basis[0]);
        moby->basis[2] = cross(&moby->basis[0], &moby->basis[1]);
        func_004FDD10(basis);
    } else {
        level_out(moby->angle);
        euler_basis(moby, moby->angle);
    }
    if (moby->flags & 0x8000) {
        moby->basis[1] = vu0_scale_xyz(moby->basis[1], vu0_const_x(0xBF800000));
    }
    if (data->held != 0) {
        func_004861E8(moby, data);
    }
    if ((data->flags.part.low & 8) && (data->flags.all & 0xC0000000000)) {
        void *path = func_00476628(moby);

        if (path != 0) {
            func_0048D038(path, &moby->position);
            func_0048EBC0(&data->f190, &data->f190);
            func_0048DCC8(path, &moby->position, &data->f190);
        } else {
            data->flags.part.low &= ~8;
        }
        data->flags.part.high &= ~0x800;
    }
    if (data->f108 > 0) {
        if (--data->f108 == 0) {
            data->f0C = 1;
            data->f104 = 1.0f;
        }
    }
    data->time = D_0021DDB8;
    data->flags.part.high &= ~0x100000;
    if (data->f35 != 0) {
        data->f35--;
    }
    if (data->fF8 > 0.0f) {
        data->flags.part.high |= 0x80000;
    } else {
        data->flags.part.high &= ~0x80000;
    }
    return 1;
}
