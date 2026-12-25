/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/net.h"

extern char D_0019E050[];

/* Inserts a key/value entry into table `table` if not already present and under capacity 0x40. */
void func_01F0435C(NetworkStringTable *table, char *key, char *value) {
    s32 i;

    if (key == NULL || value == NULL) {
        assert_fail(D_0019E050, 0x5A);
    }
    for (i = 0; i < table->count; i++) {
        if (func_01F0414C(&table->entries[i], key) != 0) {
            return;
        }
    }
    if (table->count < 0x40) {
        func_01F041A0(&table->entries[table->count], key, value);
        table->count++;
    } else {
        assert_fail(D_0019E050, 0x75);
    }
}
