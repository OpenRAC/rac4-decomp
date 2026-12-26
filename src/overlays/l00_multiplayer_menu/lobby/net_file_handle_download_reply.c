#include "common.h"
#include "names/levels.h"

extern void net_file_request_set_state(void *arg0, s32 arg1);

typedef struct T1 {
    u8 pad0[8];
    s32 retries_left;
    u8 padC[4];
    s32 error_code;
    u8 *buffer;
    u32 buffer_size;
    u32 received_size;
} T1;

typedef struct T2 {
    u8 b[0x1D0];
    s32 ring_start;
    s32 length;
    s32 pad1D8;
    s32 status;
    s32 result;
} T2;

/* Handles a download chunk: copies the bytes from the reply's 464-byte ring buffer into the
   request's buffer, never past its size, and finishes on the last chunk. An error stores a
   message code and retries or gives up. */
void net_file_handle_download_reply(T1 *request, T2 *reply) {
    s32 result = reply->result;
    s32 i;

    if (result >= 0) {
        for (i = 0; i < reply->length; i++) {
            if (request->received_size < request->buffer_size) {
                request->buffer[request->received_size] = reply->b[(reply->ring_start + i) % 464];
            }
            request->received_size++;
        }
        if (reply->status == 3) {
            net_file_request_set_state((void *)request, 1);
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
        net_file_request_set_state((void *)request, 5);
    } else {
        net_file_request_set_state((void *)request, 1);
    }
}
