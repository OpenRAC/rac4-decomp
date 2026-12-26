/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/levels.h"
typedef int Q128 __attribute__((mode(TI)));

extern u8 *moby_spawn(s32 arg0, s32 arg1);
extern void moby_update_bounds(void *);
extern s32 sound_play_moby(s32, s32, void *);

u8 *moby_teleport_with_effect(u8 *obj, Q128 *pos, Q128 *rot, u8 flag, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j) STACK_ARGS;

/* Creates an effect moby of class 0x1B10 that takes a moby to a new position and rotation,
   hiding it meanwhile; a moby with flag bit 0 is moved at once. Without the effect the moby is
   placed directly. Returns the effect or 0. */
u8 *moby_teleport_with_effect(u8 *moby, Q128 *position, Q128 *rotation, u8 flag, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j) {
    u8 *effect;
    u8 *effect_vars;

    effect = moby_spawn(0x1B10, 0x80);
    if (effect != 0) {
        if (flag) {
            sound_play_moby(0, 0, effect);
        } else {
            sound_play_moby(1, 0, effect);
        }
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) & 0xEFFF) | 0x42;
        effect[0x30] = 0xFF;
        *(u8 **)(effect + 0xB8) = moby;
        *(s16 *)(effect + 0x32) = 0;
        effect[0x31] = 0;
        effect_vars = *(u8 **)(effect + 0xAC);
        *(Q128 *)(effect + 0x10) = *(Q128 *)(moby + 0x10);
        effect_vars[0x2E] = e;
        effect_vars[0x2F] = f;
        *(s16 *)(effect_vars + 0x2C) = h;
        *(s32 *)(effect_vars + 0x20) = i;
        *(s32 *)(effect_vars + 0x24) = j;
        if (flag) {
            effect_vars[0x30] = 1;
        }
        if (*(u16 *)(moby + 0x34) & 1) {
            moby[0x23] = 0;
            *(u16 *)(moby + 0x34) &= 0xFFFE;
            *(s16 *)(effect_vars + 0x2A) = *(s16 *)(effect_vars + 0x2C);
            *(Q128 *)(moby + 0x10) = *position;
            *(Q128 *)(moby + 0xF0) = *rotation;
            *(s16 *)(effect_vars + 0x28) = 1;
        } else {
            *(s16 *)(effect_vars + 0x2A) = g;
            *(Q128 *)effect_vars = *position;
            *(Q128 *)(effect_vars + 0x10) = *rotation;
            *(s16 *)(effect_vars + 0x28) = 0;
        }
        moby_update_bounds(moby);
    } else {
        *(Q128 *)(moby + 0x10) = *position;
        *(Q128 *)(moby + 0xF0) = *rotation;
    }
    return effect;
}
