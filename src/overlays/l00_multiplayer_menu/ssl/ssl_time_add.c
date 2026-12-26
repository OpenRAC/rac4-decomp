/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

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

extern MenuTimeOffset ssl_time_callbacks;

TimeValue *ssl_time_add(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds);

/* Calls the registered time-add callback, or returns null if none is set. */
TimeValue *ssl_time_add(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds) {
    if (ssl_time_callbacks != NULL) {
        return ssl_time_callbacks(out, value, seconds, nanoseconds);
    }
    return NULL;
}
