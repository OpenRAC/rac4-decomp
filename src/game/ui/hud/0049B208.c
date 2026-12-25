#include "common.h"
#include "names/game_data.h"

typedef struct MenuState {
    u8 unknown0[4];
    s32 page;
    s32 nextMode;
    s32 depth;
    u8 history[0x2C];
} MenuState;
typedef struct MenuPage {
    u32 unknown0;
    void (*leave)(s32 context);
    u32 unknown8[2];
} MenuPage;
extern MenuState D_00306DC0[];
extern MenuPage D_003D8E68[];
extern s32 is_online_game;
extern void func_0049B148(s32 context, s32 mode);
extern void func_0049B2F8(s32 context, s32 mode);

static inline u32 addressAdd(u32 base, u32 offset)
{
    return base + offset;
}

/* Leaves the current menu page and goes back to the previous one in the history, or calls
   func_0049B2F8 with -1 when there is none. */
void func_0049B208(s32 player)
{
    s32 context = 0;
    MenuState *state;
    void (*leave)(s32);
    if (is_online_game == 1) {
        context = player;
    }
    state = (MenuState *)((u32)D_00306DC0 + (u32)context * sizeof(MenuState));
    leave = ((MenuPage *)((u32)D_003D8E68 + (u32)state->page * sizeof(MenuPage)))->leave;
    if (leave) {
        leave(context);
    }
    if (state->depth > 0) {
        state->depth--;
        func_0049B148(context, *(s32 *)(addressAdd((u32)state, (u32)state->depth * 4) + 0x10));
    } else {
        func_0049B2F8(context, -1);
    }
}
