/* cflags: -ffast-math */
#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern void func_L15_004DD510(u8 *object, u16 value, f32 amount);
extern void func_L00_005E75B0(void *obj, s32 a, s32 b, f32 c);
extern void control_boss_switch_group(void *arg0, s32 arg1, s32 arg2);
extern void control_boss_say_form_two(u8 *arg0, s32 arg1);
extern s32 func_L00_005E6058(void *, s32, s32);
extern f32 float_move_toward(f32 *state, f32 value, f32 limit);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern u8 *hero_list_short[];
extern s16 control_boss_first_attack_done;

/* Update of the boss's second form: on first run sets its pose and says a line; once all players
   pass an animation check it may start the next step and sets its health to at least 100. */
void control_boss_update_form_two(u8 *moby) {
    u8 *vars;
    u8 **s0;
    u8 *a0;
    s32 s2;
    s32 s4;
    s32 flag;
    s32 v;
    f32 f;

    v = moby[0xBE];
    vars = *(u8 **)(moby + 0xAC);
    if ((v & 2) == 0) {
        flag = 1;
        moby[0xBE] = (u8)(v | 2);
    } else {
        flag = 0;
    }
    if (flag != 0) {
        func_L15_004DD510(moby, 3, 3.0f);
        if (moby[0x54] != 0xB) {
            func_L00_005E75B0(moby, 0xB, 0xA, 0.0f);
        }
        control_boss_switch_group(moby, 0, 0);
        control_boss_say_form_two(moby, 0);
    }
    if (*(s16 *)(vars + 0x302) == 1) {
        s4 = 1;
        s2 = 9;
        float_move_toward((f32 *)(vars + 0x260), 1.0f, 0.0166666675f);
        s0 = hero_list_short;
        a0 = *s0;
        do {
            if (a0 != 0) {
                a0 += 0xA0;
                if (func_L00_005E6058(a0, *(s32 *)(vars + 0x204), 0) == 0) {
                    s4 = 0;
                }
            }
            s0 += 1;
            s2 -= 1;
            a0 = *s0;
        } while (s2 >= 0);
        {
            s32 w = *(s32 *)(vars + 0x1E4);
            if (s4 != 0) {
                if (w == 0) {
                    control_boss_switch_group(moby, 1, 0);
                }
            } else if (w != 0) {
                control_boss_switch_group(moby, 0, 0);
            }
        }
        if (s4 != 0 && *(s32 *)(vars + 0x1E8) == 0 && *(f32 *)(vars + 0x32C) != 0.0f) {
            moby_set_state_level(moby, 0, 3);
            f = *(f32 *)(vars + 0x50);
            *(f32 *)(vars + 0x50) = (f > 100.0f) ? f : 100.0f;
            control_boss_first_attack_done = 0;
            control_boss_say_form_two(moby, 1);
        }
    }
    *(u16 *)(moby + 0x6A) = (u16)(*(u16 *)(moby + 0x6A) + 1);
}
