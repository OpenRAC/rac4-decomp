/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"

typedef struct TimeValue TimeValue;

typedef struct {
    TimeValue *(*f0)(TimeValue *, const TimeValue *, s32, s32);
    s32 (*f4)(const TimeValue *, const TimeValue *);
    s32 (*f8)(const char *, s32, s32, TimeValue *);
    s32 (*fC)(TimeValue *, s32, u8 *, s32);
} TimeCallbacks;

extern TimeCallbacks D_004A1948;

/* Apply a time offset through the registered callback. */
TimeValue *func_L00_00521470(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds)
{
    if (D_004A1948.f0 != NULL) {
        return D_004A1948.f0(out, value, seconds, nanoseconds);
    }
    return NULL;
}

/* Compare time values through the registered callback. */
s32 func_L00_005214C0(const TimeValue *left, const TimeValue *right)
{
    if (D_004A1948.f4 != NULL) {
        return D_004A1948.f4(left, right);
    }
    return 0;
}

/* Parse a time value through the registered callback. */
s32 func_L00_00521510(const char *text, s32 length, s32 mode, TimeValue *out)
{
    if (D_004A1948.f8 != NULL) {
        return D_004A1948.f8(text, length, mode, out);
    }
    return 0;
}

/* Format a time value through the registered callback. */
s32 func_L00_00521560(TimeValue *value, s32 mode, u8 *out, s32 size)
{
    if (D_004A1948.fC != NULL) {
        return D_004A1948.fC(value, mode, out, size);
    }
    return 0;
}
