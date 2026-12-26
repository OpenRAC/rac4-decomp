/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct { f32 strength; s32 pad; s32 ticks; } Entry;
typedef struct { vu0_q pos; u8 pad10[0x10]; Entry e20; u8 pad2C[4]; Entry e30; u8 pad3C[4]; Entry e40; } Target;
typedef struct { u8 pad[0x2EFC]; Target *target; } Player;
extern s32 *hero_count_ptr;
extern Player *local_hero_get(s32);

/* Gives every local player within range a shake from the given point, weaker towards the edge, for the given ticks. */
void camera_shake_in_range(s32 ticks, vu0_q origin, s32 type, f32 strength, f32 full_radius, f32 max_radius) {
    s32 i;
    for (i = 0; i < *hero_count_ptr; i++) {
        Target *camera = local_hero_get(i)->target;
        if (camera != 0) {
            f32 outerSq = max_radius * max_radius;
            f32 s = strength;
            vu0_q d[1];
            f32 distSq;
            d[0] = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(camera->pos, origin)), vu0_ones());
            distSq = vu0_read_x(d[0]);
            if (!(outerSq < distSq)) {
                f32 innerSq = full_radius * full_radius;
                Entry *e;
                if (innerSq < distSq) {
                    s *= (outerSq - distSq) / (outerSq - innerSq);
                }
                switch (type) {
                case 0: e = &camera->e20; break;
                case 1: e = &camera->e30; break;
                case 2: e = &camera->e40; break;
                default: e = &camera->e20; break;
                }
                e->strength = s;
                e->ticks = ticks;
            }
        }
    }
}
