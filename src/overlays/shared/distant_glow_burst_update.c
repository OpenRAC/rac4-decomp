/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

#define MIN2(a, b) ((a) < (b) ? (b) : (a))
typedef struct {
    f32 full_size, current_size, size_rate;
    s16 glow_kind, sound_delay;
} GlowBurstVars;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
} GlowKind;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    GlowBurstVars *vars;
} Moby;

extern GlowKind effect_glow_kinds[];
extern s32 draw_callbacks;
extern s32 des_method_crypt_block(Moby *, GlowBurstVars *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_delete(Moby *);
extern void callback_list_append(void *, void (*)(void), Moby *);
extern void charging_shield_draw_glow(void);
extern s32 timer_tick_short(s16 *);
extern void sound_play_moby(s32, s32, Moby *);

/* Updates a distant glow burst: state 1 grows it, state 2 drains it and removes the object when
   spent. Its sound plays after a delay that grows with the distance. */
void distant_glow_burst_update(Moby *moby) {
    GlowBurstVars *vars = moby->vars;
    f32 full, rate, step;

    if (moby->state == 0) {
        if (!des_method_crypt_block(moby, vars)) {
            return;
        }
    }
    switch (moby->state) {
    case 1:
        full = vars->full_size;
        {
            f32 grow = full * 0.175f;

            grow *= vars->size_rate;
            vars->current_size += grow;
        }
        if (full <= vars->current_size) {
            vars->current_size = full;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        rate = vars->full_size * 0.0125f;
        full = vars->size_rate;
        step = rate * full;
        vars->current_size -= MIN2(step * effect_glow_kinds[vars->glow_kind].f20, effect_glow_kinds[vars->glow_kind].f20 * 0.015f);
        if (vars->current_size <= 0.0f) {
            vars->current_size = 0.0f;
            if (vars->sound_delay == 0) {
                moby_delete(moby);
                return;
            }
        }
        /* FAKEMATCH: step is not read again and this leaves no code; its mention in a second block makes flow count step as a
         * global register, so local-alloc ties the product above to the other factor. */
        if (step != 0.0f) {
            step = 0.0f;
        }
        break;
    }
    if (0.0f < vars->current_size) {
        callback_list_append(&draw_callbacks, charging_shield_draw_glow, moby);
    }
    if (vars->sound_delay != 0) {
        if (timer_tick_short(&vars->sound_delay)) {
            if (0.7f <= vars->full_size) {
                sound_play_moby(1, 0, moby);
            } else {
                sound_play_moby(0, 0, moby);
            }
        }
    }
}
