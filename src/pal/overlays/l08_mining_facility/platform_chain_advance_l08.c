/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"

extern PalEffectQuad zero_vector_l08;
extern s32 timer_tick_pal(void *counter);
extern void sound_play_class_at(s32 a0, s32 a1, void *obj, void *vec, s32 kind);
extern s32 door_get_target_moby(void *target, void *vec);
extern s32 path_advance_by_index(void *obj, s32 index, void *vec, s32 prev, f32 scale, s32 flag);

/* Fire the mining effect once its counter elapses, then sample the next one. */
s32 platform_chain_advance_l08(u8 *obj) {
    u8 *state;
    s32 result;

    state = *(u8 **)(obj + 0xAC);
    if (timer_tick_pal(state + 0x28) != 0) {
        explosion_spawn(*(PalEffectQuad *)(obj + 0x10), PAL_COLORED_EFFECT_ARGS(1.0f), zero_vector_l08);
        sound_play_class_at(1, 0, obj, obj + 0x10, 0x20DA);
        *(s32 *)(state + 0x1C) = door_get_target_moby(*(void **)(state + 0x1C), obj + 0x10);
        *(s32 *)(state + 0x28) = 0xC;
    }
    result = path_advance_by_index(obj, *(s32 *)(state + 0x14), obj + 0x10, *(s32 *)(state + 0x20), 0.50000006f, 1);
    *(s32 *)(state + 0x20) = result;
    return timer_tick_pal(state + 0x24) != 0;
}
