/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 unk0;
    s32 first_link;
    s32 second_link;
    char pad[0x44];
} NetPeer;

/* Returns the index of the peer that uses link target as either of its two links, or 0xFFFE. */
s32 net_session_find_peer_by_link(char *session, s32 link)
{
    u16 i;
    NetPeer *peers;

    i = 0;
    if (*(u16 *)(session + 0x19C) != 0) {
        peers = *(NetPeer **)(session + 0x184);
        do {
            if (link == peers[i].first_link) {
                return i;
            }
            if (link == peers[i].second_link) {
                return i;
            }
            i++;
        } while (i < *(u16 *)(session + 0x19C));
    }
    return 0xFFFE;
}
