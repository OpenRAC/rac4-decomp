/* cflags: @ee29 */
#include "common.h"
#include "cpu.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    void (*f0)(void *, void *);
    void *f4;
    void *f8;
} Handler;

/* A command from the I/O processor: its size in the first byte, its number in the third word. */
typedef union {
    u128 quads[7];
    volatile s32 words[28]; /* volatile: the I/O processor writes packets by DMA */
} Packet;

typedef struct {
    volatile u8 *f0; /* volatile: the receive buffer, written by the I/O processor's DMA */
    s32 f4;
    s32 f8;
    Handler *fC;
    s32 f10;
    Handler *f14;
    s32 f18;
} CommandState;

extern CommandState D_001A6098;
extern void func_00126F90(void);

/* Interrupt handler for a command from the I/O processor: take the packet out of the receive buffer and call the
 * handler for its number, from the system's table (numbers with the top bit) or the user's, with its own $gp. */
s32 func_00129B98(void) {
    Packet packet;
    CommandState *state = &D_001A6098;
    u128 *from;
    u128 *pointer; /* where the copy goes, then the number's word and the handler's $gp: one register on the disc */
    s32 i;
    void *gp;
    void (*handler)(void *, void *);
    s32 size;
    volatile u8 *source; /* volatile: the receive buffer, written by the I/O processor's DMA */

    source = state->f0;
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
    func_00126F90();
    pointer = (u128 *)packet.words[2];
    if ((s32)pointer < 0) {
        size = packet.words[2] & 0x7FFFFFFF;
        if (size < state->f10 && (handler = state->fC[size].f0) != 0) {
            pointer = state->fC[size].f8;
            gp = CpuSwapGp(pointer);
            handler(&packet, state->fC[size].f4);
            CpuSwapGp(gp);
        }
    } else {
        size = packet.words[2];
        if (size < state->f18 && (handler = state->f14[size].f0) != 0) {
            pointer = state->f14[size].f8;
            gp = CpuSwapGp(pointer);
            handler(&packet, state->f14[size].f4);
            CpuSwapGp(gp);
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
