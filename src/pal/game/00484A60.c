/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

#define MARKED (1 << 31)

typedef struct {
    u32 tag;
    u8 mode, pad5, kind, pad7;
    s32 flags;
    f32 magnitude, rate;
} Params;

typedef struct {
    u8 pad0[4];
    Params *params;
} Descriptor;

typedef struct {
    u8 pad0[0x18];
    Descriptor *descriptor;
} Animation;

typedef struct {
    u8 pad0[0xC];
    u8 count;
    u8 padD[0x3B];
    Animation *animations[1];
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x1E];
    u8 id;
    u8 pad55[0xA3];
    f32 scale;
} Object;

typedef struct {
    u32 f0, flags, f8;
    u8 padC[0xC];
    s32 f18, f1C;
    s16 f20, f22;
    f32 f24, angle;
    u8 pad2C[4];
    u8 f30, pad31[3], f34, pad35[0xB];
    s32 f40, f44;
    u8 pad48[0x14];
    Object *child;
    s32 f60;
    u8 pad64[0x54];
    s32 fB8, fBC;
    u8 padC0[0x10];
    f32 scale, initialScale;
    u8 padD8[4];
    s32 fDC;
    u8 padE0[0x18];
    s32 fF8, fFC, f100;
    f32 f104;
    s16 f108;
    u8 pad10A[0x16];
    vu0_f4 vectors[4];
    u8 pad160[0x40];
    s64 f1A0, f1A8;
} Data;

extern s32 moby_get_motion_vars_pal(void *);
extern void moby_set_anim_frame_pal(u8 *, s32, f32);

/* Set up the record of an object and normalize the parameters of its animations once. The do-while
   keeps the loop counter behind the clears, as in retail. */
s32 func_00484A60(Object *obj)
{
    Data *d = (Data *)moby_get_motion_vars_pal(obj);
    s32 i;

    if (!d) {
        return 0;
    }
    obj->flags |= 0x100;
    d->f8 = 0x3F;
    d->f30 = 1;
    d->f0 = 0x3278;
    d->flags = 0x800;
    d->f104 = 1.0f;
    d->fDC = 0;
    d->fBC = 0;
    d->fB8 = 0;
    d->child = NULL;
    d->f60 = -1;
    d->f20 = 0;
    d->f22 = 0;
    d->f108 = 0;
    d->scale = d->initialScale = obj->scale;
    d->f34 = 8;
    d->f1A8 = d->f1A0 = -1;
    d->fFC = -1;
    d->f18 = 0x395B;
    d->f1C = 0x2003;
    d->angle = 1.04719758f;
    d->f24 = 20.0f;
    d->f40 = 0;
    d->f44 = 0;
    d->fF8 = 0;
    qzero_f4(&d->vectors[1]);
    qzero_f4(&d->vectors[0]);
    qzero_f4(&d->vectors[3]);
    do { qzero_f4(&d->vectors[2]); } while (0);
    for (i = 0; i < obj->model->count; i++) {
        Params *p = obj->model->animations[i]->descriptor->params;
        if (!p) {
            continue;
        }
        if (!obj->model->animations[obj->id]->descriptor->params) {
            moby_set_anim_frame_pal((u8 *)obj, i, 0.0f);
        }
        if (!(p->flags & MARKED)) {
            p->flags |= MARKED;
            p->magnitude = fabs_asm(p->magnitude / 50.333332f);
            p->rate /= 50.333332f;
        }
        if ((p->tag & 0xFF0000FF) == 0x01000000) {
            d->flags |= 0x10000;
        }
        if (p->mode == 1) {
            d->flags |= 1;
        } else if (p->mode == 2 || p->mode == 3) {
            d->flags |= 2;
        }
        if (p->kind == 2) {
            d->flags |= 0x2000;
        } else if (p->kind == 3) {
            d->flags |= 0x4000;
        } else if (p->kind == 4) {
            d->flags |= 0x8000;
        }
    }
    return 1;
}
