/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 capacity; s32 available; u8 *readCursor; u8 *writeCursor; u8 storage[1]; } ConsoleRing;
typedef struct {
    s32 channelId;
    volatile s32 sendRemaining; /* volatile: the console's DECI2 interrupt handler */
    volatile u32 received; /* volatile: the console's DECI2 interrupt handler */
    volatile s32 busy; /* volatile: the console's DECI2 interrupt handler */
    u8 *sendCursor;
    u8 *receiveBuffer;
    ConsoleRing *ring;
} ConsoleChannel;
extern char str_tty_packet_size_larger_than_expect[];
extern char str_tty_receive_error[];
extern char str_tty_send_err[];
extern char str_tty_err_ti_wlen[];
extern void tty_queue_write_advance();
extern void boot_serial_printf(const char *, ...);

/* console_packet_event: Handle a DECI2 event for channel. Accumulate incoming bytes until
 * packet completion, or advance the outstanding write and release it on completion. */
void console_packet_event(s32 event, s32 bytes, ConsoleChannel *channel) {
    s32 transferred;
    u32 offset;
    u16 *header;

    switch (event) {
    case 1:
    case 2:
        if (bytes != 0) {
            if (channel->received + bytes > 0x140) {
                boot_serial_printf(str_tty_packet_size_larger_than_expect);
            }
            offset = channel->received;
            bytes = isceDeci2ExRecv(channel->channelId, (s32)(channel->receiveBuffer + offset), bytes & 0xFFFF);
            if (bytes < 0) {
                boot_serial_printf(str_tty_receive_error);
            }
            channel->received += bytes;
        } else {
            header = (u16 *)channel->receiveBuffer;
            /* Skip the 12 byte terminal header. The first halfword includes that header in
             * the length. */
            for (bytes = 0xC; bytes < header[0]; bytes++) {
                *channel->ring->writeCursor = channel->receiveBuffer[bytes];
                tty_queue_write_advance(channel->ring);
            }
            channel->received = 0;
        }
        break;
    case 3:
        transferred = isceDeci2ExSend(channel->channelId, (s32)channel->sendCursor, channel->sendRemaining & 0xFFFF);
        if (transferred < 0) {
            boot_serial_printf(str_tty_send_err, transferred);
            goto end;
        }
        channel->sendCursor += transferred;
        channel->sendRemaining -= transferred;
        break;
    case 4:
        if (channel->sendRemaining != 0) {
            boot_serial_printf(str_tty_err_ti_wlen, channel->sendRemaining);
        }
    end:
        channel->busy = 0;
        break;
    }
}
