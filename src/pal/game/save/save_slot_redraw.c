#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Clock {
    u8 stat;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} Clock;

typedef struct Entry {
    s32 kind;
    s32 value;
    s32 count;
    s32 time;
    Clock date;
    u8 pad18[0x8];
} Entry;

typedef struct Data {
    u8 pad0[0x34];
    Entry entries[1];
} Data;

typedef struct Text {
    char name[0x40];
    char time[0x40];
    char date[0x40];
    char level[0x40];
    s32 handle;
} Text;

typedef struct Slots {
    s32 v[8];
} Slots;

typedef struct Level {
    s32 x0;
    s32 name;
} Level;

extern Data memcard_state_pal;
extern Text save_slot_widgets[];
extern Slots save_select_slot_widgets[];
extern s32 save_select_gui;
extern u8 save_slot_level_image_assets[];
extern u8 save_slot_empty_image_assets[];
extern char save_slot_title_format[];
extern char save_slot_play_time_format[];
extern char save_slot_date_format[];
extern char save_slot_text_format[];
extern s32 save_slot_is_used(s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 level_get_challenge_set(s32);
extern Level *challenge_set_get(s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(s32, char *);
extern void asset_cache_release_handle(s32);
extern s32 asset_cache_request_pal(void *, s32);
extern s32 gui_image_set_source_pal(s32, s32);

// Fills one save-slot row of the load screen: name, play time, date,
// level name, icons and the preview image.
void save_slot_redraw(s32 i)
{
    if (save_slot_is_used(i)) {
        s32 sec;
        s32 h;
        s32 m;
        s32 s;
        Clock c;
        Clock *d;
        Level *l;

        libc_sprintf(save_slot_widgets[i].name, save_slot_title_format, memcard_state_pal.entries[i].value, text_get(0x2F1F));
        sec = memcard_state_pal.entries[i].time / 50;
        s = sec % 60;
        sec = sec / 60;
        m = sec % 60;
        h = sec / 60;
        if (h >= 1000) {
            h = 999;
            m = 59;
            s = 59;
        }
        libc_sprintf(save_slot_widgets[i].time, save_slot_play_time_format, h, m, s);
        d = &memcard_state_pal.entries[i].date;
        c = *d;
        libc_sprintf(save_slot_widgets[i].date, save_slot_date_format, c.day, c.month, c.year);
        l = challenge_set_get(level_get_challenge_set(memcard_state_pal.entries[i].kind));
        libc_sprintf(save_slot_widgets[i].level, save_slot_text_format, text_get(l->name));
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[0]), 1);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[1]), 1);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[2]), 1);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[3]), 1);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[7]), 0);
        if (memcard_state_pal.entries[i].count > 0) {
            gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[6]), 1);
        } else {
            gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[6]), 0);
        }
        if (save_slot_widgets[i].handle) {
            asset_cache_release_handle(save_slot_widgets[i].handle);
            save_slot_widgets[i].handle = 0;
        }
        save_slot_widgets[i].handle = asset_cache_request_pal(save_slot_level_image_assets + memcard_state_pal.entries[i].kind % 20 * 8, -1);
        gui_image_set_source_pal(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[4]), save_slot_widgets[i].handle);
    } else {
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[0]), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[1]), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[2]), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[3]), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[7]), 1);
        gui_element_set_text(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[7]), text_get(0x238));
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[6]), 0);
        if (save_slot_widgets[i].handle) {
            asset_cache_release_handle(save_slot_widgets[i].handle);
            save_slot_widgets[i].handle = 0;
        }
        save_slot_widgets[i].handle = asset_cache_request_pal(save_slot_empty_image_assets + i * 8, -1);
        gui_image_set_source_pal(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].v[4]), save_slot_widgets[i].handle);
    }
}
