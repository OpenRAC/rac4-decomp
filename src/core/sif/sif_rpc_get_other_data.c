/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern int create_sema();
extern int delete_sema();
extern void wait_sema(s32);
extern s64 sceSifSendCmd(int a1, void *a2, int a3, int a4, int a5, int a6);
extern void *get_available_rpc_packet_core(void *arg0);
extern void sif_rpc_free_packet_core(u8 *a0);
extern s32 str_sce_sifrpc_god[];
extern s32 sif_rpc_packet_pool_short[];

/* Asks the IOP to copy a block of its memory to the EE. mode bit 0 makes it non-blocking;
   otherwise it waits on a new semaphore. Returns 0, or -1 (no packet), -2 (send failed) or -3
   (no semaphore). */
s32 sif_rpc_get_other_data(s32 *receive_data, s32 source, s32 destination, s32 size, u32 mode) {
    s32 sema_param[8];
    s32 result;
    s32 *packet = get_available_rpc_packet_core(sif_rpc_packet_pool_short);

    if (packet == 0) {
        result = -1;
    } else {
        receive_data[1] = packet[6];
        receive_data[0] = (s32)packet;
        packet[8] = source;
        packet[9] = destination;
        packet[10] = size;
        packet[5] = (s32)packet;
        packet[7] = (s32)receive_data;
        if ((mode & 1) == 0) {
            sema_param[1] = 1;
            sema_param[5] = (s32)str_sce_sifrpc_god;
            sema_param[2] = 0;
            receive_data[2] = create_sema(sema_param);
            if (receive_data[2] < 0) {
                sif_rpc_free_packet_core((u8 *)packet);
                result = -3;
            } else if (sceSifSendCmd(0x8000000C, packet, 0x40, 0, 0, 0) == 0) {
                sif_rpc_free_packet_core((u8 *)packet);
                delete_sema(receive_data[2]);
                result = -2;
            } else {
                wait_sema(receive_data[2]);
                delete_sema(receive_data[2]);
                result = 0;
            }
        } else {
            receive_data[2] = -1;
            if (sceSifSendCmd(0x8000000C, packet, 0x40, 0, 0, 0) == 0) {
                sif_rpc_free_packet_core((u8 *)packet);
                result = -2;
            } else {
                result = 0;
            }
        }
    }
    return result;
}
