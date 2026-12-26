/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xE0];
    vu0_q up_direction;
} Moby;
typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x270 - 0xB0];
    vu0_q down;
    u8 pad280[0x2EF0 - 0x280];
    Moby *moby;
} Hero;

extern s32 D_0021EE28;
extern void line_clip_end_above_floor(vu0_q *, vu0_q *);

/* v with its z raised to at least the x of the second argument. */
static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Sets the two ends of a line through the hero: along the hero's direction, or straight up. */
void hero_get_probe_line(Hero *hero, vu0_q *start, vu0_q *end, s32 aimed, f32 start_offset, f32 end_offset) {
    if (aimed) {
        vu0_q offset;
        if (D_0021EE28) {
            offset = vu0_resize_copy(hero->down, -end_offset);
        } else {
            offset = vu0_resize_copy(hero->moby->up_direction, end_offset);
        }
        *end = vu0_add_xyz(hero->position, offset);
        if (D_0021EE28) {
            offset = vu0_resize_copy(hero->down, -start_offset);
        } else {
            offset = vu0_resize_copy(hero->moby->up_direction, start_offset);
        }
        *start = vu0_add_xyz(hero->position, offset);
        line_clip_end_above_floor(start, end);
    } else {
        vu0_q pos = hero->position;
        *end = pos;
        *end = vu0_add_z(*end, vu0_float_x(end_offset));
        *end = max_z(*end, vu0_const_x(0));
        *start = pos;
        *start = vu0_add_z(*start, vu0_float_x(start_offset));
    }
}
