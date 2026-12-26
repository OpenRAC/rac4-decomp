#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern int memcard_card_type[], memcard_screen_reply;
extern unsigned char D_0021EE18;
extern void memcard_screen_set_state(int);
/* Memory card screen handler: goes to state 4 without a PS2 card; on reply 2 goes to 27 or 14 by
   the flag at D_0021EE18, and on reply 1 to 16. */
void memcard_screen_update_create_prompt(void)
{
    int a = memcard_card_type[0];
    if (a != 2)
        memcard_screen_set_state(4);
    else if (memcard_screen_reply == a) {
        if (D_0021EE18)
            memcard_screen_set_state(27);
        else
            memcard_screen_set_state(14);
    } else if (memcard_screen_reply == 1)
        memcard_screen_set_state(16);
}
