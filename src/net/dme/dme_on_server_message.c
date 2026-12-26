/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 *dme_runtime[];
extern void rt_address_clear(void *a0);
extern s32 func_01EA55E8(void);
extern void dme_receive(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);

/* Handles a message that came from the server: clears the recorded sender in the runtime and
   dispatches size bytes of data through the session connection. */
void dme_on_server_message(s32 a0, s32 a1, s32 a2, s32 a3) {
    if (a3 != 0) {
        rt_address_clear((u8 *)dme_runtime[0] + 0x18);
        *(s32 *)((u8 *)dme_runtime[0] + 0x20) = 0;
        dme_receive(func_01EA55E8(), a0, a1, a2, a3);
    }
}
