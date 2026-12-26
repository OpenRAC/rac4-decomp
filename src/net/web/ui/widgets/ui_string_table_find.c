/* cflags: @ee296 -Os -G0 -mno-split-addresses -falign-loops=1 */
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_svuristore_cpp[];

/* Returns the value stored for the key, or 0. */
char *ui_string_table_find(NetworkStringTable *table, const char *key)
{
    NetworkStringPair *p;
    s32 i;

    if (table->count >= 0x41)
        assert_fail(str_svuristore_cpp, 0x7D);
    if (key == 0)
        assert_fail(str_svuristore_cpp, 0x7E);

    i = 0;
    if (table->count > 0) {
        p = table->entries;
        do {
            if (ui_string_pair_has_key(p, key) != 0)
                return ui_string_pair_get_value(p);
            i++;
            p++;
        } while (i < table->count);
    }
    return 0;
}
