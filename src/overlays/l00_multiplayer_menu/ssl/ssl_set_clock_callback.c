/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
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

extern MenuTimeRead ssl_clock_callback;

void ssl_set_clock_callback(MenuTimeRead callback);

struct TimeValue {
    s32 words[3];
};

typedef struct {
    u8 pad00[8];
    TimeValue value;
} TimeRequest;

extern void *libc_memset(void *dest, s32 byte, u32 size);
extern s32 crypto_time_now(TimeRequest *request);
extern s32 crypto_time_add(TimeRequest *request, TimeRequest *source, s32 nanoseconds, s32 seconds);
extern s32 crypto_time_compare(TimeRequest *left, TimeRequest *right, s32 *result);
extern s32 crypto_time_parse(TimeRequest *request, s32 mode, const char *text, s32 length);

/* Installs the clock callback used to read the current time. */
void ssl_set_clock_callback(MenuTimeRead callback)
{
    ssl_clock_callback = callback;
}

/* Default clock callback: reads the current time into out. Returns out, or null on failure. */
TimeValue *func_L00_00520AB8(TimeValue *out)
{
    TimeRequest request;

    if (out != NULL && crypto_time_now(&request) == 0) {
        *out = request.value;
        return out;
    }
    return NULL;
}
