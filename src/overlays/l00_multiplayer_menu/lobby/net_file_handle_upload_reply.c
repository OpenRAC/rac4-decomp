#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[8];
    s32 retries_left;
    u8 padC[4];
    s32 error_code;
} T1;
typedef struct {
    u8 pad0[0x1DC];
    s32 status;
    s32 result;
} T2;
extern void net_file_request_set_state(void *arg0, s32 arg1);

/* Handles an upload reply: success with status 3 moves on to the close state; an error stores a
   message code and retries the upload or closes. */
void net_file_handle_upload_reply(T1 *request, T2 *reply) {
    s32 result = reply->result;

    if (result >= 0) {
        if (reply->status == 3) {
            net_file_request_set_state((void *)request, 2);
        }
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
        net_file_request_set_state((void *)request, 7);
    } else {
        net_file_request_set_state((void *)request, 2);
    }
}
