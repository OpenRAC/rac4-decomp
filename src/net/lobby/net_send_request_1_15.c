/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct __attribute__((packed)) Type1 {
    s8 f0[0x26];
} Type1;
extern s32 libc_printf(const char *fmt, ...);
extern s32 func_01ED4460(void);
extern s32 func_01ED4760();
extern s32 net_send_message();
extern s32 func_01ED5A28();
extern s32 net_lobby_state[];
extern s32 net_lobby_connection[];
extern s32 D_00169D50[];
extern s8 D_001984A0[];
extern s8 D_001984C0[];
extern s8 D_1B78E0[];
extern s32 D_1BC84C[];
extern s32 D_1BCA44[];

/* Clears two flag bytes, runs the handshake on the two globals, then copies the 0x26-byte block into D_1B78E0. */
s32 net_send_request_1_15(Type1 *request, s32 callback, s32 user_data) {
    s32 temp_s0;

    request->f0[0x14] = 0;
    request->f0[0x25] = 0;
    temp_s0 = net_lobby_state[0];
    if (temp_s0 != 1) {
        return -0xF;
    }
    libc_printf(D_001984A0);
    if (D_00169D50[0] == temp_s0 && func_01ED4460() != 0) {
        libc_printf(D_001984C0);
        return -0xF;
    }
    if (net_lobby_connection[0] == 0) {
        return -0x10;
    }
    D_1BCA44[0] = callback;
    D_1BC84C[0] = user_data;
    libc_printf(D_001984A0);
    if (D_00169D50[0] == 1) {
        *(Type1 *)D_1B78E0 = *request;
        if (func_01ED4760(func_01ED5A28, 0) == 0) {
            return (net_send_message(1, 0x15, 0x26, request) == 0) ? 0 : -5;
        }
        return -3;
    }
    return (net_send_message(1, 0x15, 0x26, request) == 0) ? 0 : -5;
}
