/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/message_reset.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/player_slots.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 D_002214D0;
typedef struct {
    int mode, age, id, index, line, record, f18;
    unsigned int handle;
    short wait, duration, delay;
    unsigned char active, pending;
} MessageState;
extern MessageState message_state[];
extern short D_0023F3A8[];

extern s32 voice_stream_get_state(s32 unused, s32 id, s32 *out);
extern s32 timer_tick_short(s16 *timer);

/* Report completion when the saved handle disappears or the timer reports a nonzero state. */
s32 message_playback_is_finished(void)
{
    MessageState *state = &message_state[0];

    if (state->handle != 0xFFFFFFFFu) {
        if (voice_stream_get_state((s32)&D_002214D0, state->handle, NULL) == 0) {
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

extern const Slot D_003D7DC8[];
