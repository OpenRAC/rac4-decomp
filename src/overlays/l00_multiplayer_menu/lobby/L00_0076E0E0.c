#include "common.h"

extern void func_L00_0076E478(void *arg0, s32 arg1);

typedef struct T1 {
    char pad[8];
    s32 f8;
    s32 fC;
    s32 f10;
} T1;

/* Handles the delete reply (probably): success finishes the request; an error stores a message
   code, then retries state 4 or moves to state 2. */
void func_L00_0076E0E0(T1 *request, s32 *reply) {
    s32 result = *reply;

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
        func_L00_0076E478(request, 4);
    } else {
        func_L00_0076E478(request, 2);
    }
}
