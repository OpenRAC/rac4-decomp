/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *mp_session;

typedef struct {
    u32 f0[47];
} Type1;

typedef struct {
    u8 f0[2];
    u8 f2;
    u8 f3[0x25];
    Type1 reply;
} Type2;

// Copy the record to the selected state and clear its byte at offset 2.
void mp_game_submit_join_reply(const Type1 *arg0) {
    Type2 *state = *(Type2 **)((u8 *)mp_session + 0x48);

    state->reply = *arg0;
    state->f2 = 0;
}
