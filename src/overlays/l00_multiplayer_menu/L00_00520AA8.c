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

extern MenuTimeRead D_004A192C;

void func_L00_00520AA8(MenuTimeRead callback);

struct TimeValue {
    s32 words[3];
};

typedef struct {
    u8 pad00[8];
    TimeValue value;
} TimeRequest;

extern void *func_0011A518(void *dest, s32 byte, u32 size);
extern s32 func_L00_0052D408(TimeRequest *request);
extern s32 func_L00_0052D158(TimeRequest *request, TimeRequest *source, s32 nanoseconds, s32 seconds);
extern s32 func_L00_0052BFD8(TimeRequest *left, TimeRequest *right, s32 *result);
extern s32 func_L00_0052C878(TimeRequest *request, s32 mode, const char *text, s32 length);

void func_L00_00520AA8(MenuTimeRead callback)
{
    D_004A192C = callback;
}

TimeValue *func_L00_00520AB8(TimeValue *out)
{
    TimeRequest request;

    if (out != NULL && func_L00_0052D408(&request) == 0) {
        *out = request.value;
        return out;
    }
    return NULL;
}
