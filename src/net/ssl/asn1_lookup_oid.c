/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 value;
    s32 length;
    u8 key[16];
} Entry;

extern Entry asn1_oid_table[];
extern s32 libc_memcmp(const void *, const void *, s32);

/* Find a table value by key length and contents. */
s32 asn1_lookup_oid(const void *oid, s32 length)
{
    Entry *entry = asn1_oid_table;

    while (entry->value) {
        if (length == entry->length && libc_memcmp(oid, entry->key, length) == 0) {
            return entry->value;
        }
        entry++;
    }
    return 0;
}
