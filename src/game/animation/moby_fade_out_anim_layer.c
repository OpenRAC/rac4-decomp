/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

typedef struct AnimLayer AnimLayer;
struct AnimLayer {
    struct AnimSequence *f0;
    f32 frame;
    s32 f8;
    u16 key;
    char padE[2];
    AnimLayer *next;
    char pad14;
    u8 anim_flags;
    u8 f16;
    u8 f17;
    f32 weight;
    f32 weight_step;
};

typedef struct AnimKey {
    u16 f0;
    u16 f2;
} AnimKey;

typedef struct AnimSequence {
    char pad0[0x11];
    u8 f11;
    u8 f12;
    char pad13[0xD];
    AnimKey keys[0];
} AnimSequence;

typedef struct Moby {
    char pad0[0x24];
    void *moby_class;
    char pad28[0x18];
    AnimSequence *sequence;
    f32 frame;
    f32 playback_rate;
    u16 key;
    char pad4E[2];
    AnimLayer *anim_layers;
    u8 anim_index;
    u8 anim_flags;
    char pad56[2];
    s32 f58;
    char pad5C[0x10];
    u8 f6C;
    u8 f6D;
} Moby;

extern void *anim_layer_alloc(u8 *object);
extern void anim_cache_capture_pose(void *a0, void *a1);
extern void anim_layer_free(u8 *entry);
extern void moby_update_pose(u8 *arg0);

/* Fade the blend weight, then unlink and free the record when it expires. */
void moby_fade_out_anim_layer(Moby *moby, AnimLayer *layer, s32 frames) {
    AnimLayer **p;
    AnimLayer *cur;

    if (frames > 0) {
        layer->weight_step = 1.0f / frames;
        layer->weight -= layer->weight_step;
        if (!(layer->weight <= 0.0f)) {
            return;
        }
    }
    p = &moby->anim_layers;
    while (1) {
        cur = *p;
        if (cur == NULL) {
            break;
        }
        if (cur == layer) {
            *p = layer->next;
            anim_layer_free((u8 *)layer);
            break;
        }
        p = &cur->next;
    }
}

static inline AnimKey *anim_keys(AnimSequence *anim) {
    return anim->keys;
}

/* Set the animation and frame key. Keep the previous pose for a multi-frame blend. */
void moby_start_anim_blend(Moby *moby, AnimSequence *anim, s32 sequence, f32 frame, s32 blend_frames) {
    AnimLayer *e;
    AnimLayer **p;
    AnimLayer *cur;
    f32 inv;

    if (blend_frames >= 2) {
        e = anim_layer_alloc((u8 *)moby);
        if (e != NULL) {
            inv = 1.0f / blend_frames;
            e->next = moby->anim_layers;
            moby->anim_layers = e;
            e->f0 = moby->sequence;
            e->frame = moby->frame;
            e->f8 = 0;
            e->key = moby->key;
            e->anim_flags = moby->anim_flags;
            e->f16 = 0xFF;
            e->weight = 1.0f - inv;
            e->f17 = 0xFF;
            e->weight_step = inv;
            anim_cache_capture_pose(e, moby->moby_class);
        }
    } else {
        p = &moby->anim_layers;
        while (*p != NULL) {
            cur = *p;
            if (cur->weight_step > 0.0f) {
                *p = cur->next;
                anim_layer_free((u8 *)cur);
            } else {
                p = &cur->next;
            }
        }
    }
    moby->anim_index = sequence;
    moby->sequence = anim;
    moby->playback_rate = 1.0f;
    moby->frame = frame;
    moby->anim_flags = 0;
    moby->key = anim_keys(anim)[(s32)frame].f0;
    moby->f6C = anim->f12;
    moby->f6D = anim->f11;
    if (moby->f58 != 0) {
        moby_update_pose((u8 *)moby);
    }
}
