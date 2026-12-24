/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xE0];
    vu0_q fE0;
} Moby;
typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x270 - 0xB0];
    vu0_q f270;
    u8 pad280[0x2EF0 - 0x280];
    Moby *f2EF0;
} Hero;

extern s32 D_0021EE28;
extern void func_00476C80(vu0_q *, vu0_q *);

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Sets the two ends of a line through the hero: along the hero's direction, or straight up. */
void func_0051C758(Hero *hero, vu0_q *start, vu0_q *end, s32 aimed, f32 first, f32 second) {
    if (aimed) {
        vu0_q offset;
        if (D_0021EE28) {
            offset = vu0_resize_copy(hero->f270, -second);
        } else {
            offset = vu0_resize_copy(hero->f2EF0->fE0, second);
        }
        *end = vu0_add_xyz(hero->fA0, offset);
        if (D_0021EE28) {
            offset = vu0_resize_copy(hero->f270, -first);
        } else {
            offset = vu0_resize_copy(hero->f2EF0->fE0, first);
        }
        *start = vu0_add_xyz(hero->fA0, offset);
        func_00476C80(start, end);
    } else {
        vu0_q pos = hero->fA0;
        *end = pos;
        *end = vu0_add_z(*end, vu0_float_x(second));
        *end = max_z(*end, vu0_const_x(0));
        *start = pos;
        *start = vu0_add_z(*start, vu0_float_x(first));
    }
}
