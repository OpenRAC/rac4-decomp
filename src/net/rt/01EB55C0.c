/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct { u32 f0; u32 f4; } Type1;
extern s32 rt_network_started[];
extern s32 D_1B26C0[];
extern s32 D_1B2700[];
extern s32 func_01E9D060();
extern void func_01EB4D28(u8 *p, u32 x);

/* Calls func_01E9D060 on socket `socket` with a3, the address `address` and port `port`, and adds its result to
   *out_count. Returns 0 or an error code. */
s32 func_01EB55C0(s32 socket, Type1 address, u32 port, s32 a3, s32 *out_count)
{
    u8 ipv4[16];
    s32 flags;
    s32 r;
    u32 ip;
    u8 *p;

    ip = address.f0;
    flags = 0;
    if (!rt_network_started[0]) return 5;
    if (socket < 0) return 2;
    if (!ip) return 2;
    if (port & 0xFFFF0000) return 2;
    p = ipv4;
    *out_count = 0;
    func_01EB4D28(p, ip);
    r = func_01E9D060(D_1B26C0, D_1B2700, socket, a3, &flags, p, port, 0);
    if (r < 0) return 0xC350;
    *out_count += r;
    return 0;
}
