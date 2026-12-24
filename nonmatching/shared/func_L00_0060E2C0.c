/* Not matching yet: SIZE ours 388 / disc 380 (tools/try_func.py func_L00_0060E2C0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf7 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
} Moby;

typedef struct {
    Moby *moby;
} Data;

typedef struct {
    u8 pad0[0xA];
    s16 life;
    u8 padC[4];
    vu0_q head;
    vu0_q tail;
    Data data;
} Effect;

extern s32 D_0021EE80;
extern s32 D_0021EE84;
extern s32 func_00453508(s16 *);
extern void func_00490AC8(void *);

static __inline__ f32 len_of(vu0_q *saved, vu0_q *second, vu0_q d) {
    vu0_q root = vu0_sqrt_x(saved, vu0_dot_xyz(d, d));
    *second = root;
    return vu0_read_x(root);
}

// Pull both ends of the streak toward its moby; free it when they meet.
void func_L00_0060E2C0(Effect *effect) {
    Data *data = &effect->data;
    union { vu0_q v; f32 f[4]; } saved, second;
    vu0_q *h = &effect->head;
    vu0_q *t = &effect->tail;
    vu0_q target, head, tail;
    u8 done;

    if (data->moby == 0 || data->moby->state == 0xFE || data->moby->state == 0xFD || func_00453508(&effect->life)) {
        func_00490AC8(effect);
        return;
    }
    done = 0;
    head = *h;
    target = data->moby->position;
    head = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(target, head), vu0_scalar(D_0021EE80)), target);
    *h = head;
    tail = *t;
    target = data->moby->position;
    tail = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(target, tail), vu0_scalar(D_0021EE84)), target);
    *t = tail;
    if (len_of(&saved.v, &second.v, vu0_sub_xyz(head, tail)) < 0.1f) {
        done = 1;
    } else if (len_of(&saved.v, &second.v, vu0_sub_xyz(*h, data->moby->position)) < 1.0f) {
        done = 1;
    }
    if (done) {
        func_00490AC8(effect);
    }
}
