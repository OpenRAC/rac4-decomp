/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    u8 f10;
} AnimSeq;

typedef struct {
    u8 pad0[0x40];
    AnimSeq *anim_seq;
} Moby;

typedef struct {
    u8 pad0[0x640];
    f32 anim_speed;
    s32 frame_duration;
    u8 pad648[0x10];
    f32 anim_frame;
    u8 pad65C[0x2EF0 - 0x65C];
    Moby *moby;
} Hero;

extern f32 moby_random_points_in_volumes(f32 *current, f32 target, f32 step);

/* Sets or eases the hero's animation speed so that the frame x is reached after span, measured
   from the current frame. */
void hero_set_anim_speed_to_frame(Hero *hero, f32 target_frame, f32 span, f32 scale, f32 step) {
    f32 frames_left;
    f32 speed;

    if (hero->anim_frame < target_frame) {
        frames_left = target_frame - hero->anim_frame;
    } else {
        frames_left = target_frame + ((f32)hero->frame_duration * 0.5f * (f32)hero->moby->anim_seq->f10 - hero->anim_frame);
    }
    if (0.0f < span) {
        speed = scale * frames_left * (f32)hero->frame_duration / span;
        if (step == -1.0f) {
            hero->anim_speed = speed;
        } else {
            moby_random_points_in_volumes(&hero->anim_speed, speed, step);
        }
    }
}
