/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xD0];
    vu0_q fD0;
} Type1;

extern s32 is_online_game;
extern s32 D_0021EE28;
extern s32 D_0021EE2C;
extern Type1 *hero_list[];
extern vu0_q gravity_center_direction(vu0_q position, s32 toward);

/* The direction in which things fall at a point, or away from it. direction is read before it is set, as on the disc, when
 * `is_online_game` is 1 and toward is 0: nothing gives it a value then. */
vu0_q gravity_get_direction(vu0_q position, s32 toward) {
    vu0_q direction;

    if (D_0021EE28 == 0) {
        vu0_q saved[1];

        direction = saved[0] = vu0_rotated_axis();
    } else if (is_online_game != 1) {
        if (D_0021EE2C != 0) {
            direction = gravity_center_direction(position, 1);
        } else {
            f32 length = 1.0f;
            vu0_q plane = hero_list[0]->fD0;

            if (vec_w(plane) > 0.0f) {
                length = -1.0f;
            }
            direction = vu0_sub_xyz(plane, position);
            direction = vu0_resize_at(&direction, length);
        }
    }
    if (toward == 0) {
        direction = vu0_scale_xyz(direction, vu0_const_x(0xBF800000));
    }
    return direction;
}
