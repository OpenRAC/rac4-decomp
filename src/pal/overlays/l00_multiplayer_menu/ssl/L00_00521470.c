/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "pal/menu_time_callbacks.h"
#include "names/pal/levels.h"


/* Calls the registered time-add callback, or returns null if none is set. */
/* Apply a time offset through the registered callback. */
TimeValue *func_L00_00521470(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds)
{
    if (D_004A1948.f0 != NULL) {
        return D_004A1948.f0(out, value, seconds, nanoseconds);
    }
    return NULL;
}

/* Calls the registered time comparison callback, or returns null if none is set. */
/* Compare time values through the registered callback. */
s32 func_L00_005214C0(const TimeValue *left, const TimeValue *right)
{
    if (D_004A1948.f4 != NULL) {
        return D_004A1948.f4(left, right);
    }
    return 0;
}

/* Calls the registered time parser, or returns null (0) if none is set. */
/* Parse a time value through the registered callback. */
s32 ssl_time_parse(const char *text, s32 length, s32 mode, TimeValue *out)
{
    if (D_004A1948.f8 != NULL) {
        return D_004A1948.f8(text, length, mode, out);
    }
    return 0;
}

/* Calls the registered time formatter, or returns null (0) if none is set. */
/* Format a time value through the registered callback. */
s32 ssl_time_format(TimeValue *value, s32 mode, u8 *out, s32 size)
{
    if (D_004A1948.fC != NULL) {
        return D_004A1948.fC(value, mode, out, size);
    }
    return 0;
}
