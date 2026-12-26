#include "common.h"
#include "names/levels.h"

extern void func_007497C0(void *);
extern void func_L00_0069D028(s32, s32);
extern s32 mp_screen_start_widgets();
extern void mp_screen_push_layer();
extern void mp_screen_open_frame(void *, s32, u32);
extern void mp_list_popup_select(void *, s32);
extern s32 mp_menu_play_sound(s32 identifier);

/* Resets the menu state and plays a sound if flagged. */
void mp_list_popup_open(u8 *arg0) {
    void *obj;
    mp_screen_push_layer();
    mp_screen_open_frame(arg0, 0x16, 0xFFFFFFFF);
    func_007497C0(arg0);
    func_L00_0069D028(*(s32 *)(arg0 + 0x240) | 0x23, 0);
    func_L00_0069D028(*(s32 *)(arg0 + 0x240) | 0x21, 0);
    func_L00_0069D028(*(s32 *)(arg0 + 0x240) | 0x19, 0);
    func_L00_0069D028(*(s32 *)(arg0 + 0x240) | 0x18, 0);
    mp_screen_start_widgets(arg0);
    obj = *(void **)(arg0 + 0xCC);
    (*(void (**)(void *, s32, s32))(*(u8 **)((u8 *)obj + 0x58) + 0x20))(obj, 2, 0);
    *(u8 *)(arg0 + 0x66C) = 0;
    *(s32 *)(arg0 + 0x670) = -1;
    mp_list_popup_select(arg0, *(s32 *)(arg0 + 0x668));
    if (*(u8 *)(arg0 + 0x674) != 0) {
        mp_menu_play_sound(0xBA);
    }
}
