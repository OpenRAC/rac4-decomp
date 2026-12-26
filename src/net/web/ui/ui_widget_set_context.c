/* cflags: @ee296 -O2 -G0 -fno-schedule-insns -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 x[6]; } WidgetContext;
extern s32 web_get_heap(void);
extern WidgetContext *heap_alloc(s32, s32, s32, s32, void *);
extern char str_svtag_cpp[];
/* Allocates the widget's context block and copies the given six words into it. */
void ui_widget_set_context(u8 *widget, WidgetContext *context) {
    WidgetContext *copy = heap_alloc(web_get_heap(), 0x18, 0, 0xE0, str_svtag_cpp);
    *(WidgetContext **)(widget + 0x80) = copy;
    *copy = *context;
}
