/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct TimeValue TimeValue;

typedef TimeValue *(*MenuTimeRead)(TimeValue *out);
typedef TimeValue *(*MenuTimeOffset)(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds);
typedef s32 (*MenuTimeCompare)(const TimeValue *left, const TimeValue *right);
typedef s32 (*MenuTimeParse)(const char *text, s32 length, s32 mode, TimeValue *out);
typedef s32 (*MenuTimeFormat)(TimeValue *value, s32 mode, u8 *out, s32 size);

typedef struct {
    MenuTimeOffset f0;
    MenuTimeCompare f4;
    MenuTimeParse f8;
    MenuTimeFormat fC;
} TimeCallbacks;

extern MenuTimeRead D_004A1950;

TimeValue *func_L00_00521010(TimeValue *out);

TimeValue *func_L00_00521010(TimeValue *out) {
    if (D_004A1950 != NULL) {
        return D_004A1950(out);
    }
    return NULL;
}
