/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004E4E78 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


extern s32 (*D_L39_0046D32C)(void *) __attribute__((section(".data")));

typedef struct TimeValue {
    s32 hi;
    u32 lo;
    u32 ns;
} TimeValue;

typedef struct CryptoTime {
    s32 f0;
    s32 f4;
    TimeValue v;
} CryptoTime;

extern s32 crypto_time_parse(CryptoTime *out, s32 type, u8 *data, u32 len);

/* Parses a timestamp of the given format into a time value. Returns 0x2721 without an output,
   otherwise the parser's status. */
s32 ssl_time_decode(u8 *data, u32 length, s32 type, TimeValue *out) {
    CryptoTime request;
    s32 ret;

    if (out == 0) {
        return 0x2721;
    }
    ret = crypto_time_parse(&request, type, data, length);
    *out = request.v;
    return ret;
}
