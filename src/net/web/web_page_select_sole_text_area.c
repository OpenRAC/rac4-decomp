/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern void web_page_set_text_area(void *arg0, s32 arg1);
extern s32 ui_widget_get_name(s32 arg0);
extern u8 str_text_area_tag[];

typedef struct WebPage WebPage;
struct WebPage {
    char _p0[0x6358];
    u8 *element_list;
};

typedef struct WebElement WebElement;
struct WebElement {
    char _p0[0x9C];
    s32 selects_on_load;
};

/* Scans up to 256 table entries for a unique name match and marks that entry before calling `web_page_set_text_area`. */
void web_page_select_sole_text_area(WebPage *arg0) {
    s32 *base;
    s32 *slot;
    s32 value;
    s32 i;
    s32 found;
    s32 multiple;
    WebElement *entry;
    const u8 *name;

    i = 0;
    found = -1;
    multiple = 0;
    base = (s32 *)(arg0->element_list + 8);
    slot = base;
    goto test;
next:
    i++;
test:
    if (i < 0x100) {
        value = *slot++;
        if (value != 0) {
            name = (const u8 *)ui_widget_get_name(value);
            if (libc_strcmp(str_text_area_tag, name) != 0) {
                goto next;
            }
            if (found == -1) {
                found = i;
                goto next;
            }
            multiple = 1;
        }
    }
    if (multiple == 0 && found != -1) {
        entry = (WebElement *)base[found];
        entry->selects_on_load = 1;
        web_page_set_text_area(arg0, (s32)entry);
    }
}
