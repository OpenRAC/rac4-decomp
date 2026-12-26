#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    char pad[8];
    int mode;
    char padC[0x1D8];
    int flag;
} State;
extern State memcard_state[];
extern int memcard_screen_reply;
extern void memcard_screen_set_state(int);
/* Memory card screen handler: without a PS2 card goes to state 3 or 4 by the word at 0x1E4; on
   reply 2 goes to 18 and on reply 1 to 29. */
void memcard_screen_update_overwrite_prompt(void)
{
    int a = memcard_state[0].mode;
    if (a != 2) {
        if (memcard_state[0].flag)
            memcard_screen_set_state(3);
        else
            memcard_screen_set_state(4);
    } else if (memcard_screen_reply == a)
        memcard_screen_set_state(18);
    else if (memcard_screen_reply == 1)
        memcard_screen_set_state(29);
}
