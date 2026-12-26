/* cflags: @ee29 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    void (*function)(void *, void *);
    void *argument;
    void *global_pointer;
} Handler;

/* A command from the I/O processor: its size in the first byte, its number in the third word. */
typedef union {
    u128 quads[7];
    volatile s32 words[28]; /* volatile: the I/O processor writes packets by DMA */
} Packet;

typedef struct {
    volatile u8 *receive_buffer; /* volatile: the receive buffer, written by the I/O processor's DMA */
    s32 f4;
    s32 f8;
    Handler *system_handlers;
    s32 system_handler_count;
    Handler *user_handlers;
    s32 user_handler_count;
} CommandState;

extern CommandState sif_cmd_state;
extern void sif_set_d_chain_interrupt(void);

/* Interrupt handler for a command from the I/O processor: take the packet out of the receive buffer and call the
 * handler for its number, from the system's table (numbers with the top bit) or the user's, with its own $gp. */
s32 sif_cmd_interrupt_handler(void) {
    Packet packet;
    CommandState *state = &sif_cmd_state;
    u128 *from;
    u128 *pointer; /* where the copy goes, then the number's word and the handler's $gp: one register on the disc */
    s32 i;
    void *gp;
    void (*handler)(void *, void *);
    s32 size;
    volatile u8 *source; /* volatile: the receive buffer, written by the I/O processor's DMA */

    source = state->receive_buffer;
    size = *source;
    if (size == 0) {
        return 0;
    }
    size = (size + 15) / 16;
    *source = 0;
    from = (u128 *)source;
    if (size > 0) {
        i = size;
        pointer = packet.quads;
        do {
            *pointer++ = *from++;
        } while (--i != 0);
    }
    sif_set_d_chain_interrupt();
    pointer = (u128 *)packet.words[2];
    if ((s32)pointer < 0) {
        size = packet.words[2] & 0x7FFFFFFF;
        if (size < state->system_handler_count && (handler = state->system_handlers[size].function) != 0) {
            pointer = state->system_handlers[size].global_pointer;
            gp = CpuSwapGp(pointer);
            handler(&packet, state->system_handlers[size].argument);
            CpuSwapGp(gp);
        }
    } else {
        size = packet.words[2];
        if (size < state->user_handler_count && (handler = state->user_handlers[size].function) != 0) {
            pointer = state->user_handlers[size].global_pointer;
            gp = CpuSwapGp(pointer);
            handler(&packet, state->user_handlers[size].argument);
            CpuSwapGp(gp);
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
