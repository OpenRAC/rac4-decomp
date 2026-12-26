/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/12DFA0.c (func_0012DFA0). */
typedef struct McReadEdges {
    s32 n0;
    s32 n1;
    u8 *d0;
    u8 *d1;
    u8 a0[0x40];
    u8 a1[0x40];
} McReadEdges;
extern s32 mc_done_semaphore;

/* Completion callback of a memory card read: copies the unaligned head and tail bytes returned
   by the server into their destinations, then signals the semaphore. */
void mc_read_complete(u32 packet_address) {
    extern void interrupt_signal_sema(s32);
    McReadEdges *packet = (McReadEdges *)(packet_address | 0x20000000);
    u8 *dest;
    u8 *uncached_dest;
    s32 i;

    if (packet->n0 != 0) {
        dest = packet->d0;
        uncached_dest = (u8 *)((u32)dest | 0x20000000);
        for (i = 0; i < packet->n0; i++) {
            u8 byte = packet->a0[i];
            *dest++ = byte;
            *uncached_dest++ = byte;
        }
    }
    if (packet->n1 != 0) {
        dest = packet->d1;
        uncached_dest = (u8 *)((u32)dest | 0x20000000);
        for (i = 0; i < packet->n1; i++) {
            u8 byte = packet->a1[i];
            *dest++ = byte;
            *uncached_dest++ = byte;
        }
    }
    interrupt_signal_sema(mc_done_semaphore);
}
