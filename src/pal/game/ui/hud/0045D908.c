#include "pal/player_slots.h"
#include "pal/global_002215D0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    int f0, f4, f8, fC, f10, f14, f18;
    unsigned int f1C;
    short f20, f22, f24;
    unsigned char f26, f27;
} State;
extern State message_state[];
extern short message_queue[];
void func_0045D908(void)
{
    message_state[0].f0 = 0;
    message_state[0].f4 = 0;
    message_state[0].f8 = -1;
    message_state[0].fC = -1;
    message_state[0].f14 = -1;
    message_state[0].f1C = 0xFFFFFFFFu;
    message_state[0].f20 = 100;
    message_state[0].f26 = 0;
    message_state[0].f27 = 0;
    message_state[0].f24 = 0;
    message_state[0].f22 = 0;
    message_queue[0] = 0;
    message_queue[1] = 0;
    message_queue[2] = 0;
}

extern s32 func_0048A230(s32 unused, s32 id, s32 *out);
extern s32 timer_tick_short(s16 *timer);

/* Report completion when the saved handle disappears or the timer reports a nonzero state. */
s32 func_0045E978(void)
{
    State *state = &message_state[0];

    if (state->f1C != 0xFFFFFFFFu) {
        if (func_0048A230((s32)&D_002215D0__pal, state->f1C, NULL) == 0) {
            state->f1C = 0xFFFFFFFFu;
            return 1;
        }
    } else if (timer_tick_short(&state->f22) != 0) {
        return 1;
    }
    return 0;
}

typedef struct {
    u8 pad00[0x1A4];
    u32 flags;
} PlayerFlags;

typedef struct {
    u8 pad00[0x2F00];
    const PlayerFlags *settings;
    u8 pad2F04[0xC];
    s32 slot;
} Player;

typedef struct {
    s32 kind;
    u8 pad04[0x18];
} Slot;

extern const Slot D_003D7DC8[];

/* Check for an active player whose slot has the requested state. */
s32 func_0045E8E8(void)
{
    s32 i;
    const Player *player;

    if (message_state[0].f10 == -1)
        return 0;

    for (i = 0, player = (const Player *)hero_list[0];
         i < PAL_PLAYER_SLOT_COUNT; player = (const Player *)hero_list[++i]) {
        if (player != NULL && D_003D7DC8[player->slot].kind == 0x11 &&
            (player->settings->flags & 0x10)) {
            return 1;
        }
    }
    return 0;
}
