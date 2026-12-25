/* cflags: @ee296 -Os -G0 -mno-split-addresses -falign-loops=1 */
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/net.h"

extern char D_0019E050[];

/* Returns the value stored for the key, or 0. */
char *func_01F0443C(NetworkStringTable *table, const char *key)
{
    NetworkStringPair *p;
    s32 i;

    if (table->count >= 0x41)
        assert_fail(D_0019E050, 0x7D);
    if (key == 0)
        assert_fail(D_0019E050, 0x7E);

    i = 0;
    if (table->count > 0) {
        p = table->entries;
        do {
            if (func_01F0414C(p, key) != 0)
                return func_01F0410C(p);
            i++;
            p++;
        } while (i < table->count);
    }
    return 0;
}
