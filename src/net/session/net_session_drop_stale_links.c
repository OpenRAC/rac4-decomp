/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 h; s32 timer[2]; } Ent_c;
typedef struct { s32 endpoint; Ent_c ents[32]; } NetSession;
extern s32 net_clock_elapsed_ms(s32 *, u32 *);
extern s32 net_conn_disconnect(s32, s32);
/* Closes and frees every pending link that has been held for more than 7500 ms. */
s32 net_session_drop_stale_links(NetSession *session) {
    u32 elapsed;
    u32 i;
    for (i = 0; i < 32; i++) {
        if (session->ents[i].h != 0) {
            net_clock_elapsed_ms(session->ents[i].timer, &elapsed);
            if (elapsed > 7500) {
                net_conn_disconnect(session->endpoint, session->ents[i].h);
                session->ents[i].h = 0;
            }
        }
    }
    return 0;
}
