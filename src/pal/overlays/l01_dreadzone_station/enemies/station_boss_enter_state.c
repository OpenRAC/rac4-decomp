/* cflags: -mvu0-use-vf0-vf2 */
/* PAL version of func_L01_0050AF48: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 help_message_show_with_cooldown(s16 arg0, s16 arg1, u32 arg2, s32 arg3);
extern void moby_set_anim(void *, s32, s32, f32);
extern void station_boss_set_move_target_pal(void *arg0, s32 arg1);
extern s32 station_boss_choose_attack_state_pal(void *arg0, s32 arg1, s32 arg2);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern vu0_q D_L01_00223EB0[];
extern s32 game_frame_count;

/* Enter a new state: set up the animation and follow-up for each one. */
void station_boss_enter_state(u8 *obj, s32 state, s32 arg2, s32 depth)
{
    u8 *pvar = *(u8 **)(obj + 0xAC);

    if (arg2 != -1)
        obj[0x69] = arg2;
    if (depth >= 6)
        state = 4;
    switch (state) {
    case 4:
        pvar[0x85] = 2;
        if (obj[0x54] != 2)
            moby_set_anim(obj, 2, 5, 0.0f);
        {
            u8 *p = *(u8 **)(pvar + 0x320);
            if (p != 0)
                *(vu0_q *)(pvar + 0x710) = *(vu0_q *)(p + 0x10);
        }
        func_L01_00591BD8(obj, 4, -1);
        break;
    case 14:
        pvar[0x85] = 2;
        if (obj[0x54] != 0)
            moby_set_anim(obj, 0, 5, 0.0f);
        func_L01_00591BD8(obj, 14, -1);
        break;
    case 6:
        if (*(s32 *)(pvar + 0x6C8) > 0) {
            if (station_boss_choose_attack_state_pal(obj, 14, 0) == 0) {
                *(s32 *)(pvar + 0x74C) = 14;
                station_boss_set_move_target_pal(obj, 2);
                station_boss_enter_state(obj, 17, -1, depth);
            }
        } else {
            pvar[0x85] = 2;
            if (obj[0x54] != 5)
                moby_set_anim(obj, 5, 8, 0.0f);
            func_L01_00591BD8(obj, 6, -1);
        }
        break;
    case 7:
        if (*(s32 *)(pvar + 0x6C8) > 0) {
            station_boss_enter_state(obj, 4, arg2, depth + 1);
        } else {
            vu0_q diff;
            vu0_q sq[1];
            f32 lim;

            /* do/while(0): weight lever; keeps the limit's li.s below the vsub. */
            do {
            __asm__("lqc2 %0, 0x10(%1)\n\tlqc2 $vf2, 0x0(%2)\n\tvsub.xyz %0, %0, $vf2"
                    : "=&j"(diff) : "r"(obj), "r"(D_L01_00223EB0) : "vf2");
            } while (0);
            lim = 420.25f;
            __asm__("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y" : "=j"(diff) : "0"(diff));
            sq[0] = diff;
            if (vec_x(sq[0]) > lim) {
                *(s32 *)(pvar + 0x74C) = 7;
                station_boss_set_move_target_pal(obj, 0);
                station_boss_enter_state(obj, 17, arg2, depth);
            } else {
                pvar[0x85] = 2;
                if (obj[0x54] != 13)
                    moby_set_anim(obj, 13, 8, 0.0f);
                if (game_frame_count - *(s32 *)(pvar + 0x810) > 750)
                    help_message_show_with_cooldown(0x2AC6, 0x41A, 0x1770, 2);
                func_L01_00591BD8(obj, 7, -1);
            }
        }
        break;
    case 10:
        {
            u8 *p = *(u8 **)(pvar + 0x6A0);
            if (p != 0 && *(s16 *)(p + 0xBC) == 0x26C7 && p[0x20] != 0xFE && p[0x20] != 0xFD) {
                station_boss_enter_state(obj, 7, arg2, depth + 1);
            } else {
                pvar[0x85] = 2;
                if (obj[0x54] != 10)
                    moby_set_anim(obj, 10, 8, 0.0f);
                func_L01_00591BD8(obj, 10, -1);
            }
        }
        break;
    case 19:
        pvar[0x85] = 2;
        obj[0x55] |= 0x10;
        if (obj[0x54] != 23)
            moby_set_anim(obj, 23, 8, 0.0f);
        func_L01_00591BD8(obj, 19, -1);
        break;
    case 3:
    case 16:
    case 17:
        pvar[0x85] = 0;
        func_L01_00591BD8(obj, state, -1);
        break;
    default:
        func_L01_00591BD8(obj, state, -1);
        break;
    }
}
