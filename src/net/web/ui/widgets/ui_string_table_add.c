/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_svuristore_cpp[];

/* Inserts a key/value entry into table `table` if not already present and under capacity 0x40. */
void ui_string_table_add(NetworkStringTable *table, char *key, char *value) {
    s32 i;

    if (key == NULL || value == NULL) {
        assert_fail(str_svuristore_cpp, 0x5A);
    }
    for (i = 0; i < table->count; i++) {
        if (ui_string_pair_has_key(&table->entries[i], key) != 0) {
            return;
        }
    }
    if (table->count < 0x40) {
        ui_string_pair_set(&table->entries[table->count], key, value);
        table->count++;
    } else {
        assert_fail(str_svuristore_cpp, 0x75);
    }
}
