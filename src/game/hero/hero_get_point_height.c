/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0000[0x60];
    vu0_q frame[4];
    u8 pad00A0[0x2659 - 0xA0];
    u8 attachment;
} Hero;

/* Returns the height of a point of the hero: the point is given in world space, or in the hero's own frame while
 * one of the two attachment modes is on. Any other mode has no height. */
f32 hero_get_point_height(Hero *hero, vu0_q *point) {
    switch (hero->attachment) {
    case 0:
        return vu0_lane_z_plain(*point);
    case 1:
    case 2:
        return vec_z(vu0_turn(*point, hero->frame));
    }
    return 0.0f;
}
