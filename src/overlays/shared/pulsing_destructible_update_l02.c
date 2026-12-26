/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

extern s32 vehicle_health_init(u8 *);
extern s32 vehicle_health_handle_hit(u8 *);
extern void pad_store_pulse_color(u8 *, void *, s32, s32, f32);
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                      f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                      s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                      PalEffectQuad);
extern void moby_spawn_particles(u8 *, s32, PalEffectQuad, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_delete(u8 *);
extern PalEffectQuad zero_vector_l02;

/* State 1 runs the pulse on the target; state 2 bursts the effects. */
void pulsing_destructible_update_l02(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    vehicle_health_init(moby);
    vehicle_health_handle_hit(moby);
    switch (*(u8 *)(moby + 0x20)) {
    case 1:
        pad_store_pulse_color(moby, vars + 0xF4, 0x803F3F3F, 0x80AFAFAF, 0.104719765f);
        break;
    case 2:
        explosion_spawn(vu0_add_z(*(vu0_q *)(moby + 0x10), vu0_const_x(0x3F800000)),
                      0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 1, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, zero_vector_l02);
        moby_spawn_particles(moby, 0xF, zero_vector_l02, 1, 0x23, 0xFF, 0xB4, 0, -1.0f, 3.0f, 7.5f, 5.0f, 12.0f, -1.0f, -1.0f, 0);
        sound_play_moby(1, 0, moby);
        moby_delete(moby);
        break;
    }
}
