/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[8];
    s32 flags;
    f32 speed;
    f32 step;
} Timing;

typedef struct {
    u8 pad0[4];
    Timing *timing;
} Track;

typedef struct {
    u8 pad0[0x18];
    Track *track;
} Animation;

typedef struct {
    u8 pad0[0xC];
    u8 count;
    u8 padD[0x17];
    f32 scale;
    u8 pad28[0x20];
    Animation *animations[256];
} Model;

typedef struct Moby {
    u8 pad0[0x24];
    Model *model;
    u8 pad28[8];
    u8 alpha;
    u8 pad31;
    u16 color;
    u16 flags;
    u8 pad36[2];
    u64 data;
    u8 pad40[0x14];
    u8 anim;
    u8 pad55[0x1B];
    f32 scale;
    u8 pad74[0x44];
    struct Moby *owner;
} Moby;

extern u8 *moby_get_motion_vars_pal(void *);
extern void moby_get_rgb(void *, s32 *, s32 *, s32 *);
extern void moby_set_rgb_pal(void *, s32, s32, s32);
extern void moby_set_anim_frame_pal(void *, s32, f32);
extern void moby_motion_set_anim_sets_pal(void *, void *, s32);

/* Copy the parent's appearance and normalize each animation's timing once. */
s32 moby_motion_attach_partner(Moby *parent, Moby *child, s32 mode, f32 value)
{
    u8 *record = moby_get_motion_vars_pal(parent);
    s32 b, g, r;
    s32 i;

    if (!record)
        return 0;
    child->alpha = parent->alpha;
    child->color = parent->color;
    child->scale *= parent->scale / parent->model->scale;
    child->flags |= 0x100;
    child->owner = parent;
    child->data = parent->data;
    moby_get_rgb(parent, &r, &g, &b);
    moby_set_rgb_pal(child, r, g, b);
    *(Moby **)(record + 0x5C) = child;
    *(s32 *)(record + 0x60) = mode;
    *(f32 *)(record + 0x64) = value;

    for (i = 0; i < (child && child->model ? child->model->count : 0); i++) {
        Timing *t = child->model->animations[i]->track->timing;
        if (!t)
            continue;
        if (!child->model->animations[child->anim]->track->timing)
            moby_set_anim_frame_pal(child, i, 0.0f);
        if (!(t->flags & (1 << 31))) {
            f32 step = t->step / 50.333332f;
            t->flags |= 1 << 31;
            t->speed = fabs_asm(t->speed / 50.333332f);
            t->step = step;
        }
    }
    moby_motion_set_anim_sets_pal(parent, *(void **)(record + 0x38), *(s32 *)(record + 0x3C));
    return 1;
}
