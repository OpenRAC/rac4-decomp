/* cflags: @ee29 -O2 -G0 */
#include "pal/menu_time_callbacks.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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

/* Installs the time formatter callback. */
void ssl_set_time_formatter(MenuTimeFormat callback)
{
    D_004A1948.fC = callback;
}

/* Default clock callback: reads the current time into out. Returns out, or null on failure. */
TimeValue *func_L00_00520FB8(TimeValue *out)
{
    TimeRequest request;

    if (out != NULL && crypto_time_now(&request) == 0) {
        *out = request.value;
        return out;
    }
    return NULL;
}

/* Default time-add callback: offsets a time value (zero if none is given) by seconds and
   nanoseconds into the result. Returns null on failure. */
TimeValue *func_L00_00521018(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds)
{
    TimeRequest request;

    libc_memset(&request, 0, sizeof(request));
    if (out != NULL) {
        if (value != NULL) {
            request.value = *value;
        }
        if (crypto_time_add(&request, &request, nanoseconds, seconds) == 0) {
            *out = request.value;
            return out;
        }
    }
    return NULL;
}

/* Default time comparison: compares two optional time values and returns the comparison result. */
s32 ssl_time_compare(const TimeValue *left, const TimeValue *right)
{
    TimeRequest leftRequest;
    TimeRequest rightRequest;
    s32 result;

    libc_memset(&leftRequest, 0, sizeof(leftRequest));
    libc_memset(&rightRequest, 0, sizeof(rightRequest));
    if (left != NULL) {
        leftRequest.value = *left;
    }
    if (right != NULL) {
        rightRequest.value = *right;
    }
    crypto_time_compare(&leftRequest, &rightRequest, &result);
    return result;
}

/* Parses a timestamp of the given format into a time value. Returns 0x2721 without an output,
   otherwise the parser's status. */
s32 func_L00_00521178(const char *text, s32 length, s32 mode, TimeValue *out)
{
    TimeRequest request;
    s32 result;

    if (out == NULL) {
        return 0x2721;
    }
    result = crypto_time_parse(&request, mode, text, length);
    *out = request.value;
    return result;
}
