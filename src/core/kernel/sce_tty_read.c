/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001203F0 (NTSC-U func_001203F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    int f0;
    volatile int count;
    u8 *read_pointer;
} TtyQueue;
typedef struct {
    u8 pad0[0x18];
    TtyQueue *input_queue;
} TtyState;
extern TtyState console_output_channel;
extern void tty_queue_read_advance();

/* Reads up to max_length bytes from the TTY input ring into buf, waiting for data, and stops after a
   newline or carriage return. Returns the number of bytes read. */
int sceTtyRead(char *buf, int max_length)
{
    int i;

    for (i = 0; i < max_length; i++) {
        while (console_output_channel.input_queue->count == 0) {
        }
        buf[i] = *console_output_channel.input_queue->read_pointer;
        tty_queue_read_advance(console_output_channel.input_queue);
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}
