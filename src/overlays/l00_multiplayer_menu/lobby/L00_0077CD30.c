#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/net.h"

typedef struct Type1 {
    char _p0[0x10];
    s32 f10;
    s32 f14;
    char _p18[0x64 - 0x18];
    u8 *f64;
} Type1;
extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_strcpy(void *, void *);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_16();
extern u16 D_00221928[];
extern Type1 *mp_session;

/* Builds a message with two ids and up to 0x190 bytes of data and sends it. Returns 0 if the
   data was truncated or the send failed (menu error 0x49). */
s32 func_L00_0077CD30(s32 unused, s32 arg0, s32 arg1, u8 *data, s32 length) {
    u8 request[0x1C0];
    s32 result = 1;
    Type1 *lobby = mp_session;
    u8 *name = lobby->f64;

    *(u16 *)request = D_00221928[0];
    libc_strcpy(request + 0x15, name);
    *(s32 *)(request + 0x28) = arg0;
    *(s32 *)(request + 0x2C) = arg1;
    if (length > 0x190) {
        length = 0x190;
        result = 0;
    }
    libc_memcpy(request + 0x30, data, length);
    net_set_last_result(net_send_request_4_16(request));
    if (net_get_last_result() != 0) {
        lobby->f10 = 0x49;
        if (lobby->f14 == 0) {
            lobby->f14 = 0x49;
        }
        result = 0;
    }
    return result;
}
