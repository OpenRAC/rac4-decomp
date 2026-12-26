#include "common.h"
#include "names/pal/game.h"

typedef struct { u16 value, pad; } Entry;
typedef struct { u8 pad[32]; Entry items[1]; } Table;
extern void *anim_layer_alloc(void *object);

/* Appends a new animation layer to a moby: animation at frame sample, with tag and two bytes,
   fading in over duration frames. Returns the layer, or 0 if none is free. */
s32 moby_add_anim_layer(u8 *moby, s32 anim, s32 tag, s32 duration, f32 frame, s32 byte1, s32 byte2)
{
    u8 **slot;
    u8 *layer;
    u8 *current;
    u16 halfword;

    layer = anim_layer_alloc(moby);
    if (layer != NULL) {
        *(u8 *)(layer + 0x16) = byte1;
        *(u8 *)(layer + 0x17) = byte2;
        *(u8 *)(layer + 0x14) = tag;
        *(s32 *)(layer + 0) = anim;
        *(f32 *)(layer + 4) = frame;
        *(u8 *)(layer + 0x15) = 0;
        halfword = ((Table *)anim)->items[(s32)frame].value;
        *(f32 *)(layer + 8) = 1.0f;
        *(u16 *)(layer + 0xC) = halfword;
        *(f32 *)(layer + 0x1C) = 0.0f;
        if (duration > 0) {
            *(f32 *)(layer + 0x1C) = -1.0f / (f32)duration;
        }
        *(f32 *)(layer + 0x18) = -*(f32 *)(layer + 0x1C);
        slot = (u8 **)((u8 *)moby + 0x50);
        if (*(u8 **)((u8 *)moby + 0x50) != NULL) {
            do {
                current = *slot;
                slot = (u8 **)(current + 0x10);
            } while (*(u8 **)(current + 0x10) != NULL);
        }
        *slot = layer;
        *(u8 **)(layer + 0x10) = NULL;
    }
    return (s32)layer;
}
