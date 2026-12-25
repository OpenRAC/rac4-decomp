/* Not matching yet: BYTES 48/820 (16 words differ) (tools/try_func.py func_L41_0043A960 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[0x17];
    f32 f24;
} MobyClass;

typedef struct Moby Moby;

typedef struct {
    s32 slot;
    Moby *item;
    u8 pad8[0x1C];
    f32 offset[3];
    u8 pad30[0x10];
    f32 scale;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    MobyClass *model;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad36[0x2E];
    u8 f64;
    u8 f65;
    u8 pad66[0xA];
    f32 size;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[0x24];
    vu0_q up;
    f32 fF0;
    f32 pitch;
    f32 yaw;
};

typedef struct {
    u8 pad0[0x20];
    s16 model;
} Item;

extern s32 func_L41_0043A338(void *);
extern s32 func_L41_0043A5A8(s32);
extern s32 func_00546A20(s32);
extern void *func_00548D28(s32, s32);
extern s32 func_L41_0043A328(void *);
extern Moby *func_0046B930(s32, s32);
extern f32 func_004539F0(f32, f32);
extern void func_00473868(void *, s32, s32, f32);
extern void func_004706F0(void *);
extern void func_L41_0043A858(void *);
extern void func_00473A88(void *, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

static __inline__ void scale_to(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

static __inline__ void scale_from(vu0_q *out, const vu0_q *v, f32 length) {
    *out = vu0_resize_at(v, length);
}

static __inline__ void add_to(vu0_q *v, const vu0_q *w) {
    *v = vu0_add_xyz(*v, *w);
}

/* The model an item stand has to show, or -1. */
static __inline__ s32 item_model(Moby *moby, Vars *vars) {
    s32 model = -1;

    if (func_L41_0043A338(moby) == 0) {
        s32 item = func_L41_0043A5A8(vars->slot);

        if (item != 0 && func_00546A20(item) != 0) {
            if (item == 0x11) {
                model = 0x1B0C;
            } else {
                model = ((Item *)func_00548D28(item, 0))->model;
            }
        }
    }
    return model;
}

static __inline__ Moby *spawn(s32 model) {
    if (model == 0x2106) {
        return func_0046B930(0x2106, 0x600);
    }
    return func_0046B930(model, 0);
}

/* Puts the item of a stand above it, turned the way its offset points, and moves the stand to its next state. */
void func_L41_0043A960(Moby *moby) {
    Vars *vars = moby->vars;
    s32 model = item_model(moby, vars);
    vu0_q offset;
    Moby *item;

    if (model != -1) {
        if (vars->item == 0) {
            offset = moby->up;
            offset = vu0_resize_at(&offset, 0.75f);
            if (func_L41_0043A338(moby) == 0 && func_L41_0043A328(moby) != 0) {
                item = spawn(model);
                if (item != 0) {
                    vu0_q raw, v;

                    item->f30 = 0;
                    item->f32 = 0x40;
                    item->f31 = 1;
                    item->flags |= 2;
                    item->f64 = 0;
                    item->f65 = 10;
                    item->parent = moby;
                    item->position = moby->position;
                    {
                        f32 *by = vars->offset;

                        raw = join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0));
                    }
                    v = vu0_copy(raw);
                    if (length2(raw) > 0.0f) {
                        item->pitch = func_004539F0(vec_z(raw), length_xy(raw));
                        item->yaw = func_004539F0(vec_x(v), vec_y(v));
                        offset = vu0_resize_at(&v, 0.75f);
                    }
                    item->position = vu0_add_xyz(item->position, offset);
                    if (model != 0x1B0C) {
                        item->pitch += -1.5707964f;
                    }
                    item->size = (item->model->f24 + item->model->f24) * vars->scale;
                    if (item->model->fC >= 2) {
                        func_00473868(item, 1, 0, 0.0f);
                    }
                    func_004706F0(item);
                    vars->item = item;
                    func_L41_0043A858(moby);
                }
            }
        }
        func_00473A88(moby, 1, -1);
    }
}
