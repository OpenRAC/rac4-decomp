/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Layer {
    u8 joint;
    u8 active;
    u8 pad2[2];
    u32 matrix;
    struct Layer *next;
    u8 padC[0x10];
    f32 weight;
    vu0_q scale;
} Layer;

/* Hooks an animation layer to one joint of a moby and links it into the moby's list. */
void func_0046C718(u8 *moby, s32 joint, Layer *layer) {
    vu0_q xy;
    vu0_q zw;
    s32 flags;

    if (layer->active != 0) {
        return;
    }
    flags = moby[0x55];
    moby[0x55] = flags | 0x80;
    xy = vu0_pair_const_q(0x3F800000, 0x3F800000);
    zw = vu0_pair_const_q(0x3F800000, 0);
    layer->scale = vu0_set_xyz(layer->scale, vu0_join(xy, zw));
    layer->joint = joint;
    layer->active = 1;
    layer->weight = 1.0f;
    if (joint < **(s32 **)(*(u8 **)(moby + 0x24) + 0x1C)) {
        u8 *path = *(u8 **)(*(u8 **)(*(u8 **)(moby + 0x24) + 0x1C) + layer->joint * 4 + 4);
        layer->matrix = path[path[0] + 4] * 0x40 + 0x70000000;
        layer->next = *(Layer **)(moby + 0x5C);
        *(Layer **)(moby + 0x5C) = layer;
    }
}
