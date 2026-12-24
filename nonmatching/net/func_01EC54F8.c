/* Not matching yet: BYTES 4/284 (tools/try_func.py func_01EC54F8 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
#include "net_configured_address.h"

typedef struct { NetAddressWords words __attribute__((packed)); } Addr;

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    Addr addr;
    u16 f18;
    u8 pad1A[2];
    u32 f1C;
    u8 pad20[0x44];
    u16 f64;
    u8 pad66[2];
    u16 f68;
    u8 pad6A[0x22];
    s32 f8C;
} Session;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Conn;

extern u8 D_001B69A0[];
extern s32 func_01EC54F0(void);
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA9888(u8 *, u32);
extern s32 func_01EA9828(u8 *, s32);
extern s32 func_01EA0208(void);
extern s32 func_01EA8C38(u8 *, NetAddressWords);
extern void func_01EAB270(s32 *);
extern s32 func_01EC5618(void *, s32, s32, u8 *, u32, s32);

/* Send the session's address and ports to the connection that owns it. */
s32 func_01EC54F8(Session *s, Conn *conn)
{
    s32 err = 2;
    u8 *p = D_001B69A0;
    u8 *buf;
    if (s->f0 != conn->f8) {
        return err;
    }
    err = 0xCB20;
    if (func_01EC54F0() != 0x20) {
        return err;
    }
    buf = p;
    func_0011A518(p, 0, 0x20);
    func_01EA9888(p, s->f1C);
    p += 4;
    func_01EA9888(p, func_01EA0208());
    p += 4;
    func_01EA8C38(p, s->addr.words);
    p += 0x10;
    func_01EA9828(p, s->f18);
    p += 2;
    func_01EA9828(p, s->f64);
    p += 2;
    func_01EA9888(p, s->f68);
    err = func_01EC5618(conn, 0x16, 0xFFFF, buf, 0x20, 0xC0);
    if (err != 0) {
        return err;
    }
    func_01EAB270(&s->f8C);
    return 0;
}
