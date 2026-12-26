/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    s32 f0[10];
    s32 f28;
    s32 f2C[10];
    s32 f54;
} NetworkRecord;

void web_plugin_manager_clear_lists(NetworkRecord *record);

/* Reset the network record. */
void web_plugin_manager_init(NetworkRecord *record)
{
    web_plugin_manager_clear_lists(record);
}

/* Clear both banks and their counts. */
void web_plugin_manager_clear_lists(NetworkRecord *record)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        record->f0[i] = 0;
        record->f2C[i] = 0;
    }
    record->f28 = 0;
    record->f54 = 0;
}
