#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 gui_context_current(void);
extern void hud_counter_create(s32);
extern void text_format_signed_number(void *, s32, s32);
extern s32 player_progress[];
extern s32 hud_counter_states_short[];

/* Builds the current player's counter HUD, starts it at the current value and restarts its
   fade-in. */
void hud_counter_reset(void) {
    s32 offset;
    void *counter;
    s32 value;

    offset = gui_context_current() * 0x50;
    counter = (void *)((char *)hud_counter_states_short + offset);

    hud_counter_create(0x50);

    value = player_progress[0];
    *(s32 *)((char *)counter + 0x28) = value;
    *(s32 *)((char *)counter + 0x2C) = value;

    text_format_signed_number((void *)((char *)counter + 8), value, 0);

    *(s32 *)counter = 0;
}
