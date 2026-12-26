#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 target_position;
    u128 nav_point;
    u128 previous_nav_point;
    s32 f30;
    s32 f34;
    f32 radius_squared;
    s16 f3C;
    s16 node;
    s16 f40;
    s16 f42;
    f32 f44;
} NavTarget;

extern void nav_point_locate(u8 *arg0, u8 *arg1);
extern u16 nav_point_get_node(void *arg0);

// Initialise the record: fill f10 from point, keep a copy in f20, store point in f0, and set the scalars from the arguments.
void nav_target_init(NavTarget *record, u128 *point, s32 arg2, f32 radius, f32 arg4) {
    u8 *temp = (u8 *)&record->nav_point;

    nav_point_locate(temp, (u8 *)point);
    record->f34 = arg2;
    record->f44 = arg4;
    record->radius_squared = radius * radius;
    record->target_position = *point;
    record->previous_nav_point = record->nav_point;
    record->f30 = 0;
    record->f3C = 0;
    record->node = nav_point_get_node(temp);
    record->f42 = -1;
    record->f40 = -1;
}
