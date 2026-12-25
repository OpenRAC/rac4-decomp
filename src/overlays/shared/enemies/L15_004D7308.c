#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005A00F8(void);
extern void func_L00_005B0038(void *, void *, s32);
extern void func_L00_005CBF20(s32);
extern void control_boss_switch_group(void *arg0, s32 arg1, s32 arg2);
extern void func_L15_004D74D0();
extern void func_L15_004D80A8(void *);
extern void control_boss_update_parts(void *);
extern void control_boss_closeup_camera(void *);
extern void control_boss_update_attacks(void *);
extern void func_L15_004DBBD0(void *);
extern void func_L15_004DC2D0(void *);
extern void func_L15_004DEF50(void);
extern void func_L15_004DF920(void);
extern void func_L15_004DFE90(void);
extern void func_L15_004E3BA0(void *arg0, s32 arg1);
extern s32 game_state;
extern s32 game_frame_count;
extern s32 D_22241C;
s32 D_0022213C = 0;

/* Per-frame update of the level's boss: during scenes or the first 60 frames it hides the boss
   and its partner; otherwise shows them, runs the update for the current form (+0x69) and queues
   the beam and spark drawing. */
void func_L15_004D7308(u8 *moby) {
    s32 v;

    func_L15_004D74D0();
    if (D_0022213C != 0 && moby[0x20] != 3) {
        func_L00_005CBF20(D_0022213C);
        D_0022213C = 0;
    }
    if (func_L00_005A00F8() == 0) {
        v = game_state;
        if (v != 2) {
            if (v != 1) {
                if (game_frame_count >= 0x3C) {
                    goto active;
                }
            }
        }
    }
    {
        u8 *o;

        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        o = *(u8 **)(moby + 0xAC);
        *(u16 *)(*(u8 **)(o + 0x104) + 0x34) |= 1;
        (*(u8 **)(o + 0x104))[0x31] = 0;
        control_boss_switch_group(moby, 0, 1);
        control_boss_update_parts(moby);
        control_boss_closeup_camera(moby);
        return;
    }

active:
    {
        u8 *o;

        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= 0xFFFE;
        o = *(u8 **)(moby + 0xAC);
        *(u16 *)(*(u8 **)(o + 0x104) + 0x34) &= 0xFFFE;
        (*(u8 **)(o + 0x104))[0x31] = 1;
    }
    switch (moby[0x69]) {
    case 1:
        control_boss_switch_group(moby, 1, 1);
        func_L15_004E3BA0(moby, 1);
    case 3:
        control_boss_update_attacks(moby);
        break;
    case 2:
        func_L15_004DC2D0(moby);
        break;
    case 4:
        func_L15_004DBBD0(moby);
        break;
    }
    func_L15_004D80A8(moby);
    func_L00_005B0038(&D_22241C, (void *)func_L15_004DEF50, (s32)moby);
    func_L00_005B0038(&D_22241C, (void *)func_L15_004DF920, (s32)moby);
    func_L00_005B0038(&D_22241C, (void *)func_L15_004DFE90, (s32)moby);
}
