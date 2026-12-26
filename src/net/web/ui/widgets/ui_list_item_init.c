/* cflags: @ee296 -Os -G0 -fno-schedule-insns */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 web_ui_next_element_id[];
/* Clears a cell record and gives it the next running id. */
u32 ui_list_item_init(void *unused, u32 *record)
{
    u32 next = web_ui_next_element_id[0], old;
    record[0]=0;
    old = next++;
    record[1]=0; record[2]=0; record[3]=0; record[4]=0; record[5]=0;
    web_ui_next_element_id[0] = next;
    record[6] = old;
    return next;
}
