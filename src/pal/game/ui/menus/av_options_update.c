#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Entry {
    s32 status;
    u8 unknown4[0x10];
} Entry;

extern Entry D_0030A490[];
extern char av_options_mode_confirm_text[];
u32 D_0021F970 = 0;
u32 D_0021F974 = 0;
u8 D_0021F978 = 0;
u8 D_0021F979 = 0;
extern u8 D_0021F97A;

extern s32 gui_context_current_pal(void);
extern void gui_id_base_clear(s32 *group);
extern void av_options_handle_input(void);
extern void display_mode_set(s32 mode);
extern char *text_get(s32 id);
extern s32 libc_sprintf(char *dest, const char *format, ...);
extern void display_mode_confirm_callback(s32 result);
extern void ui_message_box_open(s32 context, const char *text, void (*callback)(s32),
                          s32 mode, s32 arg4, s32 arg5, s32 arg6, f32 duration);
extern void ui_play_sound(s32 mode);
extern void ui_message_box_close(s32 context);

/* Per-frame update of the display and sound page, including the display-mode change: after 15
   frames it switches and asks for confirmation, and reverts when 900 frames pass without an
   answer. */
void av_options_update(s32 *group)
{
    s32 context = gui_context_current_pal();
    Entry *entry = (Entry *)((u32)D_0030A490 + (u32)context * sizeof(Entry));
    switch (entry->status) {
    case 1:
        entry->status = 0;
        break;
    case 2:
        gui_id_base_clear(group);
        break;
    case 0:
        av_options_handle_input();
        break;
    }
    if (D_0021F979) {
        D_0021F970++;
        if ((s32)D_0021F970 >= 15) {
            display_mode_set(1);
            D_0021F978 = 1;
            D_0021F970 = 0;
            D_0021F974 = 0;
            libc_sprintf(av_options_mode_confirm_text, text_get(0x3263), 15);
            ui_message_box_open(gui_context_current_pal(), av_options_mode_confirm_text, display_mode_confirm_callback, 3, 0, 1, 0, -1.0f);
            D_0021F979 = 0;
        }
    }
    if (D_0021F978) {
        D_0021F974++;
        if ((s32)D_0021F974 >= 900) {
            ui_play_sound(4);
            ui_message_box_close(context);
            D_0021F978 = 0;
            display_mode_set(0);
            D_0021F97A = 0;
        } else {
            s32 remaining = (s32)(900U - D_0021F974) / 60 + 1;
            libc_sprintf(av_options_mode_confirm_text, text_get(0x3263), remaining);
        }
    }
}
