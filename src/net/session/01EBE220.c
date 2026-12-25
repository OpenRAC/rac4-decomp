/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x10];
    s32 f10;
};

s32 func_01EC2840(s32);

/* Calls func_01EC2840 on the endpoint's lookup socket. Returns 0, or 0xD2F2 for a null endpoint. */
s32 func_01EBE220(Type1 *endpoint) {
    s32 result;

    result = 0xD2F2;
    if (endpoint != NULL) {
        func_01EC2840(endpoint->f10);
        result = 0;
    }
    return result;
}
