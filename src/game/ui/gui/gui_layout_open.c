#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 pad;
    void *table;
} Manager;
extern Manager gui_manager[];
extern u32 gui_layout_parse_version(void *), gui_layout_read_word(void *), gui_layout_header_frame_rate(u32);
extern Manager *gui_manager_init(void);
extern s32 gui_manager_set_frame_rate(Manager *, u32);
/* Checks that the data is a layout of version 4.05.02, stores its flags word in *header_flags, sets the
   manager's frame rate from it and returns the data after the 0x14-byte header, or null. */
char *gui_layout_open(char *data, u32 *header_flags)
{
    char *body = 0;
    *header_flags = 0;
    if (gui_layout_parse_version(data) == 0x40502) {
        Manager *manager;
        *header_flags = gui_layout_read_word(data + 0x10);
        body = data + 0x14;
        if (gui_manager[0].table)
            manager = gui_manager;
        else
            manager = gui_manager_init();
        gui_manager_set_frame_rate(manager, gui_layout_header_frame_rate(*header_flags));
    }
    return body;
}
