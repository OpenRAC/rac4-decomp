#include "common.h"
#include "names/levels.h"

extern void mp_menu_run_modal_page(void *arg0, s32 arg1, s32 arg2);
extern void mp_list_popup_set_title(void *arg0, s32 arg1);
extern void mp_list_popup_set_entries(u8 *owner, const u32 *input, s32 count);

/* Sets the title and entries of the list box at +0xBC, runs menu page 0x16 modally and returns
   the chosen value, or -1 when it was canceled, has no entries or does not exist. */
s32 mp_menu_show_choice_box(void *menu, s32 title, const u32 *entries, s32 entry_count, s32 initial_choice, s32 poll, s32 arg6)
{
    u8 *box = *(u8 **)((u8 *)menu + 0xBC);
    u8 saved_flag;

    if (entry_count > 0 && box != 0) {
        mp_list_popup_set_title(box, title);
        mp_list_popup_set_entries(box, entries, entry_count);
        saved_flag = box[0x674];
        *(s32 *)(box + 0x668) = initial_choice;
        box[0x674] = (u8)arg6;
        mp_menu_run_modal_page(menu, 0x16, poll);
        box[0x674] = saved_flag;
        if (box[0x66C] == 0) {
            return *(s32 *)(box + 0x668);
        }
        return -1;
    }
    return -1;
}
