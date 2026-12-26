#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern int memcard_request_flags;
typedef struct MemcardState {
    char p[0x10];
    int card_status;
    char q[0x1B0];
    int f1C4;
    int f1C8;
    int queued_state;
    int queued_port;
    char r[0x10];
    int save_requested;
} MemcardState;
extern MemcardState memcard_state[];
extern void memcard_screen_set_state(int);
/* Start the pending transition when its state and index permit it. */
void memcard_screen_update_start_create(void)
{
    if (memcard_state[0].f1C4 == 2 && memcard_state[0].queued_state < 0) {
        memcard_request_flags &= ~2;
        memcard_state[0].queued_state = 9;
        memcard_request_flags &= ~16;
        memcard_state[0].queued_port = 0;
        memcard_screen_set_state(17);
    }
}
