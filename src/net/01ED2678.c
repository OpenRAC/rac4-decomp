/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0011A518(void *, s32, s32);
extern s32 func_01EA0EB8(s32, void *, void *, void *);

typedef struct {
    char _p0[0x404];
    s32 f404;
    char _p408[0x58];
    s32 f460;
    char _p464[0x10];
    s32 f474;
} Sess;

typedef struct {
    char _p0[0x14];
    s32 (*f14)(s32, u16 *);
} Api;
extern Api *D_00167F3C;

typedef struct {
    u16 v0;
    u16 _p2;
    s32 f404;
    u8 _p8[8];
    u8 zero;
    u8 status;
    u8 _pad[0xE];
} Hdr;

typedef struct {
    s32 f0;
    s32 f4;
    char _p8[0x24];
    s32 f2C;
} Msg;

typedef struct {
    void *base;
    u32 len;
} Iov;

typedef struct {
    Iov iov[8];
    s32 total;
    s32 n;
} Parts;

s32 func_01ED2678(Sess *arg0, u16 arg1, s32 arg2) {
    Hdr hdr;
    Msg msg;
    Parts parts;

    D_00167F3C->f14(arg0->f474, &hdr.v0);
    hdr.f404 = arg0->f404;
    hdr.zero = 0;
    { u8 st = arg2 ? 0x1D : 0x1C; hdr.status = st; }
    parts.n = 0;
    parts.total = 0;
    parts.iov[parts.n].base = &hdr;
    parts.iov[parts.n].len = 8;
    parts.total += 8;
    parts.n += 1;
    if (parts.n < 8) {
        parts.iov[parts.n].base = &hdr.zero;
        parts.iov[parts.n].len = 2;
        parts.total += 2;
        parts.n += 1;
    }
    func_0011A518(&msg, 0, 0x30);
    msg.f4 = arg1;
    msg.f2C = arg0->f460;
    return func_01EA0EB8(0x50, arg0, &msg, &parts);
}
