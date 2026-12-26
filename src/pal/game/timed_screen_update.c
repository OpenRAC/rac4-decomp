#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct State {
    u16 kind;
    s16 count;
    u8 pad[0x10];
    s32 last;
} State;
extern State level_change_state;
extern s32 timed_screen_timer;
extern s32 timer_tick_pal(s32 *);
extern void screen_fade_update(s32, s32, s32, s32);
s32 timed_screen_update(s32 unused)
{
    s32 done = timer_tick_pal(&timed_screen_timer) != 0;
    screen_fade_update(level_change_state.count, 250, 12, 12);
    return done;
}
