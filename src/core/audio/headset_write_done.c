/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 status; char _p4[0x1C]; s32 byte_count; } HeadsetWriteReply;
typedef struct { char _p0[4]; s32 *byte_count_out; s32 status; } HeadsetWriteRequest;
extern HeadsetWriteReply *headset_rpc_buffer;
extern s32 headset_sema;
extern s32 interrupt_signal_sema();
/* Completion callback of an asynchronous headset transfer: stores the byte count and reply
   status in the pending record and signals the headset semaphore. */
void headset_write_done(HeadsetWriteRequest *pending) {
    *pending->byte_count_out = headset_rpc_buffer->byte_count;
    pending->status = headset_rpc_buffer->status;
    interrupt_signal_sema(headset_sema);
}
