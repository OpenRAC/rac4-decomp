#include "pal/player_slots.h"
#include "pal/global_002215D0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    int mode, age, id, index, line, record, f18;
    unsigned int handle;
    short wait, duration, delay;
    unsigned char active, pending;
} MessageState;
extern MessageState message_state[];
extern short message_queue[];
void message_reset(void)
{
    message_state[0].mode = 0;
    message_state[0].age = 0;
    message_state[0].id = -1;
    message_state[0].index = -1;
    message_state[0].record = -1;
    message_state[0].handle = 0xFFFFFFFFu;
    message_state[0].wait = 100;
    message_state[0].active = 0;
    message_state[0].pending = 0;
    message_state[0].delay = 0;
    message_state[0].duration = 0;
    message_queue[0] = 0;
    message_queue[1] = 0;
    message_queue[2] = 0;
}

extern s32 voice_stream_get_state(s32 unused, s32 id, s32 *out);
extern s32 timer_tick_short(s16 *timer);

/* Report completion when the saved handle disappears or the timer reports a nonzero state. */
s32 message_playback_is_finished(void)
{
    MessageState *state = &message_state[0];

    if (state->handle != 0xFFFFFFFFu) {
        if (voice_stream_get_state((s32)&D_002215D0__pal, state->handle, NULL) == 0) {
            state->handle = 0xFFFFFFFFu;
            return 1;
        }
    } else if (timer_tick_short(&state->duration) != 0) {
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

extern const Slot prompt_slots[];

/* Check for an active player whose slot has the requested state. */
s32 message_skip_is_requested(void)
{
    s32 i;
    const Player *player;

    if (message_state[0].line == -1)
        return 0;

    for (i = 0, player = (const Player *)hero_list[0];
         i < PAL_PLAYER_SLOT_COUNT; player = (const Player *)hero_list[++i]) {
        if (player != NULL && prompt_slots[player->slot].kind == 0x11 &&
            (player->settings->flags & 0x10)) {
            return 1;
        }
    }
    return 0;
}
