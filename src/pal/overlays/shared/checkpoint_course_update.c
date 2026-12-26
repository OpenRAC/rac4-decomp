#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Vars {
    u8 pad0[0x84];
    s16 x84;
    s16 x86;
    u8 pad88;
    u8 x89;
    u8 x8A;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars *pvars;
} Moby;

extern s32 game_state;
extern s32 current_level;
extern s32 current_challenge_id;
extern u16 D_001F6808[];
extern s32 is_multiplayer;
extern s32 local_play_mode;

extern s32 mission_moby_take_out_if_marked(void *);
extern void checkpoint_course_init(Moby *m);
extern s32 timer_tick_short(s16 *p);
extern void sound_play_moby_pal(s32 a, s32 b, Moby *m);
extern s32 challenge_check_result(Moby *m);
extern void func_00474368(Moby *m, s32 a, s32 b);
extern s32 text_get(s32 id);
extern void hud_counter_show_default(s32 a, s32 b, s32 c, s32 d);
extern void hud_popup_show_time_default(s32 a, s32 b, s32 c);

// Per-frame update of a moby with a counter at vars+0x84: calls `sound_play_moby_pal` at some counter values, then calls `hud_counter_show_default` and `hud_popup_show_time_default` for player 0 (and player 1 when `local_play_mode` == 1).
void checkpoint_course_update(Moby *m) {
    Vars *v;

    if (game_state == 2) {
        return;
    }
    if (mission_moby_take_out_if_marked(m) != 0) {
        return;
    }
    if (m->state == 0) {
        checkpoint_course_init(m);
    }
    v = m->pvars;
    if (m->state == 1) {
        if (current_level != 2 || current_challenge_id != 4 || D_001F6808[0] != 0) {
            if (timer_tick_short(&v->x84) != 0) {
                sound_play_moby_pal(1, 0x130, m);
            } else if ((v->x86 * 50 >= v->x84 && v->x84 % 50 == 0) || v->x84 % 3000 == 0) {
                sound_play_moby_pal(0, 0x130, m);
            }
        }
        if (challenge_check_result(m) != 0) {
            func_00474368(m, 2, -1);
        }
    }
    hud_counter_show_default(0, text_get(0x255C), v->x89, v->x8A);
    hud_popup_show_time_default(0, text_get(0x255D), v->x84);
    if (is_multiplayer == 0 && local_play_mode == 1) {
        hud_counter_show_default(1, text_get(0x255C), v->x89, v->x8A);
        hud_popup_show_time_default(1, text_get(0x255D), v->x84);
    }
}
