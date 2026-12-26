#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void func_L00_006EC390(s32 *, void *, s32);
extern void pad_glow_draw_for_hero();
extern void hero_start_move_to_point(void *, void *, void *, s32, f32);
typedef struct { u8 pad0[0x70]; s32 slot_timers[10]; s32 f98[10]; } PromptPadVars;
extern u8 *moby_array_start;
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
        func_L00_006EC390(arg1, &index, 4);
        func_L00_006EC390(arg1, &data, 0x10);
        func_L00_006EC390(arg1, &value, 4);
        func_L00_006EC390(arg1, &flag, 4);
        func_L00_006EC390(arg1, &slot, 4);
        if (hero_list_full[index] != 0) {
            hero_start_move_to_point(hero_list_full[index], &data, moby_array_start + (slot << 8), 0x3E, value);
            hero_list_full[index][0x266E] = flag;
            state->slot_timers[index] = 0x3C;
            state->f98[index] = slot;
            pad_glow_draw_for_hero(arg0, hero_list_full[index]);
        }
    } else if (kind == 10) {
        func_L00_006EC390(arg1, &other, 4);
        state->slot_timers[other] = -0x3C;
    }
}
