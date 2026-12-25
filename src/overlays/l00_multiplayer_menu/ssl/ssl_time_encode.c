/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct { s32 f0; s32 f4; s32 f8; } T12;
typedef struct { s32 f0; s32 f4; T12 f8; s32 f14; s32 f18; s32 f1C; } Type2;
extern s32 crypto_time_format();

/* Writes a time value in the given format into a buffer. Returns 0x2721 without a value,
   otherwise the formatter's status. */
s32 ssl_time_encode(T12 *value, s32 format, s32 out, s32 size) {
    Type2 s;
    char buf[16];
    if (value == 0) {
        return 0x2721;
    }
    s.f8 = *value;
    return crypto_time_format(&s, format, out, buf, size);
}
