#include "common.h"

extern void func_L00_0076E478(void *arg0, s32 arg1);

typedef struct T1 {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
    u8 *f14;
    u32 f18;
    u32 f1C;
} T1;

typedef struct T2 {
    u8 b[0x1D0];
    s32 f1D0;
    s32 f1D4;
    s32 pad1D8;
    s32 f1DC;
    s32 f1E0;
} T2;

/* Handles a download chunk: copies the bytes from the reply's 464-byte ring buffer into the
   request's buffer, never past its size, and finishes on the last chunk. An error stores a
   message code and retries or gives up. */
void func_L00_0076E188(T1 *request, T2 *reply) {
    s32 result = reply->f1E0;
    s32 i;

    if (result >= 0) {
        for (i = 0; i < reply->f1D4; i++) {
            if (request->f1C < request->f18) {
                request->f14[request->f1C] = reply->b[(reply->f1D0 + i) % 464];
            }
            request->f1C++;
        }
        if (reply->f1DC == 3) {
            func_L00_0076E478((void *)request, 1);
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
        func_L00_0076E478((void *)request, 5);
    } else {
        func_L00_0076E478((void *)request, 1);
    }
}
