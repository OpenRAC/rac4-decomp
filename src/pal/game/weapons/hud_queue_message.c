#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 D_00222164;
extern s32 hud_popup_second_frames;
extern s32 D_0022216C;
extern s32 D_00222170;
extern char hud_popup_message_text_short[0x80];
extern char D_003552A0[0x80];
extern char *libc_strcpy(char *dst, const char *src);

/* Copy the text to the first of two buffers whose timer has run out, with its owner and duration. */
void hud_queue_message(const char *text, s32 slot, s32 duration)
{
    s32 *timer;
    s32 *owner;
    char *dst;

    if (!text || duration <= 0 || slot < 0) {
        return;
    }
    timer = &D_00222164;
    owner = &D_0022216C;
    dst = hud_popup_message_text_short;
    if (D_00222164 > 0 && hud_popup_second_frames > 0) {
        return;
    }
    if (*timer > 0) {
        timer = &hud_popup_second_frames;
        owner = &D_00222170;
        dst = D_003552A0;
    }
    *timer = (duration * 5 + 2) / 6;
    *owner = slot;
    libc_strcpy(dst, text);
}
