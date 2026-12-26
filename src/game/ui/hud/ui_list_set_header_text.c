#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_element_set_text(s32, const char *);
typedef struct UiList {
    char pad[0x4C];
    const char *header_text;
    char pad50[0x1B0];
} UiList;
extern UiList ui_lists[];

/* Store the indexed label pointer and update its resource handle. */
void ui_list_set_header_text(s32 index, const char *text)
{
    UiList *p = (UiList *)((index << 9) + (u32)ui_lists);
    p->header_text = text;
    gui_element_set_text((index << 6) + 0x14000C, text);
}
