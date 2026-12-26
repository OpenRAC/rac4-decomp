#include "common.h"
#include "names/levels.h"

extern void net_file_request_set_state(void *arg0, s32 arg1);

typedef struct T1 {
    char pad[8];
    s32 retries_left;
    s32 fC;
    s32 error_code;
} T1;

/* Handles the delete reply (probably): success finishes the request; an error stores a message
   code, then retries state 4 or moves to state 2. */
void net_file_handle_delete_reply(T1 *request, s32 *reply) {
    s32 result = *reply;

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
        net_file_request_set_state(request, 4);
    } else {
        net_file_request_set_state(request, 2);
    }
}
