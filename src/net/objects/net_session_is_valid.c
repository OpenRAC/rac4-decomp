/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Node_s {
    s32 id;
    s32 pad4;
    s32 unk8;
    u8 padC[0x88];
    void *links[2];
    s32 unk9C;
} Node;

extern s32 net_link_is_present(s32 arg0);

/* Returns 1 when the session is in state 2 or later and its links are alive and belong to it. */
s32 net_session_is_valid(Node *session) {
    u32 i;
    void *link;

    if (session == 0) {
        return 0;
    }
    if ((u32)session->unk8 < 2) {
        return 0;
    }
    if (net_link_is_present(session->unk9C) == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        link = session->links[i];
        if (link != 0) {
            if (session->id != ((Node *)link)->unk8) {
                return 0;
            }
            if (net_link_is_present(link) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
