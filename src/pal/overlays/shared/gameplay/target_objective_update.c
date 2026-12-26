#include "common.h"
#include "pal/global_00222894.h"
#include "pal/l01_0046DD08.h"
#include "pal/moby_class.h"
#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

extern u8 *moby_pool_end;
extern s32 mission_moby_take_out_if_marked(u8 *);
extern void func_L00_006D7268(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern s32 challenge_check_result(u8 *);
extern s32 text_get(s32);
extern void hud_popup_show_time_default(s32, s32, s32);
extern void hud_counter_show_default(s32, s32, s32, s32);

/* First-seen setup and per-state counters for class 0x2402, then the two status lines. */
void target_objective_update(u8 *moby) {
    u8 *vars;
    u8 *scan;
    u8 *cursor;
    void *entry;
    s32 (*fn)(u8 *);
    s32 fresh;

    if (mission_moby_take_out_if_marked(moby) != 0) {
        return;
    }
    vars = (u8 *)((PalObject *)moby)->data;
    if (moby[0x20] == 0) {
        if (((moby[0xBE] ^ 1) & 1) != 0) {
            moby[0xBE] |= 1;
            fresh = 1;
        } else {
            fresh = 0;
        }
        if (fresh != 0) {
            moby[0x30] = 0xFF;
            *(s32 *)(vars + 0x70) = (s32)((f32)*(s32 *)(vars + 0x6C) * 50.0f);
            func_L00_006D7268(moby);
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
            for (scan = moby_array; scan < moby_pool_end; scan += 0x100) {
                if (((PalMobyClassView *)scan)->classId == 0x2402) {
                    *(s32 *)(vars + 0x74) += 1;
                }
            }
        } else {
            func_00474368(moby, 1, -1);
        }
    } else if (moby[0x20] == 1) {
        if (*(s32 *)(vars + 0x6C) > 0) {
            timer_tick_pal((s32 *)(vars + 0x70));
        }
        *(s32 *)(vars + 0x78) = 0;
        for (cursor = moby_array; cursor < moby_pool_end; cursor += 0x100) {
            if (((PalMobyClassView *)cursor)->classId == 0x2402) {
                entry = class_vtable_get(0x2402, 0x14, 8);
                if (entry != 0) {
                    fn = *(s32 (**)(u8 *))((u8 *)entry + 4);
                    if (fn != 0 && fn(cursor) != 0) {
                        *(s32 *)(vars + 0x78) += 1;
                    }
                }
            }
        }
        if (challenge_check_result(moby) != 0) {
            func_00474368(moby, 2, -1);
        }
    }
    if (*(s32 *)(vars + 0x6C) > 0) {
        hud_popup_show_time_default(0, text_get(0x255D), *(s32 *)(vars + 0x70));
    }
    hud_counter_show_default(0, text_get(0x255C), *(s32 *)(vars + 0x78), *(s32 *)(vars + 0x74));
}
