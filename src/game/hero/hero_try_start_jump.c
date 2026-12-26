#include "common.h"
#include "names/game.h"

typedef struct HeroMethods HeroMethods;
typedef struct Hero Hero;
struct HeroMethods {
    char _p0[0x3C];
    void (*set_state)(Hero *, s32, s32, s32, s32);
};
struct Hero {
    char _p0[0x14];
    HeroMethods *methods;
    char _p18[0x2D8];
    s32 f2F0;
    char _p2F4[0x300];
    s16 strafe_timer;
    char _p5F6[0x14EA];
    s32 view_mode;
    char weapon_pullback_velocity[0x141C];
    s32 pad;
    char _p2F04[0xC];
    s32 player_index;
};

s32 pad_pressed_within(s32, s32, void *, s32);
s32 pad_button_remap_for_player(s32, s32);
s32 func_00515718(Hero *);
void hero_get_step_offset_from_direction(Hero *);

/* If the button that stands for 0x40 was pressed within the given number of frames, switches the
   hero to state 7 (probably a jump) if check_only is zero and the value at 0x2F0 is set. Returns
   1 when it switches, 0 otherwise. */
s32 hero_try_start_jump(Hero *hero, s32 window_frames, s32 check_only)
{
    s32 pad[8];
    s32 buf[4];
    s32 v;

    if (pad_pressed_within(pad_button_remap_for_player(0x40, hero->player_index), window_frames, buf, hero->pad) == 0) {
        return 0;
    }
    hero_get_step_offset_from_direction(hero);
    pad_button_remap_for_player(8, hero->player_index);
    if (hero->strafe_timer == 0) {
        v = hero->view_mode;
        if (v == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) != 0 && func_00515718(hero) != v) {
            func_00515718(hero);
        }
    }
    if (check_only == 0) {
        if (hero->f2F0 != 0) {
            hero->methods->set_state(hero, 7, 1, 0, 1);
            return 1;
        }
        return 0;
    }
    return 0;
}
