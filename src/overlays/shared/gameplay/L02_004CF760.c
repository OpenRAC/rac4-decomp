#include "common.h"
#include "names/game.h"

extern s32 func_L01_00585D40(u8 *);
extern void func_L02_00538488(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void timer_tick(s32 *);
extern u8 *class_vtable_get(s32, s32, s32);
extern s32 func_L01_00585BB0(u8 *);
extern s32 text_get(s32);
extern void func_L02_00587E08(s32, s32, s32);
extern void func_L02_00587E30(s32, s32, s32, s32);

extern u8 *D_00222794;
extern u8 *D_002227AC;

/* Runs an objective over the mobys of class 0x2402: state 0 sets the time limit and counts them;
   state 1 counts down and tallies those that report done, ending when a check on the moby
   passes. Draws the count and time on the HUD. */
void func_L02_004CF760(u8 *moby) {
    u8 *pvars;

    if (func_L01_00585D40(moby) != 0) {
        return;
    }

    pvars = *(u8 **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        s32 first;
        u8 flags = moby[0xBE];
        if ((flags ^ 1) & 1) {
            first = 1;
            moby[0xBE] = flags | 1;
        } else {
            first = 0;
        }
        if (first != 0) {
            u8 *other;
            moby[0x30] = 0xFF;
            *(s32 *)(pvars + 0x70) = (s32)((f32)*(s32 *)(pvars + 0x6C) * 60.0f);
            func_L02_00538488(moby);
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
            for (other = D_00222794; other < D_002227AC; other += 0x100) {
                if (*(s16 *)(other + 0xBC) == 0x2402) {
                    *(s32 *)(pvars + 0x74) += 1;
                }
            }
        } else {
            moby_set_state(moby, 1, -1);
        }
    } else if (moby[0x20] == 1) {
        u8 *target;
        if (*(s32 *)(pvars + 0x6C) > 0) {
            timer_tick((s32 *)(pvars + 0x70));
        }
        *(s32 *)(pvars + 0x78) = 0;
        for (target = D_00222794; target < D_002227AC; target += 0x100) {
            if (*(s16 *)(target + 0xBC) == 0x2402) {
                u8 *vtable = class_vtable_get(0x2402, 0x14, 8);
                if (vtable != 0 && *(void **)(vtable + 4) != 0) {
                    if (((s32 (*)(u8 *))*(void **)(vtable + 4))(target) != 0) {
                        *(s32 *)(pvars + 0x78) += 1;
                    }
                }
            }
        }
        if (func_L01_00585BB0(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
    }

    if (*(s32 *)(pvars + 0x6C) > 0) {
        func_L02_00587E08(0, text_get(0x255D), *(s32 *)(pvars + 0x70));
    }
    func_L02_00587E30(0, text_get(0x255C), *(s32 *)(pvars + 0x78), *(s32 *)(pvars + 0x74));
}
