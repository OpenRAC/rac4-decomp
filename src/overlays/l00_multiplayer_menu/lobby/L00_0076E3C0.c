#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
} T1;
typedef struct {
    u8 pad0[0x1DC];
    s32 f1DC;
    s32 f1E0;
} T2;
extern void func_L00_0076E478(void *arg0, s32 arg1);

/* Handles an upload reply: success with status 3 moves on to the close state; an error stores a
   message code and retries the upload or closes. */
void func_L00_0076E3C0(T1 *request, T2 *reply) {
    s32 result = reply->f1E0;

    if (result >= 0) {
        if (reply->f1DC == 3) {
            func_L00_0076E478((void *)request, 2);
        }
        return;
    }
    if (result == -0x3C4) {
        request->f10 = 0x29;
    } else if (result == -0x3C3) {
        request->f10 = 0x2F;
    } else if (result == -0x3C2) {
        request->f10 = 0x2A;
    } else if (result == -0x3C1) {
        request->f10 = 0x2B;
    } else if (result == -0x3C0) {
        request->f10 = 0x2E;
    } else {
        request->f10 = 0x28;
    }
    if (request->f8 != 0) {
        func_L00_0076E478((void *)request, 7);
    } else {
        func_L00_0076E478((void *)request, 2);
    }
}
