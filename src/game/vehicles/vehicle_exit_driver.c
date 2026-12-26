/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x1C - 0xC];
} PromptSlot;

typedef struct {
    u8 pad[0x34];
    u8 pad34[8];
    void (*set_state)(u8 *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*get_player_index)(u8 *);
} Methods;

extern s32 game_frame_count;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern PromptSlot prompt_slots[];
extern s32 vehicle_exit_step_direction;
extern void ui_overlays_request_forward(s32, s32, s32);

/* Returns whether a equals b. */
static __inline__ s32 eq(s32 a, s32 b) {
    return a == b;
}

/* Returns whether the hero is in the given state; 0 without the +0x2EFC object or with its
   +0x27B flag clear. */
static __inline__ s64 is_state(u8 *hero, s32 state) {
    s64 r = 0;
    u8 *camera = *(u8 **)(hero + 0x2EFC);
    if (camera != 0 && camera[0x27B] != 0)
        r = eq(*(s32 *)(hero + 0x25CC), state);
    return r;
}

/* Takes the driver out of the vehicle and restores his state and camera. With swap set he is
   instead kept as the pending driver. */
void vehicle_exit_driver(u8 *vehicle, u8 *hero, s32 clear_flag, s32 swap) {
    u8 saved_flag = hero[0x2662];

    *(s32 *)(vehicle + 0x2B8) = 0;
    *(u8 **)(vehicle + 0x328) = 0;
    if (hero != 0) {
        if (*(s32 *)(vehicle + 0x2D8) & 0x4800000)
            *(u16 *)(*(u8 **)(hero + 0x2EF0) + 0x34) &= 0xF7FF;
        *(s32 *)(hero + 0x2F4C) = *(s32 *)(vehicle + 0x2B0);
        *(s32 *)(hero + 0x2F50) = game_frame_count;
        *(s32 *)(hero + 0x3E8) = 0x3C;
        *(s32 *)(hero + 0x2EF4) = 0;
        *(s32 *)(hero + 0x2F18) = 0;
        *(s32 *)(hero + 0xB0) = 0;
        *(s32 *)(hero + 0xB4) = 0;
        if (swap != 0) {
            *(u8 **)(vehicle + 0x328) = hero;
            hero[0x2662] = 1;
        } else if (!(is_state(hero, 0x31) & 0xFF)) {
            (*(Methods **)(hero + 0x14))->set_state(hero, 0, 1, 0, 1);
            if (clear_flag != 0)
                hero[0x2662] = 0;
            else
                hero[0x2662] = saved_flag;
        }
        vehicle[0x2FC] = 0;
        if (++*(s16 *)(vehicle + 0x2E6) >= 4)
            *(s16 *)(vehicle + 0x2E6) = 0;
        prompt_slots[*(s32 *)(hero + 0x2F10)].w0 = 5;
        prompt_slots[*(s32 *)(hero + 0x2F10)].w8 = 15;
        if (hero[0x266D] != 0) {
            ui_overlays_request_forward((*(Methods **)(hero + 0x14))->get_player_index(hero), 1, 1);
            if (is_online_game == 0 && D_0021EDD8 == 1)
                ui_overlays_request_forward((*(Methods **)(hero + 0x14))->get_player_index(hero), 8, 1);
            if (*(s32 *)(hero + 0x25CC) != 0x71) {
                vu0_q step = vu0_resize_copy(*(vu0_q *)&vehicle_exit_step_direction, *(f32 *)(hero + 0x1AFC));
                vu0_q pos = *(vu0_q *)(hero + 0xA0);
                *(vu0_q *)(hero + 0x1950) = vu0_add_xyz(pos, step);
            }
        }
    }
    if (*(u8 **)(vehicle + 0x2BC) != 0) {
        *(s32 *)(*(u8 **)(vehicle + 0x2B0) + 0xB8) = *(s32 *)(*(u8 **)(vehicle + 0x2BC) + 0x2EF0);
    } else {
        (*(u8 **)(vehicle + 0x2B0))[0xBE] &= 0xF7;
        (*(u8 **)(vehicle + 0x2B0))[0xBE] &= 0xEF;
        *(s32 *)(*(u8 **)(vehicle + 0x2B0) + 0xB8) = 0;
    }
}
