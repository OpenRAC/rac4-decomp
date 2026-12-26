/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct UiWidget UiWidget;
typedef struct {
    u8 pad0[0x44];
    s32 (*f44)(UiWidget *);
} UiWidgetVtable;
struct UiWidget {
    u8 pad0[0xB0];
    UiWidgetVtable *vtable;
};
typedef struct {
    s32 f0, input, f8, fC, f10, f14;
} WebElementContext;
typedef struct {
    u8 pad0[0x8B7C];
    s32 state;
    u8 pad8B80[0x40];
    u8 *page_root;
    u8 pad8BC4[0x10];
    s8 f8BD4[4];
} NetDownload;
extern WebElementContext web_element_context;
extern void *ui_find_widget_by_name(s8 *arg0, u8 *arg1);
extern u32 web_input_get_action(s32, s32, s32);

/* Looks up the entry named by the object; when its query gives nothing, checks a default record, then queries again. */
s32 net_download_allows_navigation(NetDownload *download) {
    UiWidget *entry;
    if (download->state == 0) {
        return 1;
    }
    entry = ui_find_widget_by_name(download->f8BD4, download->page_root);
    if (entry == 0) {
        return 1;
    }
    if (entry->vtable->f44(entry) == 0) {
        WebElementContext t = web_element_context;
        web_input_get_action(t.input, 0x11, 0x11);
    }
    return entry->vtable->f44(entry);
}
