/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct {
    u32 a[10];
    u32 countA;
    u32 b[10];
    u32 countB;
} PluginLists;

/* Clears two 10-entry arrays and their two counts. */
void web_plugin_manager_clear_lists(PluginLists *lists)
{
    s32 i;
    for (i = 0; i < 10; i++) {
        lists->a[i] = 0;
        lists->b[i] = 0;
    }
    lists->countA = 0;
    lists->countB = 0;
}
