#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_state;
extern s32 game_frame_count;
extern u8 *moby_array;

extern void message_trigger_init(u8 *);
extern s32 func_L00_005A1078(void);
extern s32 timer_tick_pal(void *);
extern s32 area_contains_any_player(s32);
extern s32 squad_condition_is_met(void *, void *);
extern void message_trigger_pick_message(u8 *, s32 *, s32 *);
extern s32 message_trigger_play(u8 *, s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern void squad_notice_add_for_moby(u8 *, s32);

static inline s32 once(u8 *moby) {
    if ((moby[0xBE] ^ 1) & 1) {
        moby[0xBE] |= 1;
        return 1;
    }
    return 0;
}

/* Update of a message trigger object: after a delay, when its condition is met, it picks one of
   up to four messages and requests it, then cools down or retires (plays left at pvar+0x93). */
void message_trigger_update(u8 *moby) {
    u8 *pvars;
    s32 ok;
    u8 low;
    u8 hit;
    u8 x94;
    s32 flag;
    s32 t;
    s32 pos[2];

    pvars = *(u8 **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 0:
        message_trigger_init(moby);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (func_L00_005A1078() != 0) {
            return;
        }
        if (game_state == 2) {
            return;
        }
        if (*(s32 *)(pvars + 0x80) != -1) {
            timer_tick_pal(pvars + 0x80);
        }
        if ((game_frame_count & 0xF) != (((s32)moby >> 8) & 0xF)) {
            return;
        }
        if (once(moby) && moby[0x68] != 2) {
            *(s32 *)(pvars + 0x80) = (f32)*(s32 *)(pvars + 0x74) * 50.0f;
        }
        ok = 0;
        if (*(s32 *)(pvars + 0x70) == -1 || area_contains_any_player(*(s32 *)(pvars + 0x70)) != 0) {
            ok = 1;
        }
        low = 0;
        if (ok) {
            low = (u32)(*(s32 *)(pvars + 0x80) + 1) < 2;
        }
        hit = 0;
        t = moby[0xBE] & 4;
        flag = t != 0;
        if (squad_condition_is_met(pvars, 0) != 0) {
            hit = low;
            x94 = pvars[0x94];
        } else {
            x94 = pvars[0x94];
        }
        if (x94 != 0) {
            if (!flag) {
                return;
            }
            if (!hit) {
                return;
            }
        } else {
            if (flag) {
                goto go;
            }
            if (!hit) {
                return;
            }
        }
    go:
        message_trigger_pick_message(moby, &pos[0], &pos[1]);
        if (pos[0] == -1) {
            return;
        }
        if (message_trigger_play(moby, pos[0], pos[1]) == 0) {
            return;
        }
        if (*(s32 *)(pvars + 0x78) != -1) {
            s32 n = pvars[0x93];
            if ((u8)n >= 2) {
                if ((u8)n != 0xFF) {
                    pvars[0x93] = n - 1;
                }
                func_00474368(moby, 2, -1);
                break;
            }
        }
        func_00474368(moby, 3, -1);
        break;
    case 2:
        if (once(moby)) {
            *(s32 *)(pvars + 0x80) = (f32)*(s32 *)(pvars + 0x78) * 50.0f;
        }
        if (timer_tick_pal(pvars + 0x78) != 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (once(moby) && *(s32 *)(pvars + 0x7C) >= 0) {
            squad_notice_add_for_moby(moby_array + (*(s32 *)(pvars + 0x7C) << 8), 0);
        }
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
