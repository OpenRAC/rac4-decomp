#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern const char weapon_level_up_format[];

void *weapon_def_get(s32 arg0, s32 arg1);
const char *text_get(s32 arg0);
s32 libc_sprintf(char *, const char *, ...);
void hud_queue_message(const char *arg0, s32 arg1, s32 arg2);

/* Shows a popup for a weapon level up, naming the weapon and printing the level plus one. */
void weapon_level_up_popup_show(s32 weapon, s32 popup_slot, s32 duration, s32 level)
{
    char message[128];
    s32 title_text_id;
    const char *format;
    u8 *weapon_def;
    const char *weapon_name;
    const char *title;

    if (duration <= 0 || weapon <= 0 || popup_slot < 0 || level < 0) {
        return;
    }
    title_text_id = weapon == 2 ? 0x25A5 : 0x2557;
    format = weapon_level_up_format;
    weapon_def = weapon_def_get(weapon, 0);
    weapon_name = text_get(*(s16 *)(weapon_def + 8));
    title = text_get(title_text_id);
    libc_sprintf(message, format, weapon_name, title, level + 1);
    hud_queue_message(message, popup_slot, duration);
}
