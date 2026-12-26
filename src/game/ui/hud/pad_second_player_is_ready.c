#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x550];
    u8 f550;
    u8 f551;
} PadState;

extern PadState *first_player_pad;
extern u8 D_001EF111[16];
extern u8 D_001F0251[16];

/* Whether the byte for the session's side is clear; never while the session is blocked. */
s32 pad_second_player_is_ready(void) {
    if (first_player_pad->f551 == 0) {
        if (first_player_pad->f550 != 0) {
            return D_001EF111[0] == 0;
        }
        return D_001F0251[0] == 0;
    }
    return 0;
}
