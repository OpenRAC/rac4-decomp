#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern u8 D_0021DEC5;
f32 D_00220610 = 0;
void *moby_add_anim_layer(void *, s32, s32, s32, f32, s32, s32);
void moby_fade_out_anim_layer(void *, void *, s32);

/* While the hero's timer at +0x418 runs, keeps an animation layer playing sequence 99 on his
   moby, and releases the layer when the timer ends or animation 7, 91 or 92 plays. */
void hero_update_timed_anim_layer(u8 *hero) {
    s32 sequence_id;
    s32 active;
    u8 *layer;
    u8 *moby;
    s32 off;

    *(f32 *)(hero + 0xADC) = D_00220610;
    if (D_0021DEC5 != 0) {
        *(s16 *)(hero + 0x418) = 2;
    }
    sequence_id = 0x63;
    active = *(s16 *)(hero + 0x418) != 0;
    switch (*(u8 *)(*(u8 **)(hero + 0x2EF0) + 0x54)) {
    case 7:
        active = 0;
        break;
    case 0x5B:
        active = 0;
        break;
    case 0x5C:
        active = 0;
        break;
    }
    layer = *(u8 **)(hero + 0x7F0);
    if ((!active && layer != 0) || (layer != 0 && *(u8 *)(layer + 0x16) == 0)) {
        moby_fade_out_anim_layer(*(void **)(hero + 0x2EF0), *(void **)(hero + 0x7F0), 0x19);
        *(void **)(hero + 0x7F0) = 0;
    }
    if (active && *(void **)(hero + 0x7F0) == 0) {
        moby = *(u8 **)(hero + 0x2EF0);
        off = sequence_id * 4;
        layer = moby_add_anim_layer(moby, *(s32 *)(*(u8 **)(moby + 0x24) + off + 0x48), 0x63, 0x8, 0.0f, 0x11, 0xFF);
        *(u8 **)(hero + 0x7F0) = layer;
        *(s32 *)(hero + 0x810) = sequence_id;
    }
}
