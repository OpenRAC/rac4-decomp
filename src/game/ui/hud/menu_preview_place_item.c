/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x4C];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 size;
    f32 side_offset;
    f32 up_offset;
} MenuItemPlacement;

extern vu0_q camera_view_axes[3];
extern s16 menu_preview_item_index[];
extern MenuItemPlacement menu_preview_item_placements[];
extern void moby_update_bounds(Moby *);

/* Puts an object in front of the camera, facing it, with the size and the offset of the chosen entry. */
void menu_preview_place_item(Moby *moby) {
    if (moby != NULL && moby->state != 0xFE && moby->state != 0xFD) {
        s32 index = menu_preview_item_index[0];
        vu0_q *axes = camera_view_axes;
        vu0_q *matrix = moby->basis;
        f32 across;
        f32 up;
        vu0_q place;

        moby->scale = menu_preview_item_placements[index].size * 0.07f;
        across = menu_preview_item_placements[index].side_offset + -1.1f;
        up = menu_preview_item_placements[index].up_offset + 0.4f;
        place = vu0_add_xyz(axes[-2], vu0_scale_xyz(axes[0], vu0_const_x(0x40400000)));
        place = vu0_sub_xyz(place, vu0_scale_xyz(axes[0], vu0_const_x(0x3F333333)));
        place = vu0_sub_xyz(place, vu0_scale_xyz(axes[1], vu0_float_x(across)));
        place = vu0_add_xyz(place, vu0_scale_xyz(axes[2], vu0_float_x(up)));
        moby->position = place;
        matrix[0] = axes[2];
        matrix[1] = axes[1];
        matrix[2] = vu0_scale_xyz(axes[0], vu0_const_x(0xBF800000));
        moby->alpha = 0x80;
        moby_update_bounds(moby);
    }
}
