#include "common.h"

typedef struct {
    s32 value;
    u8 pad4[6];
    s16 count;
} Request;

extern s32 D_0021EDD4;

/* The end of a request: stores its result and sets the number of steps that are left, none without a result. */
void func_00489DD8(s32 value, s64 user) {
    Request *request = (Request *)(s32)user;

    if (request != NULL) {
        request->value = value;
        if (value != 0) {
            if (request->count == 1) {
                if (D_0021EDD4 == 1) {
                    request->count = 4;
                } else {
                    request->count = 8;
                }
            }
        } else {
            request->count = 0;
        }
    }
}
