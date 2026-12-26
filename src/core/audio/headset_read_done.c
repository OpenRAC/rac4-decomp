/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 status; char _p4[0x1C]; s32 byte_count; char _p24[0xC]; char received_bytes[4]; } HeadsetReadReply;
typedef struct { void *buffer; s32 *byte_count_out; s32 status; } HeadsetReadRequest;
extern HeadsetReadReply *headset_rpc_buffer;
extern s32 headset_sema;
extern s32 interrupt_signal_sema();
extern void libc_memcpy(void *, void *, s32);
/* Completion callback of a headset read: copies the received bytes to the caller's buffer,
   stores the byte count and reply status, and signals the headset semaphore. */
void headset_read_done(HeadsetReadRequest *pending) {
    libc_memcpy(pending->buffer, headset_rpc_buffer->received_bytes, headset_rpc_buffer->byte_count);
    *pending->byte_count_out = headset_rpc_buffer->byte_count;
    pending->status = headset_rpc_buffer->status;
    interrupt_signal_sema(headset_sema);
}
