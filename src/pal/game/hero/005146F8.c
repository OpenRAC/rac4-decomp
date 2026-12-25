/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    u8 f10;
} Type3;

typedef struct {
    u8 pad0[0x40];
    Type3 *f40;
} Type2;

typedef struct {
    u8 pad0[0x640];
    f32 f640;
    s32 f644;
    u8 pad648[0x10];
    f32 f658;
    u8 pad65C[0x2EF0 - 0x65C];
    Type2 *f2EF0;
} Type1;

extern f32 moby_random_points_in_volumes(f32 *current, f32 target, f32 step);

/* Sets or eases the hero's animation speed so that the frame x is reached after span, measured
   from the current frame. */
void func_005146F8(Type1 *hero, f32 target_frame, f32 span, f32 scale, f32 step) {
    f32 frames_left;
    f32 speed;

    if (hero->f658 < target_frame) {
        frames_left = target_frame - hero->f658;
    } else {
        frames_left = target_frame + ((f32)hero->f644 * 0.5f * (f32)hero->f2EF0->f40->f10 - hero->f658);
    }
    if (0.0f < span) {
        speed = scale * frames_left * (f32)hero->f644 / span;
        if (step == -1.0f) {
            hero->f640 = speed;
        } else {
            moby_random_points_in_volumes(&hero->f640, speed, step);
        }
    }
}
