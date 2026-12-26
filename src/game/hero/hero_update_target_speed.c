/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Hero { u8 pad0[0x1780]; f32 f1780; u8 pad1784[0x25C4-0x1784]; f32 f25C4; u8 pad25C8[4]; s32 state; u8 pad25D0[0x2E08-0x25D0]; f32 f2E08; u8 pad2E0C[0x2FC0-0x2E0C]; f32 f2FC0; } Hero;
extern void hero_read_stick_movement(void *, s32, f32);
extern f32 seconds_per_frame[1];
extern f32 hero_run_top_speed[];

/* Refreshes the float at 0x1780 from several scale factors and clamps it up for state 0x72. */
void hero_update_target_speed(Hero *arg0) {
    f32 v;
    hero_read_stick_movement(arg0, 0, 1.0f);
    if (arg0->f1780 > 0.0f) {
        arg0->f1780 = hero_run_top_speed[0] * seconds_per_frame[0] * arg0->f25C4 * arg0->f2E08 * arg0->f2FC0;
    }
    if (arg0->state == 0x72) {
        arg0->f1780 = arg0->f1780 * 0.8f;
        v = seconds_per_frame[0] * (arg0->f25C4 * 2.5f);
        arg0->f1780 = (v > arg0->f1780) ? v : arg0->f1780;
    }
}
