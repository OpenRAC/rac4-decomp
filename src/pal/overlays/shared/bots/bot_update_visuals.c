/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x23];
    u8 alpha;
    u8 pad24[0x12];
    u16 f36;
    u8 pad38[0xAC - 0x38];
    Vars *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q fC0;
    vu0_q fD0;
} Moby;

struct Vars {
    u8 pad000[0xAC];
    Moby *fAC;
    u8 pad0B0[0x482 - 0xB0];
    u8 f482;
    u8 pad483[0x490 - 0x483];
    u8 f490[0x80];
    u8 f510[0xE0];
    Moby *weapon_moby;
    u8 pad5F4[0x614 - 0x5F4];
    u8 f614;
    u8 pad615[0x61F - 0x615];
    u8 f61F;
    u8 pad620[4];
    u8 flash_timer;
};

extern s32 draw_callbacks;
extern s32 moby_motion_update(Moby *);
extern s64 bot_is_dead(void *);
extern void moby_joint_modifier_drive(void *, void *, s32, f32, f32);
extern void int_move_toward(s32 *, s32, s32);
extern s32 rand_below_pal(s32);
extern s32 timer_tick_byte(u8 *);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern s32 draw_callback_queue_add(void *, void *, s32);
extern void bot_mark_tactical_map(void *, s32);
extern void blade_weapon_draw_glow(Moby *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void moby_apply_neutral_light(Moby *);

/* Updates the bot's two aims, fades it and its gun in with a tint that flickers, and starts its two draws. */
void bot_update_visuals(Moby *moby) {
    Vars *vars;
    s32 amount;

    moby_motion_update(moby);
    if (bot_is_dead(moby) != 0) {
        return;
    }
    vars = moby->vars;
    moby_joint_modifier_drive(vars->weapon_moby, vars->f490, 6, 0.14400001f, 0.8640001f);
    moby_joint_modifier_drive(vars->weapon_moby, vars->f510, 4, 0.0432f, 0.43200004f);
    if (vars->f61F != 0) {
        s32 color, red, green, blue, alpha;

        amount = vars->f61F;
        int_move_toward(&amount, 0xFF, 4);
        if ((vars->f61F = *(u8 *)&amount) < 0xFF) {
            vu0_q scale = vu0_float_x((f32)amount / 255.0f);

            moby->fC0 = vu0_scale_xyz(moby->fC0, scale);
            moby->fD0 = vu0_scale_xyz(moby->fD0, scale);
            vars->fAC->fC0 = vu0_scale_xyz(vars->fAC->fC0, scale);
            scale = vu0_float_x((f32)amount / 255.0f);
            vars->fAC->fD0 = vu0_scale_xyz(vars->fAC->fD0, scale);
        }
        if (rand_below_pal(8) == 0) {
            vars->flash_timer = 8;
        } else {
            timer_tick_byte(&vars->flash_timer);
        }
        color = color_mix_pal(0x40209010, 0x9020FF10, (f32)vars->flash_timer / 8.0f);
        red = (color >> 16) & 0xFF;
        green = (color >> 8) & 0xFF;
        blue = color & 0xFF;
        alpha = color >> 24;
        moby_set_rgb_pal(moby, red, green, blue);
        moby->alpha = alpha - (amount >> 3);
        moby->f36 |= 8;
        moby_set_rgb_pal(vars->fAC, red, green, blue);
        vars->fAC->alpha = alpha - (amount >> 3);
        vars->fAC->f36 |= 8;
    }
    if (vars->f482 == 0) {
        draw_callback_queue_add(bot_mark_tactical_map, moby, 0);
    }
    if (vars->f614 != 0) {
        callback_list_append_pal(&draw_callbacks, blade_weapon_draw_glow, moby);
    }
    if (moby->class_id == 0x246D && vars->weapon_moby != 0) {
        moby_apply_neutral_light(moby);
        moby_apply_neutral_light(vars->weapon_moby);
    }
}
