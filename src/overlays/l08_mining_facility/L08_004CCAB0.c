/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/game.h"
#include "names/levels.h"
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

extern PalEffectQuad D_L08_002224D0;
extern s32 timer_tick(void *counter);
extern void sound_play_class_at(s32 a0, s32 a1, void *obj, void *vec, s32 kind);
extern s32 door_get_target_moby(void *target, void *vec);
extern s32 func_L08_00587EB0(void *obj, s32 index, void *vec, s32 prev, f32 scale, s32 flag);

/* Fire the mining effect once its counter elapses, then sample the next one. */
s32 func_L08_004CCAB0(u8 *obj) {
    u8 *state;
    s32 result;

    state = *(u8 **)(obj + 0xAC);
    if (timer_tick(state + 0x28) != 0) {
        explosion_spawn(*(PalEffectQuad *)(obj + 0x10), PAL_COLORED_EFFECT_ARGS(1.0f), D_L08_002224D0);
        sound_play_class_at(1, 0, obj, obj + 0x10, 0x20DA);
        *(s32 *)(state + 0x1C) = door_get_target_moby(*(void **)(state + 0x1C), obj + 0x10);
        *(s32 *)(state + 0x28) = 0xF;
    }
    result = func_L08_00587EB0(obj, *(s32 *)(state + 0x14), obj + 0x10, *(s32 *)(state + 0x20), 0.4166667f, 1);
    *(s32 *)(state + 0x20) = result;
    return timer_tick(state + 0x24) != 0;
}
