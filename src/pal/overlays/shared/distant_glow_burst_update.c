/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

/* The data of the object: its full size, its present size, the speed, its kind and a count of frames. */
typedef struct {
    f32 full_size;
    f32 current_size;
    f32 size_rate;
    s16 glow_kind;
    s16 sound_delay;
} GlowBurstVars;

/* A moby: its state and the data of its class. */
typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    GlowBurstVars *vars;
} Moby;

/* The settings of a kind of object; f20 scales how fast it goes. */
typedef struct {
    u8 pad00[0x20];
    f32 f20;
    u8 pad24[0x28 - 0x24];
} GlowKind;

extern s32 D_00222B9C;
extern GlowKind effect_glow_kinds[];
extern s32 des_method_crypt_block(Moby *, GlowBurstVars *);
extern void func_00474368(void *, s32, s32);
extern void moby_delete_pal(void *);
extern void callback_list_append_pal(void *, void (*)(), void *);
extern s32 timer_tick_short(s16 *);
extern void sound_play_moby_pal(s32, s32, void *);
extern void charging_shield_draw_glow(u8 *);

/* Grows the object in state 1, shrinks it in state 2 until it is removed, and draws it while it has a size. */
void distant_glow_burst_update(Moby *moby) {
    GlowBurstVars *vars = moby->vars;
    f32 change;

    if (moby->state == 0 && !des_method_crypt_block(moby, vars)) {
        return;
    }
    switch (moby->state) {
    case 1: {
        f32 part = vars->full_size * 0.13078438f;

        change = part * vars->size_rate;
        vars->current_size += change;
        if (vars->current_size >= vars->full_size) {
            vars->current_size = vars->full_size;
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 a, b;

        a = vars->full_size * 0.008496755f;
        a *= vars->size_rate;
        b = effect_glow_kinds[vars->glow_kind].f20 * 0.018000001f;
        change = a * effect_glow_kinds[vars->glow_kind].f20;
        change = change < b ? b : change;
        vars->current_size -= change;
        if (vars->current_size <= 0.0f) {
            vars->current_size = 0.0f;
            if (vars->sound_delay == 0) {
                moby_delete_pal(moby);
                return;
            }
        }
        break;
    }
    }
    if (vars->current_size > 0.0f) {
        callback_list_append_pal(&D_00222B9C, charging_shield_draw_glow, moby);
    }
    if (vars->sound_delay != 0 && timer_tick_short(&vars->sound_delay)) {
        if (vars->full_size >= 0.7f) {
            sound_play_moby_pal(1, 0, moby);
        } else {
            sound_play_moby_pal(0, 0, moby);
        }
    }
}
