/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char b[0x50]; s32 f50; } Req;
typedef struct { s32 f0; void *on_complete; char f8[0x18]; } ResolveContext;
typedef struct { s32 w[4]; } Res;
extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_reply_1_f3_callback;
extern s32 net_reply_1_f3_user_data;
extern s32 net_send_message(s32, s32, s32, void *);
extern s32 dme_default_address_options(ResolveContext *);
extern void net_load_login_reply_info(char *);
extern void net_resolve_on_complete(void);
extern void net_resolve_set_state(s32);
extern void net_save_payload(s32, Req *);
extern s32 dme_resolve_address(ResolveContext *, Res *);
/* Sends the 196-byte class 1, type 0xF3 request and registers callback and user_data. When the
   word at +0x50 is 2 it saves the request as a payload of type 0x2D and goes through
   `dme_default_address_options` and `dme_resolve_address` instead. */
s32 net_send_request_1_f3(Req *request, s32 callback, s32 user_data) {
    ResolveContext ctx;
    Res res;
    s32 mode;
    request->b[0x14] = 0;
    request->b[0x25] = 0;
    request->b[0x4F] = 0;
    if (net_lobby_state != 1) {
        return -0xF;
    }
    if (net_lobby_connection == 0) {
        return -0x10;
    }
    mode = request->f50;
    net_reply_1_f3_callback = callback;
    net_reply_1_f3_user_data = user_data;
    if (mode == 2) {
        if (dme_default_address_options(&ctx) != 0) {
            return -2;
        }
        net_load_login_reply_info(ctx.f8);
        ctx.on_complete = net_resolve_on_complete;
        net_resolve_set_state(3);
        net_save_payload(0x2D, request);
        if (dme_resolve_address(&ctx, &res) == 0) {
            return 0;
        }
        net_resolve_set_state(0);
        return -2;
    }
    return net_send_message(1, 0xF3, 0xC4, request) != 0 ? -5 : 0;
}
