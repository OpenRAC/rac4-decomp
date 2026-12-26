/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebElement WebElement;
typedef struct { char _p0[0x20]; s32 (*has_focus)(WebElement *); char _p24[0x18]; s32 (*get_value)(WebElement *); } Vt;
struct WebElement { char _p0[0xB0]; Vt *vt; };
typedef struct { char _p0[8]; WebElement *items[0x100]; } List;
typedef struct { char _p0[0x6358]; List *list; } WebPage;
/* Returns the value of the focused element (method 0x3C), or 0 if none has focus. */
s32 web_page_get_focused_value(WebPage *page) {
    List *elements = page->list;
    s32 i;
    for (i = 0; i < 0x100 && elements->items[i] != 0; i++) {
        if (elements->items[i]->vt->has_focus(elements->items[i])) {
            return elements->items[i]->vt->get_value(elements->items[i]);
        }
    }
    return 0;
}
