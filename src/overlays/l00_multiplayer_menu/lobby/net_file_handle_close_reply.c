#include "common.h"
#include "names/levels.h"

// Handle a reply: on success go to step 1; on error store a message id in +0x10 and go to step 2 (+0x8 set) or 1.

typedef struct Type1 {
    char _p0[0x8];
    s32 retries_left;
    char _pC[0x10 - 0xC];
    s32 error_code;
} Type1;

typedef struct Type2 {
    char _p0[0xAC];
    s32 result;
} Type2;

extern void net_file_request_set_state(Type1 *arg0, s32 arg1);

/* Handles the close reply: on success the request is finished; on error it stores a message code
   and retries the close while retries remain. */
void net_file_handle_close_reply(Type1 *request, Type2 *reply) {
    s32 result = reply->result;

    if (result >= 0) {
        net_file_request_set_state(request, 1);
        return;
    }
    if (result == -0x3C4) {
        request->error_code = 0x29;
    } else if (result == -0x3C3) {
        request->error_code = 0x2F;
    } else if (result == -0x3C2) {
        request->error_code = 0x2A;
    } else if (result == -0x3C1) {
        request->error_code = 0x2B;
    } else if (result == -0x3C0) {
        request->error_code = 0x2E;
    } else {
        request->error_code = 0x28;
    }
    if (request->retries_left != 0) {
        net_file_request_set_state(request, 2);
    } else {
        net_file_request_set_state(request, 1);
    }
}
