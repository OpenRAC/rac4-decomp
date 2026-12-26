/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_input_get_action(s32, s32, s32);
extern s32 web_get_input(void);
extern s32 web_get_sound(void);
extern void *ui_find_widget_by_name(s8 *arg0, u8 *arg1);
extern s32 ui_widget_is_visible(void *arg0);
extern s32 ui_widget_get_focus_links(s32 arg0);
extern s32 ui_focus_move_by_position(void *, u8 *, void **, s32, s32);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 str_navigation_cpp[];
extern s32 D_0019C8B0[];

typedef struct FocusWidgetVtable {
    u8 pad0[0xC];
    void (*fC)(void *, s32, void *);
    u8 pad10[0x8];
    void (*set_focus)(void *, s32);
    u8 pad1C[0xC];
    s32 (*accepts_focus)(void *);
    u8 pad2C[0xC];
    s32 (*f38)(void *);
    u8 pad3C[0x4];
    void (*f40)(void *);
    u8 pad44[0x34];
    void (*f78)(void *, s32, s32);
} FocusWidgetVtable;

typedef struct Obj {
    u8 pad0[0xB0];
    FocusWidgetVtable *vB0;
} Obj;

typedef struct Itf {
    FocusWidgetVtable *v0;
} Itf;

/* Moves the focus in the direction of the pressed button: to the neighbor named by the widget if
   it is usable, otherwise by screen position. Plays page events and returns non-zero if the
   focus moved. */
s32 ui_focus_move(void *widget, u8 *input, void **listener, s32 arg3, s32 page)
{
    s32 direction;
    s32 target_name;
    s32 moved;
    void *target;
    s32 var_v0;
    s32 temp_s0;
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    moved = 0;
    if (web_input_get_action((s32)input, 0x11, 0) != 0 || *input == 0x81) {
        direction = 0;
    } else if (web_input_get_action((s32)input, 0x11, 1) != 0 || *input == 0x82) {
        direction = 1;
    } else if (*input == 0x88) {
        direction = 1;
    } else if (web_input_get_action((s32)input, 0x11, 3) != 0 || *input == 0x84) {
        direction = 3;
    } else if ((var_v0 = web_input_get_action((s32)input, 0x11, 2)) != 0 || *input == 0x83) {
        direction = 2;
    } else {
        return var_v0;
    }

block_17:
    target = NULL;
    temp_v1_2 = (void *)ui_widget_get_focus_links((s32)widget);
    target_name = 0;
    switch (direction) {
    case 0:
        target_name = *(s32 *)((u8 *)temp_v1_2 + 0x0);
        break;
    case 1:
        target_name = *(s32 *)((u8 *)temp_v1_2 + 0x4);
        break;
    case 2:
        target_name = *(s32 *)((u8 *)temp_v1_2 + 0x8);
        break;
    case 3:
        target_name = *(s32 *)((u8 *)temp_v1_2 + 0xC);
        break;
    default:
        assert_fail((char *)str_navigation_cpp, 0xB0);
        break;
    }
    if (target_name != 0) {
        target = ui_find_widget_by_name((s8 *)target_name, (u8 *)page);
        if (target != NULL) {
            if (((Obj *)target)->vB0->accepts_focus(target) == 0
                || ui_widget_is_visible(target) == 0) {
                ui_widget_get_focus_links((s32)target);
            } else {
                moved = 1;
            }
        } else {
            assert_fail((char *)str_navigation_cpp, 0xCE);
        }
    }
    if (moved != 0) {
        ((Obj *)widget)->vB0->set_focus(widget, 0);
        ((Obj *)target)->vB0->set_focus(target, 1);
        if (target != widget) {
            temp_v0 = (void *)web_get_sound();
            ((void (*)(void *, s32, void *))*(u32 *)((u8 *)*(u32 *)temp_v0 + 0xC))(temp_v0, 0, D_0019C8B0);
        } else {
            temp_v0_2 = (void *)web_get_sound();
            ((void (*)(void *, s32, void *))*(u32 *)((u8 *)*(u32 *)temp_v0_2 + 0xC))(temp_v0_2, 6, D_0019C8B0);
        }
        temp_s0 = ((Obj *)widget)->vB0->f38(widget);
        ((Itf *)listener)->v0->f78(
            listener, temp_s0,
            ((Obj *)target)->vB0->f38(target));
    } else {
        moved = ui_focus_move_by_position(widget, input, listener, arg3, page);
    }
    var_v0 = moved;
    if (moved != 0) {
        temp_v0_3 = (void *)web_get_input();
        ((void (*)(void *))*(u32 *)((u8 *)*(u32 *)((u8 *)temp_v0_3 + 0xD8) + 0x40))(temp_v0_3);
        var_v0 = moved;
    }
    return var_v0;
}
