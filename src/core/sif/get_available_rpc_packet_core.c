/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern int disable_interrupts(void);
extern void enable_interrupts(void);

/* from rac2-decomp's func_0011D140 */
void *get_available_rpc_packet_core(void *pool) {
    char *a = (char *)pool;
    int packet_count;
    char *packet;
    int i;
    int id;
    int next_id;
    disable_interrupts();
    packet_count = *(int *)(a + 0x8);
    i = 0;
    packet = *(char **)(a + 0x4);
    while (i < packet_count) {
        if ((*(int *)(packet + 0x10) & 1) == 0) {
            *(int *)(packet + 0x10) = (i << 16) | 5;
            next_id = *(int *)a + 1;
            *(int *)a = next_id;
            if (next_id == 1) {
                *(int *)a = next_id + 1;
                id = 1;
            } else {
                id = next_id;
            }
            *(char **)(packet + 0x14) = packet;
            *(int *)(packet + 0x18) = id;
            enable_interrupts();
            return packet;
        }
        i++;
        packet += 0x40;
    }
    enable_interrupts();
    return 0;
}
