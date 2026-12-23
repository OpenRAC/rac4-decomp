/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Client {
    u8 prefix[0x24];
    u32 remoteServer;
} Client;

extern Client D_001AD880;
extern s32 D_001AD900[];
extern s32 D_001AEE40[];
extern s32 D_00167BFC[];
extern s32 D_00167C00[];
extern s32 func_00126BE0(s32 semaphore);
extern s32 func_00126BC0(s32 semaphore);
extern s32 func_0012A718(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

extern char D_00194EA0[], D_00194EB0[], D_00194EC8[], D_00194EE0[], D_00194F08[];
extern s32 func_00126BA0(void *);
extern void func_00126BB0(s32);
extern void func_0013A7A0(s32, s32, s32);
extern void func_00129D90(s32);
extern s32 func_0012A538(void *, s32, s32);
extern void func_001294F0(char *, ...);

s32 func_00139EC8(void)
{
    s32 retry = 0;
    s32 delay;
    s32 result;
    struct {
        s32 status, maximum, initial, wait, attribute;
        char *option;
    } sem;

    if (D_00167BFC[0] < 0) {
        sem.initial = 1;
        sem.maximum = 1;
        sem.option = D_00194EA0;
        D_00167BFC[0] = func_00126BA0(&sem);
        if (D_00167BFC[0] == -1)
            return -101;
        sem.maximum = 1;
        sem.initial = 0;
        sem.option = D_00194EB0;
        D_00167C00[0] = func_00126BA0(&sem);
        if (D_00167C00[0] == -1) {
            func_00126BB0(D_00167BFC[0]);
            D_00167BFC[0] = -1;
            return -101;
        }
    }
    func_0013A7A0(0, 0, 0);
    func_00126BE0(D_00167BFC[0]);
    func_00129D90(0);

    /* A failed bind stops here. Only a missing server is retried. */
    for (;;) {
        if (func_0012A538(&D_001AD880, 0x80000400, 0) < 0) {
            func_001294F0(D_00194EC8);
            for (;;) {
            }
        }
        if (D_001AD880.remoteServer != 0)
            break;
        delay = 0x100000;
        while (--delay) {
        }
        if (++retry >= 512) {
            func_001294F0(D_00194EC8);
            return -91;
        }
    }

    /* Query the two server versions before accepting the client. */
    result = func_0012A718(&D_001AD880, 0xFE, 0, D_001AD900, 0x30, D_001AEE40, 12, 0, 0);
    func_00126BC0(D_00167BFC[0]);
    if (result < 0) {
        D_001AD880.remoteServer = 0;
        return -91;
    }
    if (D_001AEE40[1] < 0x20A) {
        func_001294F0(D_00194EE0);
        D_001AD880.remoteServer = 0;
        return -120;
    }
    if (D_001AEE40[2] < 0x20E) {
        func_001294F0(D_00194F08);
        D_001AD880.remoteServer = 0;
        return -121;
    }
    return D_001AEE40[0];
}
