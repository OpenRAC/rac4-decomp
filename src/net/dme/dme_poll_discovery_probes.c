/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "net_word_pair.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 state;
    u8 pad01[3];
    NetConfiguredAddressValue address;
    s32 argument;
    u32 time[2];
    s32 result;
    void (*callback)(s32, u8 *, s32);
} Pending;

extern Pending dme_discovery_probes[];
extern s32 dme_discovery_active;
extern s32 rt_discovery_poll(void);
extern s32 dme_map_transport_error(s32);
extern s32 rt_discovery_query(s32 *, NetAddressWords, s32);
extern s32 net_clock_elapsed_ms(void *, u32 *);

/* Poll the pending address records and deliver completions or timeouts. */
s32 dme_poll_discovery_probes(s32 dispatch)
{
    u8 address[16];
    s32 ready;
    u32 elapsed;
    u32 i;
    Pending *entry;

    if (!dme_discovery_active)
        return 0;
    {
        s32 result = dme_map_transport_error(rt_discovery_poll());
        if (result)
            return result;
    }
    entry = dme_discovery_probes;
    for (i = 0; i < 256; ++i, ++entry) {
        s32 notify = 0;
        s32 status = 0;
        rt_address_format(address, entry->address.words);
        switch (entry->state) {
        case 0:
            break;
        case 1:
            ready = 0;
            if (!rt_discovery_query(&ready, entry->address.words, entry->argument) && ready == 1) {
                net_clock_read(entry->time);
                entry->state = 2;
            }
            break;
        case 2:
            net_clock_elapsed_ms(entry->time, &elapsed);
            if (elapsed <= 10000)
                break;
            entry->state = 4;
            /* fall through */
        case 4:
            if (dispatch) {
                entry->result = 0;
                status = 14;
                notify = 1;
            }
            break;
        case 3:
            if (dispatch) {
                status = 0;
                notify = 1;
            }
            break;
        default:
            entry->state = 0;
        }
        if (notify) {
            if (entry->callback) {
                entry->callback(status, address, entry->result);
                entry->callback = NULL;
            }
            entry->state = 0;
        }
    }
    return 0;
}
