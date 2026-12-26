#include "common.h"
#include "names/levels.h"

// Handle a reply: on success copy it to +0x20 and go to step 7; on error store a message id in +0x10 and go to step 3 (+0x8 set) or 1.

typedef struct Type3 {
    s32 f0[0xAC / 4];
} Type3;

typedef struct Type2 {
    Type3 info;
    s32 result;
} Type2;

typedef struct Type1 {
    char _p0[0x8];
    s32 retries_left;
    char _pC[0x10 - 0xC];
    s32 error_code;
    char _p14[0x20 - 0x14];
    Type3 info;
} Type1;

extern void net_file_request_set_state(Type1 *arg0, s32 arg1);

/* Handles the create reply: on success it copies the returned file information into the request
   and starts the upload state; on error it stores a message code and retries or gives up. */
void net_file_handle_create_reply(Type1 *request, Type2 *reply) {
    s32 result = reply->result;

    if (result >= 0) {
        request->info = reply->info;
        net_file_request_set_state(request, 7);
        return;
    }
    if (result == -0x3C4) {
        request->error_code = 0x29;
    } else if (result == -0x3C2) {
        request->error_code = 0x2A;
    } else if (result == -0x3C1) {
        request->error_code = 0x2B;
    } else if (result == -0x3C5) {
        request->error_code = 0x28;
    } else {
        request->error_code = 0x28;
    }
    if (request->retries_left != 0) {
        net_file_request_set_state(request, 3);
    } else {
        net_file_request_set_state(request, 1);
    }
}
