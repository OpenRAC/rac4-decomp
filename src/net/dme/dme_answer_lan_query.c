/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 player; s32 f4; char _p8[0xAC]; s32 responder_user; } LanQuery;
typedef struct { s32 send_reply; s32 f4; } LanResponse;
extern s32 dme_send_lan_reply(s32 *, s32, s32);
extern s32 D_00167F20;
extern void (*dme_lan_query_handler)(LanQuery *, LanResponse *, s32);

/* Records the player in the query, lets the responder hook filter it and add data, then sends
   the reply unless the hook declined. */
s32 dme_answer_lan_query(LanQuery *query, LanResponse *reply, s32 player) {
    s32 v;
    query->player = player;
    v = D_00167F20;
    reply->send_reply = 1;
    query->responder_user = v;
    if (dme_lan_query_handler != 0) {
        dme_lan_query_handler(query, reply, v);
        if (reply->send_reply == 0) {
            return 0;
        }
    }
    return dme_send_lan_reply(&reply->f4, query->f4, player);
}
