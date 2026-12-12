/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x58];
    s32 x58;
    u8 pad5C[4];
    s32 x60;
    u8 pad64[3];
    u8 b67;
    u8 pad68[8];
    u8 b70;
    u8 b71;
    u8 pad72[0xE];
} Cmd_0013B628;

typedef struct {
    Cmd_0013B628 *f0;
    void *f4;
    void *f8;
    s32 fC;
    s32 f10;
    u8 pad14[8];
} Slot_0013B628;

typedef struct { Slot_0013B628 s[4]; } Chan_0013B628;

extern Chan_0013B628 D_1AF010[];
extern u8 D_1AEFC0[];
extern s32 D_1AF100[][4][8];
extern s32 D_1AF200[];
extern s32 D_00167C1C;
extern char D_001950E8[];
extern char D_00195118[];
extern void func_0011A518(void *, s32, s32);
extern void func_001294F0(char *fmt, ...);
extern s32 func_0012A718(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

s32 func_0013B628(s32 ch, s32 n, Cmd_0013B628 *buf) {
    s32 i;
    Cmd_0013B628 *c;
    s32 *req;
    s32 *q;
    if ((u32)buf & 0x3F) {
        if (D_00167C1C != 0) {
            func_001294F0(D_001950E8, buf);
        }
        return 0;
    }
    if (D_1AF010[ch].s[n].f10 == 1) {
        if (D_00167C1C != 0) {
            func_001294F0(D_00195118, ch, n);
        }
        return 0;
    }
    c = buf;
    for (i = 0; i < 2; i++) {
        c->x58 = 0;
        c->b70 = 5;
        c->b71 = 2;
        c->b67 = 0;
        func_0011A518(c, 0xFF, 0x20);
        c->x60 = 0;
        c++;
    }
    req = D_1AF200;
    req[0] = 1;
    req[1] = ch;
    req[2] = n;
    req[4] = (s32)buf;
    if (func_0012A718(D_1AEFC0, 1, 0, req, 0x80, req, 0x80, 0, 0) < 0) {
        return 0;
    }
    q = D_1AF100[ch][n];
    D_1AF010[ch].s[n].f10 = 1;
    D_1AF010[ch].s[n].f0 = buf;
    D_1AF010[ch].s[n].f8 = *(void **)&req[5];
    D_1AF010[ch].s[n].f4 = q;
    *q = 0;
    D_1AF010[ch].s[n].fC = 0;
    return req[3];
}
