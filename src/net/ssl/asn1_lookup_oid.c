/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 value;
    s32 length;
    u8 key[16];
} Entry;

extern Entry D_0016AA98[];
extern s32 func_0011A2DC(const void *, const void *, s32);

/* Find a table value by key length and contents. */
s32 asn1_lookup_oid(const void *oid, s32 length)
{
    Entry *entry = D_0016AA98;

    while (entry->value) {
        if (length == entry->length && func_0011A2DC(oid, entry->key, length) == 0) {
            return entry->value;
        }
        entry++;
    }
    return 0;
}
