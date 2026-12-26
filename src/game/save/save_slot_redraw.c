#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void asset_cache_release_handle(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 save_slot_is_used(s32 arg0);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_image_set_source(u32 id, u32 value);
extern void *challenge_set_get(s32 arg0);
extern s32 level_get_challenge_set(s32 arg0);

typedef struct { u8 b[8]; } DateStamp;
typedef struct {
    s32 level, name, challenge_mode, play_time;
    DateStamp date;
    s32 f18, f1C;
} SaveSlotInfo;
typedef struct {
    u8 pad[0x34];
    SaveSlotInfo r[4];
} MemcardState;
typedef struct {
    s32 bolts_text, time_text, date_text, level_text, picture, f14, challenge_icon, empty_text;
} SaveSlotWidgets;
typedef struct {
    s8 s[4][0x40];
    s32 h;
} Slot;
typedef struct { u8 b[8]; } Desc;

extern MemcardState memcard_state;
extern s8 save_slot_title_format[];
extern s8 save_slot_play_time_format[];
extern s8 save_slot_date_format[];
extern s8 save_slot_text_format[];
extern SaveSlotWidgets save_select_slot_widgets[];
extern Desc save_slot_level_image_assets_short[];
extern Desc save_slot_empty_image_assets[];
extern s32 save_select_gui_short;
extern Slot save_slot_widgets_short[];

/* Fills the widgets of one save slot with its name, play time, date, level name and level
   picture; an empty slot shows the empty text and picture instead. */
void save_slot_redraw(s32 slot) {
    if (save_slot_is_used(slot) != 0) {
        s32 t, sec, tl, hours, m;
        DateStamp q;
        DateStamp *pq;
        void *e;
        libc_sprintf(save_slot_widgets_short[slot].s[0], save_slot_title_format, memcard_state.r[slot].name, text_get(0x2F1F));
        t = memcard_state.r[slot].play_time / 60;
        sec = t % 60;
        tl = t / 60;
        hours = tl / 60;
        m = tl % 60;
        if (hours >= 0x3E8) {
            hours = 0x3E7;
            m = 0x3B;
            sec = 0x3B;
        }
        libc_sprintf(save_slot_widgets_short[slot].s[1], save_slot_play_time_format, hours, m, sec);
        pq = &memcard_state.r[slot].date;
        q = *pq;
        libc_sprintf(save_slot_widgets_short[slot].s[2], save_slot_date_format, q.b[6], q.b[5], q.b[7]);
        e = challenge_set_get(level_get_challenge_set(memcard_state.r[slot].level));
        libc_sprintf(save_slot_widgets_short[slot].s[3], save_slot_text_format, text_get(*(s32 *)((u8 *)e + 4)));
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].bolts_text), 1);
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].time_text), 1);
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].date_text), 1);
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].level_text), 1);
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].empty_text), 0);
        if (memcard_state.r[slot].challenge_mode > 0) {
            gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].challenge_icon), 1);
        } else {
            gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].challenge_icon), 0);
        }
        if (save_slot_widgets_short[slot].h != 0) {
            asset_cache_release_handle(save_slot_widgets_short[slot].h);
            save_slot_widgets_short[slot].h = 0;
        }
        save_slot_widgets_short[slot].h = asset_cache_request(&save_slot_level_image_assets_short[memcard_state.r[slot].level % 20], -1);
        gui_image_set_source(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].picture), save_slot_widgets_short[slot].h);
    } else {
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].bolts_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].time_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].date_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].level_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].empty_text), 1);
        gui_element_set_text(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].empty_text), text_get(0x238));
        gui_element_set_visible(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].challenge_icon), 0);
        if (save_slot_widgets_short[slot].h != 0) {
            asset_cache_release_handle(save_slot_widgets_short[slot].h);
            save_slot_widgets_short[slot].h = 0;
        }
        save_slot_widgets_short[slot].h = asset_cache_request(&save_slot_empty_image_assets[slot], -1);
        gui_image_set_source(ui_id_offset(&save_select_gui_short, save_select_slot_widgets[slot].picture), save_slot_widgets_short[slot].h);
    }
}
