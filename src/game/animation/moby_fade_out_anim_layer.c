/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

typedef struct Type2 Type2;
struct Type2 {
    struct Type3 *f0;
    f32 f4;
    s32 f8;
    u16 fC;
    char padE[2];
    Type2 *f10;
    char pad14;
    u8 f15;
    u8 f16;
    u8 f17;
    f32 f18;
    f32 f1C;
};

typedef struct Type4 {
    u16 f0;
    u16 f2;
} Type4;

typedef struct Type3 {
    char pad0[0x11];
    u8 f11;
    u8 f12;
    char pad13[0xD];
    Type4 f20[0];
} Type3;

typedef struct Type1 {
    char pad0[0x24];
    void *f24;
    char pad28[0x18];
    Type3 *f40;
    f32 f44;
    f32 f48;
    u16 f4C;
    char pad4E[2];
    Type2 *f50;
    u8 f54;
    u8 f55;
    char pad56[2];
    s32 f58;
    char pad5C[0x10];
    u8 f6C;
    u8 f6D;
} Type1;

extern void *anim_layer_alloc(u8 *object);
extern void func_0046FBA0(void *a0, void *a1);
extern void anim_layer_free(u8 *entry);
extern void moby_update_pose(u8 *arg0);

/* Fade the blend weight, then unlink and free the record when it expires. */
void moby_fade_out_anim_layer(Type1 *moby, Type2 *layer, s32 frames) {
    Type2 **p;
    Type2 *cur;

    if (frames > 0) {
        layer->f1C = 1.0f / frames;
        layer->f18 -= layer->f1C;
        if (!(layer->f18 <= 0.0f)) {
            return;
        }
    }
    p = &moby->f50;
    while (1) {
        cur = *p;
        if (cur == NULL) {
            break;
        }
        if (cur == layer) {
            *p = layer->f10;
            anim_layer_free((u8 *)layer);
            break;
        }
        p = &cur->f10;
    }
}

static inline Type4 *anim_keys(Type3 *anim) {
    return anim->f20;
}

/* Set the animation and frame key. Keep the previous pose for a multi-frame blend. */
void moby_start_anim_blend(Type1 *moby, Type3 *anim, s32 sequence, f32 frame, s32 blend_frames) {
    Type2 *e;
    Type2 **p;
    Type2 *cur;
    f32 inv;

    if (blend_frames >= 2) {
        e = anim_layer_alloc((u8 *)moby);
        if (e != NULL) {
            inv = 1.0f / blend_frames;
            e->f10 = moby->f50;
            moby->f50 = e;
            e->f0 = moby->f40;
            e->f4 = moby->f44;
            e->f8 = 0;
            e->fC = moby->f4C;
            e->f15 = moby->f55;
            e->f16 = 0xFF;
            e->f18 = 1.0f - inv;
            e->f17 = 0xFF;
            e->f1C = inv;
            func_0046FBA0(e, moby->f24);
        }
    } else {
        p = &moby->f50;
        while (*p != NULL) {
            cur = *p;
            if (cur->f1C > 0.0f) {
                *p = cur->f10;
                anim_layer_free((u8 *)cur);
            } else {
                p = &cur->f10;
            }
        }
    }
    moby->f54 = sequence;
    moby->f40 = anim;
    moby->f48 = 1.0f;
    moby->f44 = frame;
    moby->f55 = 0;
    moby->f4C = anim_keys(anim)[(s32)frame].f0;
    moby->f6C = anim->f12;
    moby->f6D = anim->f11;
    if (moby->f58 != 0) {
        moby_update_pose((u8 *)moby);
    }
}
