#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    int port, slot, mode, free_kb, card_status, is_formatted;
} State;
extern State memcard_state[];
extern void memcard_screen_clear_reply(void), memcard_screen_set_state(int);
/* Memory card screen handler: clears the reply and, for a PS2 card, moves to state 7 or 11
   according to the card's status and formatted flags. */
void memcard_screen_update_wait_card(void)
{
    memcard_screen_clear_reply();
    if (memcard_state[0].mode == 2) {
        if (memcard_state[0].card_status && !memcard_state[0].is_formatted) {
            memcard_state[0].card_status = 0;
            memcard_screen_set_state(7);
        }
        if (!memcard_state[0].is_formatted)
            memcard_screen_set_state(7);
        else {
            if (memcard_state[0].mode == 2 && memcard_state[0].card_status)
                memcard_state[0].card_status = 0;
            memcard_screen_set_state(11);
        }
    }
}
