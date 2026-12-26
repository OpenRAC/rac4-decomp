/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void wait_sema(s32);
extern void signal_sema(s32);
extern int delete_sema();
extern s32 sce_sif_call_rpc();
extern int headset_sync_request();
extern s32 headset_sema[];
extern s32 headset_transfer_buffer[];
extern void (*headset_release_callback[])(s32);
extern s32 headset_rpc_client_short[];
extern s32 headset_rpc_exchange_buffer_short[];

/* Shuts the headset library down: finishes any pending transfer, tells the server (request
   0x16), and deletes the semaphore. Always returns 0. */
s32 headset_shutdown(void) {
    s32 sema;
    s32 invalid_sema;

    sema = headset_sema[0];
    if (sema != -1) {
        wait_sema(sema);
        headset_sync_request(0, 0);
        if (headset_transfer_buffer[0] != 0) {
            if (headset_release_callback[0] != 0) {
                headset_release_callback[0](headset_transfer_buffer[0]);
            }
            headset_transfer_buffer[0] = 0;
        }
        sce_sif_call_rpc(headset_rpc_client_short, 0x16, 0, headset_rpc_exchange_buffer_short, 0x20, headset_rpc_exchange_buffer_short, 0, 0, 0);
        headset_rpc_client_short[9] = 0;
        signal_sema(headset_sema[0]);
        delete_sema(headset_sema[0]);
        invalid_sema = -1;
        headset_sema[0] = invalid_sema;
    }
    return 0;
}
