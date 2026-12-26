/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} State;

typedef struct {
    u8 pad0[0x13C];
    f32 angle;
    f32 scale;
    u8 pad144[8];
    s32 flags;
    u8 pad150[0x20];
} Player;

extern State map_state;
extern Player map_views[];
extern u8 screen_mirror_enabled;

extern s32 gui_context_current(void);
extern void map_world_to_screen(f32 *out, f32 x, f32 y);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_size(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_rotation(u32 id, f32 amount);

/* Places widget 0x70008 at the converted position of `map_state`, scales it by `map_state`'s size over the
 * player's scale (mirrored when `screen_mirror_enabled` is set), turns it by the player's angle and sets flag 8. */
void map_image_place(void) {
    s32 ctx = gui_context_current();
    State *st = &map_state;
    f32 pos[2];
    f32 angle;
    f32 sx;
    f32 sy;

    map_world_to_screen(pos, st->x, st->y);
    gui_element_set_position(0x70008, pos[0], pos[1]);
    angle = map_views[ctx].angle;
    sy = st->height / map_views[ctx].scale * 1.33333f;
    sx = st->width / map_views[ctx].scale;
    if (screen_mirror_enabled != 0) {
        sx = -sx;
        angle = -angle;
    }
    gui_element_set_size(0x70008, sx, sy);
    gui_element_set_rotation(0x70008, angle);
    map_views[ctx].flags |= 8;
}
