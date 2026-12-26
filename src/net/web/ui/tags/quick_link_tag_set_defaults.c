/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct QuickLinkTag QuickLinkTag;
struct QuickLinkTag {
    char _p0[0xB4];
    s32 button;
    s32 href;
};

void web_copy_string(s32, void *, s32);
extern s32 str_quick_link_tag[];

/* Sets a widget's default name, a value of -1 and clears the word at 0xB8. */
void quick_link_tag_set_defaults(QuickLinkTag *widget) {
    web_copy_string((void *)((u8 *)widget + 0x38), str_quick_link_tag, 0x40);
    widget->button = -1;
    widget->href = 0;
}
