/* cflags: -mno-split-addresses -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Moby;

extern s32 game_frame_count[1];
f32 D_00222B88 = 0.0f;
extern f32 D_00222B8C[];
extern f32 rand_angle(void);
extern s32 rand_below(s32);
extern void func_L01_00453320(vu0_q, vu0_q);
extern void func_L01_00453420(vu0_q, s32);

/* Sprays sparks every other tick, and now and then a puff of smoke while both timers are low. */
void func_L01_00453608(Moby *moby) {
    if (game_frame_count[0] & 1) {
        vu0_q axis = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0));
        f32 half = rand_angle() * 0.5f;

        func_L01_00453320(moby->f10, vu0_axis_quat(axis, half));
    }
    if (D_00222B8C[0] < 0.95f && D_00222B88 < 0.95f && rand_below(4) == 0) {
        func_L01_00453420(moby->f10, 2);
    }
}
