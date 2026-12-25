/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad00[0xB0];
    vu0_q places[1];
} Squad;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Player;

extern Squad *func_0047D4E8(void);
extern s32 func_004420A0(vu0_q *, f32, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern Player *current_hero;

/* Tells whether a place is free and in plain view of the player. */
s32 func_L01_005A5790(s32 index) {
    vu0_q place = *(vu0_q *)((index << 4) + (u32)func_0047D4E8() + 0xB0);
    vu0_q eye;
    vu0_q target;
    vu0_q up;

    place = vu0_add_z(place, vu0_scalar(0x3F19999A));
    if (func_004420A0(&place, 0.5f, 0, 0) == 0) {
    eye = current_hero->position;
    target = place;
    up = vu0_const_x(0x3F800000);
    eye = vu0_add_z(eye, up);
    target = vu0_add_z(target, up);
    if (coll_test_line(&eye, &target, 2, 0, 0) == 0) {
        return 1;
    }
    }
    return 0;
}
