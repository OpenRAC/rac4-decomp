#include "common.h"

// Handle a reply: on success go to step 1; on error store a message id in +0x10 and go to step 2 (+0x8 set) or 1.

typedef struct Type1 {
    char _p0[0x8];
    s32 f8;
    char _pC[0x10 - 0xC];
    s32 f10;
} Type1;

typedef struct Type2 {
    char _p0[0xAC];
    s32 fAC;
} Type2;

extern void func_L00_0076E478(Type1 *arg0, s32 arg1);

/* Handles the close reply: on success the request is finished; on error it stores a message code
   and retries the close while retries remain. */
void func_L00_0076DEF8(Type1 *request, Type2 *reply) {
    s32 result = reply->fAC;

    if (result >= 0) {
        func_L00_0076E478(request, 1);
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
        func_L00_0076E478(request, 2);
    } else {
        func_L00_0076E478(request, 1);
    }
}
