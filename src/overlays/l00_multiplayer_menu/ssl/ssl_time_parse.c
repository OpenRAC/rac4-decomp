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

extern MenuTimeParse ssl_time_parse_callback;

s32 ssl_time_parse(const char *text, s32 length, s32 mode, TimeValue *out);

/* Calls the registered time parser, or returns null (0) if none is set. */
s32 ssl_time_parse(const char *text, s32 length, s32 mode, TimeValue *out) {
    if (ssl_time_parse_callback != NULL) {
        return ssl_time_parse_callback(text, length, mode, out);
    }
    return 0;
}
