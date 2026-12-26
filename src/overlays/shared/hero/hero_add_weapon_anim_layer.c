#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E0B30(void *, s32, s32, s32, f32, s32, s32);
extern s32 D_00220610[2];

/* Adds the animation layer for one of the hero's two slots if it has none, choosing the sequence
   by the weapon held and a short blend for some states and animations. */
void hero_add_weapon_anim_layer(u8 *hero_arg, s32 slot, s32 unused2, s32 sequence_id, s32 start_frame) {
    u8 *hero;
    u8 *moby;
    s32 weapon_id;
    s32 first_weapon_id;
    s32 anim_offset;
    s32 blend_frames;
    s32 state;
    s32 sequence;
    s32 off;
    s32 *layer_param;
    f32 start_frame_f;

    hero = hero_arg;
    first_weapon_id = *(s32 *)(hero + 0x2318);
    if (*(s32 *)((u32)hero + (slot << 2) + 0x7E0) != 0) {
        goto done;
    }
    if (first_weapon_id == 0xF && slot != 0) {
        goto done;
    }
    state = *(s32 *)(hero + 0x25CC);
    blend_frames = 0xA;
    if (state == 0x7D || state == 3) {
        blend_frames = 1;
    }
    moby = *(u8 **)(hero + 0x2EF0);
    weapon_id = *(s32 *)(hero + 0x2318);
    anim_offset = (u8)(moby[0x54] - 0xC);
    if ((u32)anim_offset <= 6) {
        blend_frames = 1;
    }
    if (weapon_id == 0x10) {
        blend_frames = 1;
    }
    if (weapon_id == 5) {
        sequence_id = 0x42;
        sequence = *(s32 *)(*(u8 **)(moby + 0x24) + 0x150);
    } else if (weapon_id == 3) {
        goto common_model;
    } else if (weapon_id == 2) {
        sequence_id = 0x40;
        sequence = *(s32 *)(*(u8 **)(moby + 0x24) + 0x148);
    } else if (weapon_id == 0xF) {
        sequence_id = 0x2E;
        sequence = *(s32 *)(*(u8 **)(moby + 0x24) + 0x100);
    } else if (weapon_id == 4 || weapon_id == 0xA || weapon_id == 0xD) {
common_model:
        sequence_id = 0x44;
        sequence = *(s32 *)(*(u8 **)(moby + 0x24) + 0x158);
    } else {
        sequence = *(s32 *)(*(u8 **)(moby + 0x24) + 0x180);
    }
    off = slot * 4;
    layer_param = (s32 *)((u8 *)D_00220610 + off);
    start_frame_f = (f32)start_frame;
    sequence = func_L00_005E0B30(*(u8 **)(hero + 0x2EF0), sequence, sequence_id, blend_frames, start_frame_f, *layer_param, 0xFF);
    *(s32 *)(hero + off + 0x7E0) = sequence;
    if (slot == 1 || *(s32 *)(hero + 0x2318) == 0xF) {
        *(s32 *)(hero + 0x7FC) = *(s32 *)(hero + 0x2318);
    }
done:
    return;
}
