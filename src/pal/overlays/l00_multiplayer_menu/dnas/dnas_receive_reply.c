/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004D98F8. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00000[0x1069C];
    u8 *scratch;
    s32 preparedSize;
    u8 *packet;
    s32 sentSize;
    u8 pad106AC[0x24];
    s32 sendSemaphore;
    u8 pad106D4[0x48];
    s32 (*send)(u8 *packet, s32 length);
    s32 (*reset)(void);
} MenuPacketState;

extern MenuPacketState D_L00_004885B0;
extern s32 dnas_read_http_response_header(u8 *scratch, s32 *length);
extern s32 dnas_login_cancel_requested(void);
extern s32 dnas_random_menu(void);
extern void signal_sema(s32 semaphore);
extern s32 poll_sema(s32 semaphore);
extern s32 dnas_read_reply_body(s32 command, s32 size, s32 request, s32 mode, s32 *status);

static inline void clearPacket(u8 *packet)
{
    u32 index;

    for (index = 0; index < 0x8033; ++index) {
        packet[index] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Reads the reply header, receives the body, parses it for the given state and disconnects.
   Returns the total bytes read, the parser's flag, or a negative error. */
s32 dnas_receive_reply(s32 command, s32 request, s32 mode)
{
    s32 length;
    s32 receiveStatus = 0;
    s32 status;
    s32 index;
    u8 *scratch;

    status = dnas_read_http_response_header(D_L00_004885B0.scratch, &length);
    if (status < 0)
        goto cleanup;
    D_L00_004885B0.preparedSize = status;
    status = -0x259;
    if (dnas_login_cancel_requested() > 0)
        goto cleanup;
    scratch = D_L00_004885B0.scratch;
    for (index = 0; index < 0x400; ++index) {
        scratch[index] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
    signal_sema(D_L00_004885B0.sendSemaphore);
    status = D_L00_004885B0.send(D_L00_004885B0.packet, length);
    poll_sema(D_L00_004885B0.sendSemaphore);
    if (status < 0)
        goto cleanup;
    if (status != length) {
        status = -0x6B;
        goto cleanup;
    }
    D_L00_004885B0.sentSize = status;
    status = dnas_read_reply_body(command, status, request, mode, &receiveStatus);
    if (status < 0)
        goto cleanup;
    clearPacket(D_L00_004885B0.packet);
    signal_sema(D_L00_004885B0.sendSemaphore);
    status = D_L00_004885B0.reset();
    poll_sema(D_L00_004885B0.sendSemaphore);
    if (status < 0)
        return status;
    if (dnas_login_cancel_requested() > 0)
        return -0x259;
    if (receiveStatus != 0)
        return receiveStatus;
    return D_L00_004885B0.preparedSize + D_L00_004885B0.sentSize;

cleanup:
    clearPacket(D_L00_004885B0.packet);
    signal_sema(D_L00_004885B0.sendSemaphore);
    D_L00_004885B0.reset();
    poll_sema(D_L00_004885B0.sendSemaphore);
    return status;
}
