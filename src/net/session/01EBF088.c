#include "common.h"

/* Stores value at offset 0x80 of endpoint and returns 0; returns 2 when endpoint is NULL. */
s32 func_01EBF088(void *endpoint, s32 value) {
    s32 result;

    result = 2;
    if (endpoint != NULL) {
        *(s32 *)((u8 *)endpoint + 0x80) = value;
        result = 0;
    }
    return result;
}
