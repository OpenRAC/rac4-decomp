#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void guber_event_read(s32 *, void *, s32);
extern void pad_glow_draw_for_hero();
extern void hero_start_move_to_point(void *, void *, void *, s32, f32);
typedef struct { u8 pad0[0x70]; s32 slot_timers[10]; s32 f98[10]; } PromptPadVars;
#include "pal/global_00222894.h"
extern u8 *hero_list_full[];

// Read a network message and update an object's per-slot timers.
void prompt_pad_handle_message(void *arg0, s32 *arg1) {
    s32 index;
    u128 data;
    f32 value;
    s32 flag;
    s32 slot;
    s32 other;
    PromptPadVars *state;
    u32 kind;

    kind = *arg1 & 0xF;
    state = *(PromptPadVars **)((u8 *)arg0 + 0xAC);
    if (kind < 10) {
        guber_event_read(arg1, &index, 4);
        guber_event_read(arg1, &data, 0x10);
        guber_event_read(arg1, &value, 4);
        guber_event_read(arg1, &flag, 4);
        guber_event_read(arg1, &slot, 4);
        if (hero_list_full[index] != 0) {
            hero_start_move_to_point(hero_list_full[index], &data, D_00222894 + (slot << 8), 0x34, value);
            hero_list_full[index][0x266E] = flag;
            state->slot_timers[index] = 0x32;
            state->f98[index] = slot;
            pad_glow_draw_for_hero(arg0, hero_list_full[index]);
        }
    } else if (kind == 10) {
        guber_event_read(arg1, &other, 4);
        state->slot_timers[other] = -0x32;
    }
}
