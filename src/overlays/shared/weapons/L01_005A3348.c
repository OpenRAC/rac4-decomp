/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC0];
    vu0_q direction;
} Object;

extern void *moby_get_damage_vars(void *);

/* Resizes the way from a point to the object's aim point to a length; the result goes unused. */
void func_L01_005A3348(Object *object, vu0_q point, f32 length) {
    u8 *data = moby_get_damage_vars(object);
    vu0_q aim;

    if (data) {
        aim = vu0_add_xyz(object->position, vu0_scale_xyz(object->direction, vu0_load_x(*(s32 *)(data + 0x14))));
    } else {
        aim = object->position;
    }
    vu0_resize_copy(vu0_sub_xyz(aim, point), length);
}
