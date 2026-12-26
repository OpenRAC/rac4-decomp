#include "common.h"
#include "names/game.h"
extern s32 memcard_screen_get_state(void);
extern void memcard_screen_set_reply(s32);
/* Dismisses the card popup according to the card status: statuses 8, 15 and 31 answer with 2,
   statuses 7 and 22 with 3. */
void save_dialog_dismiss_popup(void)
{
    switch (memcard_screen_get_state()) {
    case 8:
    case 15:
    case 31:
        memcard_screen_set_reply(2);
        break;
    case 7:
    case 22:
        memcard_screen_set_reply(3);
        break;
    }
}
