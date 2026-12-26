/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    NetConfiguredAddressValue address;
    s32 id;
    s32 fieldC;
    void (*callback)(s32, u8 *, s32);
    u32 start;
    u8 pad18[8];
} PendingEntry;

typedef struct {
    u8 pad00[0x18];
    NetConfiguredAddressValue address;
    s32 id;
} CurrentEntry;

extern CurrentEntry *dme_runtime;
extern PendingEntry D_001BB8D8__pal[127];
extern s32 net_get_clock_ms(u32 *);

/* Notify expired entries and clear their callbacks. */
s32 dme_expire_pending_requests(void)
{
    u8 text[16];
    u32 now;
    u32 i = 0;
    PendingEntry *entry;
    CurrentEntry **current;

    net_get_clock_ms(&now);
    entry = D_001BB8D8__pal;
    current = &dme_runtime;
    do {
        if (entry->callback && (s32)(now - entry->start - 30000) > 0) {
            CurrentEntry *active;
            void (*callback)(s32, u8 *, s32);
            rt_address_format(text, entry->address.words);
            active = *current;
            callback = entry->callback;
            active->address.bytes = entry->address.bytes;
            (*current)->id = entry->id;
            callback(14, text, 0);
            entry->callback = NULL;
        }
        ++i;
        ++entry;
    } while (i < 127);
    return 0;
}
