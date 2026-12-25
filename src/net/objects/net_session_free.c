/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "net_session_shutdown.h"
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 *net_session_table;
extern u8 *net_callbacks;

extern s32 dme_heap_free(s32 *arg0);
extern s32 net_session_is_index_valid(u32 i);

/* Disconnects the session if it is valid, frees its links, payload and record and tells the
   hooks. */
void net_session_free(s32 index, s32 reason) {
    s32 *session = (s32 *)net_session_get(index);
    s32 *link_slot;
    u32 i;

    if (session != 0) {
        if (net_session_is_index_valid(index) != 0) {
            net_session_disconnect((u32)index, reason);
        }
        i = 0;
        link_slot = (s32 *)((u8 *)session + 0x94);
        do {
            net_link_destroy(*link_slot);
            i++;
            link_slot++;
        } while (i < 2);
        if (session[0x38 / 4] != 0) {
            dme_heap_free(&session[0x38 / 4]);
        }
        if (net_session_table[index] != 0) {
            dme_heap_free(&net_session_table[index]);
        }
        if (net_callbacks != 0) {
            (*(void (**)(s32))(net_callbacks + 0x5C))(index & 0x7FFFFFFF);
        }
    }
}
