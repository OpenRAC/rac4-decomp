/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* reads five values for the object from `web_get_manager`, storing each one its lookup finds */
extern s32 web_get_manager(void);
extern s32 ui_read_float_attribute(s32, void *, void *);
extern s32 ui_read_string_attribute(s32 a,void *b,void *out);
extern void assert_fail(const char *, s32);
extern char str_set_variable_tag_cpp[];
extern char str_throbber_x[];
extern char str_throbber_y[];
extern char str_throbber_w[];
extern char str_throbber_h[];
extern char str_throbber_class[];

/* Reads five settings from the element and stores each one that is present in the page manager. */
void set_variable_tag_read_throbber(s32 *widget) {
    s32 manager;
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;

    manager = web_get_manager();
    if (manager == 0) {
        assert_fail(str_set_variable_tag_cpp, 0x82);
    }
    sp0 = 0;
    if (ui_read_float_attribute(*widget, str_throbber_x, &sp0) != 0) {
        *(f32 *)((u8 *)manager + 4) = *(f32 *)&sp0;
    }
    sp4 = 0;
    if (ui_read_float_attribute(*widget, str_throbber_y, &sp4) != 0) {
        *(f32 *)((u8 *)manager + 8) = *(f32 *)&sp4;
    }
    sp8 = 0;
    if (ui_read_float_attribute(*widget, str_throbber_w, &sp8) != 0) {
        *(f32 *)((u8 *)manager + 0xC) = *(f32 *)&sp8;
    }
    spC = 0;
    if (ui_read_float_attribute(*widget, str_throbber_h, &spC) != 0) {
        *(f32 *)((u8 *)manager + 0x10) = *(f32 *)&spC;
    }
    sp10 = 0;
    if (ui_read_string_attribute(*widget, str_throbber_class, &sp10) != 0) {
        *(s32 *)((u8 *)manager + 0x14) = sp10;
    }
}
