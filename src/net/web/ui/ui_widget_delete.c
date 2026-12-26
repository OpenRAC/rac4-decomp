/* cflags: -mno-split-addresses */
#include "net_allocator.h"
#include "names/net.h"

s32 web_get_heap();
s32 ui_widget_cleanup();

/* Runs the base widget cleanup and frees the widget to the default heap. */
void ui_widget_delete(void *widget) {
    ui_widget_cleanup();
    heap_free(web_get_heap(), (s32)widget);
}
