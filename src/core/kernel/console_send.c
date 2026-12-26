/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 channelId;
    volatile s32 packetSize; /* volatile: the console's DECI2 interrupt handler */
    s32 pad8;
    volatile s32 busy; /* volatile: the console's DECI2 interrupt handler */
    s8 *packet;
} ConsoleOutputChannel;
extern volatile ConsoleOutputChannel console_output_channel; /* volatile: the console's DECI2 interrupt handler */
extern u8 console_output_packet[];
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 sceDeci2ReqSend(s32, s8);
extern s32 sceDeci2Poll(s32);

/* console_send: Send up to length bytes from buffer in one terminal packet. Expand newlines
 * to CRLF. Return the number of source bytes consumed or -1 if busy or submission fails. */
s32 console_send(s8 *buffer, s32 length)
{
    s32 consumed = 0;
    s32 payloadSize = 0;
    s32 restoreInterrupts;
    s8 *packet;
    s8 *output;

    if (console_output_channel.busy != 0) {
        return -1;
    }
    restoreInterrupts = disable_interrupts();
    packet = (s8 *)((u32)console_output_packet | 0x20000000);
    console_output_channel.busy = 1;
    console_output_channel.packet = packet;
    /* The 256 byte limit applies to the payload after newline expansion. */
    output = packet + 0xC;
    while (--length != -1) {
        if (*buffer == '\n') {
            *output++ = '\r';
            if (++payloadSize >= 0x100) {
                break;
            }
        }
        *output++ = *buffer++;
        consumed++;
        if (++payloadSize >= 0x100) {
            break;
        }
    }
    console_output_channel.packetSize = payloadSize + 0xC;
    *(u16 *)packet = console_output_channel.packetSize;
    if (sceDeci2ReqSend(console_output_channel.channelId, packet[7]) < 0) {
        console_output_channel.busy = 0;
        if (restoreInterrupts != 0) {
            enable_interrupts();
        }
        return -1;
    }
    while (console_output_channel.busy != 0) {
        ((void (*)(s32))sceDeci2Poll)(console_output_channel.channelId);
    }
    if (restoreInterrupts != 0) {
        enable_interrupts();
    }
    return consumed;
}
