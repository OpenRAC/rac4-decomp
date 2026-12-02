/* Not matching yet: BYTES 72/484 (tools/try_func.py func_0013B628 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x58];
    s32 f58;
    u8 pad5C[0x04];
    s32 f60;
    u8 pad64[0x03];
    u8 f67;
    u8 pad68[0x08];
    u8 f70;
    u8 f71;
    u8 pad72[0x0E];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 open;
    u8 pad14[0x08];
} Ent;

typedef struct {
    u8 pad0[0x20];
} E100;

extern Ent D_001AF010[2][4];
extern E100 D_001AF100[2][4];
extern s32 D_001AF200[];
extern u8 D_001AEFC0[];
extern s32 D_00167C1C[];
extern char D_001950E8[];
extern char D_00195118[];
extern void func_0011A518(void *, s32, s32);
extern void func_001294F0(char *fmt, ...);
extern s32 func_0012A718(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

s32 func_0013B628(s32 port, s32 slot, Type1 *buf)
{
    Type1 *p;
    E100 *ep;
    s32 idx;
    s32 i;

    if ((s32)buf & 0x3F) {
        if (D_00167C1C[0] != 0) {
            func_001294F0(D_001950E8, (s32)buf);
        }
        return 0;
    }
    if (D_001AF010[port][slot].open == 1) {
        if (D_00167C1C[0] != 0) {
            func_001294F0(D_00195118, port, slot);
        }
        return 0;
    }
    p = buf;
    i = 1;
    do {
        p->f58 = 0;
        p->f70 = 5;
        p->f71 = 2;
        p->f67 = 0;
        func_0011A518(p, 0xFF, 0x20);
        p->f60 = 0;
        p++;
        i--;
    } while (i >= 0);
    D_001AF200[0] = 1;
    D_001AF200[1] = port;
    D_001AF200[2] = slot;
    D_001AF200[4] = (s32)buf;
    if (func_0012A718(D_001AEFC0, 1, 0, D_001AF200, 0x80,
                      D_001AF200, 0x80, 0, 0) < 0) {
        return 0;
    }
    idx = (slot * 0x1C) + (port * 0x70);
    ep = &D_001AF100[port][slot];
    D_001AF010[port][slot].open = 1;
    *(s32 *)ep = 0;
    D_001AF010[port][slot].fC = 0;
    D_001AF010[port][slot].f8 = D_001AF200[5];
    *(s32 *)(idx + (u8 *)D_001AF010) = (s32)buf;
    D_001AF010[port][slot].f4 = (s32)ep;
    return D_001AF200[3];
}
