/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 console_output_packet[];
typedef struct {
    volatile s32 channelId; /* volatile: the console's DECI2 interrupt handler */
    volatile s32 sendRemaining; /* volatile: the console's DECI2 interrupt handler */
    volatile s32 received; /* volatile: the console's DECI2 interrupt handler */
    volatile s32 busy; /* volatile: the console's DECI2 interrupt handler */
    s32 output;
    s32 input;
    void *ring;
} ConsoleChannel;
typedef struct {
    u16 length;
    u16 reserved;
    u16 protocol;
    u8 source;
    u8 destination;
    u32 options;
} Deci2PacketHeader;
extern ConsoleChannel console_output_channel;
extern u8 console_input_packet[];

/* console_open: Open DECI2 protocol 0x210, initialize both packet buffers and create the
 * input ring. Return one on success or zero if the open fails. */
s32 console_open(void)
{
    extern void flush_cache(s32);
    extern s32 sce_deci2_open(u16, s32, s32);
    extern void console_packet_event();
    extern void *tty_queue_init(s32);
    ConsoleChannel *state = &console_output_channel;
    Deci2PacketHeader *output;
    Deci2PacketHeader *input;

    flush_cache(0);
    state->channelId = sce_deci2_open(0x210, (s32)state, (s32)console_packet_event);
    if (state->channelId < 0) {
        return 0;
    }
    state->busy = 0;
    state->sendRemaining = 0;
    state->received = 0;
    input = (Deci2PacketHeader *)((u32)console_input_packet | 0x20000000);
    output = (Deci2PacketHeader *)((u32)console_output_packet | 0x20000000);
    state->input = (s32)input;
    state->output = (s32)output;
    output->protocol = 0x210;
    /* Route terminal output from E (EE) to H (host). */
    output->source = 0x45;
    output->destination = 0x48;
    output->reserved = 0;
    output->options = 0;
    state->ring = tty_queue_init(0x100);
    return 1;
}
