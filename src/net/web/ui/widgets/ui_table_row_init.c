/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_ui_next_element_id;
typedef struct { f32 height; f32 f4; const char *class_name; u32 fc; } UiTableRowSlot;
/* Initialize an entry and increment its sequence counter. */
void ui_table_row_init(char *p, UiTableRowSlot *out)
{
    u32 old;
    out->height = *(f32 *)(p + 0xe0);
    out->class_name = 0;
    old = web_ui_next_element_id++;
    out->fc = old;
}
