#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char pad[0x14];
    s32 choice;
    void (*callback)(s32);
    char rest[0x1E4];
} MessageBox;
extern MessageBox ui_player_message_boxes[], ui_full_screen_message_box[];
extern void ui_message_box_close(s32);
extern s32 sound_update(void);
/* Closes the message box and passes the selected button index to its callback, if it has one. */
void ui_message_box_confirm(s32 context)
{
    MessageBox *box;
    if (context == 4)
        box = ui_full_screen_message_box;
    else
        box = ui_player_message_boxes + context;
    ui_message_box_close(context);
    if (!box->choice) {
        sound_update();
        sound_update();
    } else {
        sound_update();
        sound_update();
    }
    if (box->callback)
        box->callback(box->choice);
}
