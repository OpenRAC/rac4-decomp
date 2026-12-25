/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    void *pkt;
    s32 rpc_id;
    s32 sema;
    s32 xC;
    s32 x10;
    s32 buff;
    s32 gp;
    void *end_func;
    void *end_param;
    s32 server;
} Cd_12A538;

extern Cd_12A538 usb_input_state;
extern void libc_memset(void *, s32, s32);
extern void func_00129D90(s32);
extern s32 func_0012A538(Cd_12A538 *cd, s32 rno, s32 mode);

/* Initializes the RPC layer and binds the keyboard and mouse client to server 0x61766973,
   retrying until the server is ready; hangs if the bind call fails. Returns 0. */
s32 func_00154178(void)
{
    s32 delay;
    s32 delay_end;

    func_00129D90(0);
    libc_memset(&usb_input_state, 0, 0x28);
    for (;;) {
        if (func_0012A538(&usb_input_state, 0x61766973, 0) < 0) {
            for (;;)
                ;
        }
        if (usb_input_state.server != 0)
            break;
        delay_end = -1;
        delay = 0xFFFF;
        while (delay != delay_end)
            delay -= 4;
    }
    return 0;
}
