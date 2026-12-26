#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuiAnim {
    u8 pad0[0x18];
    s32 *key_times[6];
    s32 *key_values[6];
    s32 key_counts[6];
    f32 duration;
} GuiAnim;

extern void gui_layout_read_section(s32 *arg0, s32 *arg1, s32 *arg2);
u8 gui_anim_value_sizes[8] = { 2, 3, 2, 1, 1, 1, 0, 0 };

/* Reads one keyframe track of an animation: stores its duration, key times, key values and key
   count in the slot given by the track type (1 to 6) and returns the position after it, or null
   for an empty or unknown track. */
s32 *gui_anim_parse_track(GuiAnim *anim, s32 *data) {
    s32 idx;
    s32 count;
    s32 *result;

    idx = 0xFFFF;
    count = 0;
    result = NULL;
    gui_layout_read_section(data, &idx, &count);
    data++;
    idx--;
    if ((u32)idx < 6 && count != 0) {
        anim->duration = *(f32 *)data;
        anim->key_times[idx] = data + 1;
        anim->key_values[idx] = data + count + 1;
        anim->key_counts[idx] = count;
        if (idx == 3) {
            result = anim->key_values[3] + gui_anim_value_sizes[3];
        } else if (idx == 4) {
            result = anim->key_times[4] + count * gui_anim_value_sizes[4];
        } else {
            result = anim->key_values[idx] + count * gui_anim_value_sizes[idx];
        }
    }
    return result;
}
