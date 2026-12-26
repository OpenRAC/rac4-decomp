/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RequestHeader {
    char text[0x18];
} RequestHeader;

typedef struct PendingSessionWords {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 resending;
} PendingSessionWords;

extern void libc_memset(void *, s32, s32);
extern s32 net_format_message_id(s8 *a, s32 a1, void *b);
extern s32 net_send_request_4_12(void *, void *, s32);
extern s8 net_session_key[0x11];
extern s32 net_request_4_12_user_data_short;
extern void *net_request_4_12_callback_short;
extern PendingSessionWords net_request_4_12_resend_record_short;

/* resubmits the pending request using the saved record and callback */
void net_resend_request_4_12(void) {
    union {
        RequestHeader header;
        s32 words[0xC];
    } request;
    PendingSessionWords *p;
    s32 pending;

    p = &net_request_4_12_resend_record_short;
    if (p->f10 == 0) {
        return;
    }
    libc_memset(&request, 0, 0x30);
    net_format_message_id(net_session_key, 0x8E, &request.header);
    pending = p->f10;
    request.words[11] = pending;
    request.words[6] = p->f0;
    request.words[7] = p->f4;
    request.words[8] = p->f8;
    request.words[9] = p->fC;
    request.words[10] = p->f14;
    p->resending = 1;
    net_send_request_4_12(&request, net_request_4_12_callback_short, net_request_4_12_user_data_short);
}
