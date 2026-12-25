/* Not matching yet: SIZE ours 484 / disc 476 (tools/try_func.py func_L01_005B4CC8 --diff). Not part of the build. */
/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    struct Anim *anim;
} Part;

typedef struct Anim {
    u8 pad0[4];
    struct Frame *frame;
} Anim;

typedef struct Frame {
    u8 pad0[8];
    s32 state;
    f32 rate;
    f32 length;
} Frame;

typedef struct {
    u8 pad0[0xC];
    u8 count;
    u8 pad0D[0x17];
    f32 scale;
    u8 pad28[0x20];
    Part *parts[1];
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
    u8 pad28[8];
    u8 alpha;
    u8 pad31;
    u16 flags32;
    u16 flags34;
    u8 pad36[2];
    u64 color;
    u8 pad40[0x14];
    u8 part;
    u8 pad55[0x1B];
    f32 scale;
    u8 pad74[0x44];
    u8 *parent;
} Moby;

typedef struct {
    u8 pad0[0x38];
    void *script;
    s32 arg;
    u8 pad40[0x1C];
    Moby *moby;
    s32 mode;
    f32 angle;
} Effect;

extern Effect *func_004765F0(Moby *moby);
extern void func_004700C8(Moby *moby, s32 *r, s32 *g, s32 *b);
extern void func_004700B0(Moby *moby, s32 r, s32 g, s32 b);
extern void func_004737F0(Moby *moby, s32 part, f32 time);
extern void func_004844E0(Moby *moby, void *script, s32 arg);

/* Makes copy look like moby (alpha, scale, flags, colour) and hooks it to moby's effect with the
   given mode and angle; also rescales the frame times of its parts from frames to seconds. */
s32 func_L01_005B4CC8(Moby *moby, Moby *copy, s32 mode, f32 angle) {
    Effect *effect;
    Frame *frame;
    s32 r;
    s32 g;
    s32 b;
    s32 i;

    effect = func_004765F0(moby);
    if (effect == 0) {
        return 0;
    }
    copy->alpha = moby->alpha;
    copy->flags32 = moby->flags32;
    copy->flags34 |= 0x100;
    copy->scale *= moby->scale / moby->model->scale;
    copy->parent = (u8 *)moby;
    copy->color = moby->color;
    func_004700C8(moby, &r, &g, &b);
    func_004700B0(copy, r, g, b);
    effect->mode = mode;
    effect->angle = angle;
    effect->moby = copy;
    for (i = 0; i < ((copy != 0 && copy->model != 0) ? copy->model->count : 0); i++) {
        frame = copy->model->parts[i]->anim->frame;
        if (frame != 0) {
            if (copy->model->parts[copy->part]->anim->frame == 0) {
                func_004737F0(copy, i, 0.0f);
            }
            if (frame->state >= 0) {
                frame->state |= 0x80000000;
                frame->rate = fabs_asm(frame->rate / 60.0f);
                frame->length = frame->length / 60.0f;
            }
        }
    }
    func_004844E0(moby, effect->script, effect->arg);
    return 1;
}
