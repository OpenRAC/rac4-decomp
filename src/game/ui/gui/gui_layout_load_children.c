#include "ui_object.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern char str_hbd_end[];
extern char str_end_widget_pcon[];
extern char str_end_widget_cont[];
extern s32 libc_strncmp(char *, char *, s32);
extern void gui_layout_read_section(char *arg0, s32 *arg1, u32 *arg2);
extern char *gui_layout_load_group(char *, s32, s32, s32, s32, s32);
extern char *gui_layout_load_text_box(char *, s32, s32, s32);
extern char *gui_layout_load_sprite(char *, s32, s32, s32);
extern char *gui_layout_load_actions(char *, s32, s32, s32);

/* Loads the sections that follow an element: groups, texts, sprites, models and text boxes,
   until an end marker or an action section (which it loads as actions). */
char *gui_layout_load_children(char *data, s32 stop_at_marker, s32 is_root, s32 id_base, s32 parent, s32 flags, s32 attach)
{
    s32 type;
    u32 count;
    u32 i;

    type = 0;
    count = 0;
    do {
        if (libc_strncmp(str_hbd_end, data, 7) == 0)
            break;
        if (libc_strncmp(str_end_widget_pcon, data, 15) == 0)
            break;
        if (libc_strncmp(str_end_widget_cont, data, 15) == 0)
            break;
        gui_layout_read_section(data, &type, &count);
        if (type == 9)
            break;
        data += 4;
        if (type == 5 && stop_at_marker == 0)
            break;
        for (i = 0; i < count && data != 0; i++) {
            switch (type) {
            case 4:
            case 5:
                data = gui_layout_load_group(data, is_root, id_base, parent, flags, attach);
                break;
            case 1:
                data = (char *)gui_layout_load_text((u8 *)data, id_base, parent, (u32)flags);
                break;
            case 2:
                data = gui_layout_load_sprite(data, id_base, parent, flags);
                break;
            case 3:
                data = (char *)gui_layout_load_model((u8 *)data, id_base, parent, (u32)flags);
                break;
            case 9:
                data = gui_layout_load_actions(data - 4, id_base, parent, flags);
                break;
            case 10:
                data = gui_layout_load_text_box(data, id_base, parent, flags);
                break;
            default:
                data = 0;
                break;
            }
        }
    } while (data != 0);
    return data;
}
