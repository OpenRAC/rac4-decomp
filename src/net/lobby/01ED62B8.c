/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char b[0x18]; s32 f18; } Req;
typedef struct { Req r; s32 f1C; s32 f20; s32 f24; } Msg;
extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 D_001BC83C;
extern s32 D_001BCA34;
extern s32 net_send_message(s32, s32, s32, void *);
/* Sends a class 4, type 0x27 request built from the caller's record with the words 2, 10 and 7
   appended, and keeps callback and user_data for the reply. Returns 0, -15, -16 or -5. */
s32 func_01ED62B8(Req *request, s32 callback, s32 user_data) {
    Msg m;
    if (net_lobby_state != 1) {
        return -0xF;
    }
    if (net_lobby_connection == 0) {
        return -0x10;
    }
    request->b[0x14] = 0;
    D_001BCA34 = callback;
    D_001BC83C = user_data;
    m.r = *request;
    m.f1C = 2;
    m.f20 = 10;
    m.f24 = 7;
    return net_send_message(4, 0x27, 0x28, &m) != 0 ? -5 : 0;
}
