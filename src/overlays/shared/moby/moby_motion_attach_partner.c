/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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
} MotionData;

extern MotionData *moby_get_motion_vars(Moby *moby);
extern void moby_get_rgb(Moby *moby, s32 *r, s32 *g, s32 *b);
extern void moby_set_rgb(Moby *moby, s32 r, s32 g, s32 b);
extern void moby_set_anim_frame(Moby *moby, s32 part, f32 time);
extern void moby_motion_set_anim_sets(Moby *moby, void *script, s32 arg);

/* Makes copy look like moby (alpha, scale, flags, colour) and hooks it to moby's effect with the
   given mode and angle; also turns the frame times of its parts from frames into seconds, once: the top
   bit of state marks a frame that is done. */
s32 moby_motion_attach_partner(Moby *moby, Moby *partner, s32 mode, f32 angle) {
    MotionData *motion;
    Frame *frame;
    s32 mark;
    s32 r;
    s32 g;
    s32 b;
    s32 i;

    motion = moby_get_motion_vars(moby);
    if (motion == 0) {
        return 0;
    }
    partner->alpha = moby->alpha;
    partner->flags32 = moby->flags32;
    partner->scale *= moby->scale / moby->model->scale;
    partner->flags34 |= 0x100;
    partner->parent = (u8 *)moby;
    partner->color = moby->color;
    moby_get_rgb(moby, &r, &g, &b);
    moby_set_rgb(partner, r, g, b);
    motion->mode = mode;
    motion->angle = angle;
    motion->moby = partner;
    for (i = 0; i < ((partner != 0 && partner->model != 0) ? partner->model->count : 0); i++) {
        frame = partner->model->parts[i]->anim->frame;
        if (frame != 0) {
            if (partner->model->parts[partner->part]->anim->frame == 0) {
                moby_set_anim_frame(partner, i, 0.0f);
            }
            mark = 0x80000000;
            if (!(frame->state & mark)) {
                frame->state |= mark;
                frame->rate = fabs_asm(frame->rate / 60.0f);
                frame->length = frame->length / 60.0f;
            }
        }
    }
    moby_motion_set_anim_sets(moby, motion->script, motion->arg);
    return 1;
}
