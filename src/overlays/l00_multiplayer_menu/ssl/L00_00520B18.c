/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void *libc_memset(void *, s32, s32);
extern s32 crypto_time_add(u8 *dst, u8 *src, s32 nsec, s32 sec);

typedef struct { s32 f0; s32 f4; s32 f8; } T12;
typedef struct { s32 f0; s32 f4; T12 f8; } Type2;

/* Default time-add callback: offsets a time value (zero if none is given) by seconds and
   nanoseconds into the result. Returns null on failure. */
T12 *func_L00_00520B18(T12 *out, T12 *value, s32 seconds, s32 nanoseconds) {
    Type2 request;

    libc_memset(&request, 0, 0x14);
    if (out != 0) {
        if (value != 0) {
            request.f8 = *value;
        }
        if (crypto_time_add((u8 *)&request, (u8 *)&request, nanoseconds, seconds) == 0) {
            *out = request.f8;
            return out;
        }
    }
    return 0;
}
