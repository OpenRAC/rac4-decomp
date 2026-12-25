/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern int disable_interrupts(void);
extern void enable_interrupts(void);

/* Takes a free 64-byte RPC packet from the queue, marks it used and gives it a new nonzero id,
   with interrupts disabled. Returns the packet, or null when none is free. From rac2-decomp's func_0011D140. */
void *get_available_rpc_packet(void *queue) {
    char *queue_bytes = (char *)queue;
    int count;
    char *packet;
    int i;
    int rpc_id;
    int next_id;
    disable_interrupts();
    count = *(int *)(queue_bytes + 0x8);
    i = 0;
    packet = *(char **)(queue_bytes + 0x4);
    while (i < count) {
        if ((*(int *)(packet + 0x10) & 1) == 0) {
            *(int *)(packet + 0x10) = (i << 16) | 5;
            next_id = *(int *)queue_bytes + 1;
            *(int *)queue_bytes = next_id;
            if (next_id == 1) {
                *(int *)queue_bytes = next_id + 1;
                rpc_id = 1;
            } else {
                rpc_id = next_id;
            }
            *(char **)(packet + 0x14) = packet;
            *(int *)(packet + 0x18) = rpc_id;
            enable_interrupts();
            return packet;
        }
        i++;
        packet += 0x40;
    }
    enable_interrupts();
    return 0;
}
