#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct State {
    u32 unknown0[2];
    s32 mode;
    u32 unknownC;
    s32 active;
} State;

extern State memcard_state[];
s32 memcard_screen_reply = 0;
extern u32 memcard_request_flags;
extern void memcard_screen_set_state(s32 state);

/* Memory card screen handler: goes to state 4 without a PS2 card, to 5 when the card has a
   status code, to 7 on reply 2, and on reply 1 flags request bit 8 and goes to 9. */
void memcard_screen_update_format_prompt(void)
{
    s32 mode = memcard_state[0].mode;

    if (mode != 2) {
        memcard_screen_set_state(4);
    } else if (memcard_state[0].active) {
        memcard_screen_set_state(5);
    } else if (memcard_screen_reply == mode) {
        memcard_screen_set_state(7);
    } else if (memcard_screen_reply == 1) {
        memcard_request_flags |= 8;
        memcard_screen_set_state(9);
    }
}
