/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 D_L14_0022268C;
extern u8 D_00222620[];
extern u128 vector_limit_length(u128, f32);
extern s32 rand_below(s32);
extern u128 moby_local_to_world(u8 *, u128, f32, f32, f32);
extern void effect_spawn_spark_burst(u8 *, u128, u128, f32, f32, f32, s32, s32, s32, s32, s32);
extern s16 sound_play_moby(s32, s32, u8 *);

// While D_L14_0022268C is below 0.9: three times, when `rand_below` (11, 9, 11) returns 0,
// gets a point from `moby_local_to_world` (offsets scaled by the moby's +0x70) and passes it to
// `effect_spawn_spark_burst` with the value from `vector_limit_length`, then calls `sound_play_moby`(0, 0, moby).
// The vector passed to `moby_local_to_world` is the previous result (unset the first time).
void func_L14_003EC360(u8 *moby) {
    u128 pos[1];
    u128 val;

    if (D_L14_0022268C < 0.9f) {
        val = vector_limit_length(*(u128 *)(moby + 0xD0), 0.10000001f);
        if (rand_below(11) == 0) {
            pos[0] = moby_local_to_world(moby, pos[0], *(f32 *)(moby + 0x70) * 10.0f, *(f32 *)(moby + 0x70) * 9.0f,
                                       *(f32 *)(moby + 0x70) * 5.0f);
            effect_spawn_spark_burst(D_00222620, pos[0], val, 0.15f, 0.083333336f, 0.0f, 3, 2, 30, 0xFE5050, 0);
            sound_play_moby(0, 0, moby);
        }
        if (rand_below(9) == 0) {
            pos[0] = moby_local_to_world(moby, pos[0], *(f32 *)(moby + 0x70) * 6.0f, *(f32 *)(moby + 0x70) * 9.0f,
                                       *(f32 *)(moby + 0x70) * -5.0f);
            effect_spawn_spark_burst(D_00222620, pos[0], val, 0.15f, 0.083333336f, 0.0f, 3, 2, 30, 0xFE5050, 0);
            sound_play_moby(0, 0, moby);
        }
        if (rand_below(11) == 0) {
            pos[0] = moby_local_to_world(moby, pos[0], *(f32 *)(moby + 0x70) * -7.0f, *(f32 *)(moby + 0x70) * 9.0f,
                                       *(f32 *)(moby + 0x70));
            effect_spawn_spark_burst(D_00222620, pos[0], val, 0.15f, 0.083333336f, 0.0f, 3, 2, 30, 0xFE5050, 0);
            sound_play_moby(0, 0, moby);
        }
    }
}
