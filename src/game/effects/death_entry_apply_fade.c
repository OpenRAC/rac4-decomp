#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 *object;
    u32 color;
    s32 reserved;
    f32 fraction;
    u8 tail[16];
} Entry;
extern Entry dying_moby_list[];
extern u8 **moby_get_linked_moby_vars(void *);
extern u32 color_mix(u32, u32, f32);
extern void moby_set_rgb(void *, u32, u32, u32);
/* Sets a dying list entry's object (and its linked object) alpha from the remaining fade and
   blends its tint from the given color back toward the saved one. */
void death_entry_apply_fade(s32 index, u32 color)
{
    s32 alpha;
    u8 **linked_moby;
    s32 tint, red, green, blue;
    alpha = (s32)(dying_moby_list[index].fraction * 96.0f);
    dying_moby_list[index].object[35] = alpha;
    linked_moby = moby_get_linked_moby_vars(dying_moby_list[index].object);
    if (linked_moby != 0 && *linked_moby != 0)
        (*linked_moby)[35] = alpha;
    tint = color_mix(color, dying_moby_list[index].color, dying_moby_list[index].fraction);
    blue = (tint >> 16) & 0xFF;
    green = (tint >> 8) & 0xFF;
    red = tint & 0xFF;
    moby_set_rgb(dying_moby_list[index].object, red, green, blue);
}
