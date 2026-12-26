#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct Item {
    u8 disabled;
    u8 pad[3];
    const char *text;
    s32 value;
} Item;
extern Item language_menu_entries[];
extern u8 language_setting[];
extern const char *text_get(s32);
extern void ui_list_set_selection(s32, s32);
extern void ui_list_set_geometry(s32, f32, f32, f32, f32);
extern void ui_list_set_header_image(s32, s32);
extern void ui_list_set_items(s32, s32, const Item *);
extern void language_menu_back(void);
extern void ui_list_open(s32, void (*)(void));
extern void ui_play_sound(s32);
void language_menu_open(s32 a0)
{
    language_menu_entries[0].text = text_get(0x150);
    language_menu_entries[1].text = text_get(0x151);
    language_menu_entries[2].text = text_get(0x153);
    language_menu_entries[3].text = text_get(0x154);
    language_menu_entries[4].text = text_get(0x152);
    if (language_setting[0] == 2) {
        goto case_two;
    }
    if (language_setting[0] != 4) {
        goto fallback;
    }
    ui_list_set_selection(a0, 2);
    goto done;
case_two:
    ui_list_set_selection(a0, 1);
    goto done;
fallback:
    ui_list_set_selection(a0, 0);
done:
    ui_list_set_geometry(a0, 0x1.5eb852p-1f, 0x1.1eb852p-2f, 0.37109375f, 0x1.89d89ep-5f);
    ui_list_set_header_image(a0, 0);
    ui_list_set_items(a0, 5, language_menu_entries);
    ui_list_open(a0, language_menu_back);
    ui_play_sound(0xB);
}
