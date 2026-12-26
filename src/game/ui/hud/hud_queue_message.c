#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern char *libc_strcpy(char *, char *);

extern s32 hud_popup_first_frames;
extern s32 hud_popup_second_frames;
extern s32 D_22206C;
extern s32 hud_popup_second_player;
extern char hud_popup_message_text_short[];
extern char hud_popup_second_message_text[];

/* Puts a text in one of two message slots with a duration and a player value, using the second
   when the first is busy and dropping it when both are. */
void hud_queue_message(char *text, s32 player, s32 duration) {
    s32 *timer;
    s32 *owner;
    char *message;

    if (text != 0) {
        if (duration > 0 && player >= 0) {
            timer = &hud_popup_first_frames;
            owner = &D_22206C;
            message = hud_popup_message_text_short;
            if (hud_popup_first_frames > 0 && hud_popup_second_frames > 0) {
                return;
            }
            if (*timer > 0) {
                timer = &hud_popup_second_frames;
                owner = &hud_popup_second_player;
                message = hud_popup_second_message_text;
            }
            *timer = duration;
            *owner = player;
            libc_strcpy(message, text);
        }
    }
}
