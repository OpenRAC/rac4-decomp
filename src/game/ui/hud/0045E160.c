/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/0045D908.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/player_slots.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 D_002214D0;
typedef struct {
    int f0, f4, f8, fC, f10, f14, f18;
    unsigned int f1C;
    short f20, f22, f24;
    unsigned char f26, f27;
} State;
extern State message_state[];
extern short D_0023F3A8[];

extern s32 func_0048A230(s32 unused, s32 id, s32 *out);
extern s32 timer_tick_short(s16 *timer);

/* Report completion when the saved handle disappears or the timer reports a nonzero state. */
s32 func_0045E160(void)
{
    State *state = &message_state[0];

    if (state->f1C != 0xFFFFFFFFu) {
        if (func_0048A230((s32)&D_002214D0, state->f1C, NULL) == 0) {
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
