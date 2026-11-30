/* cflags: @ee29 -O2 -G0 */
#include "pal/menu_time_callbacks.h"

struct TimeValue {
    s32 words[3];
};

typedef struct {
    u8 pad00[8];
    TimeValue value;
} TimeRequest;

extern MenuTimeRead D_004A192C;
extern TimeCallbacks D_004A1948;
extern void *func_0011A518(void *dest, s32 byte, u32 size);
extern s32 func_L00_0052D908(TimeRequest *request);
extern s32 func_L00_0052D658(TimeRequest *request, TimeRequest *source, s32 nanoseconds, s32 seconds);
extern s32 func_L00_0052C4D8(TimeRequest *left, TimeRequest *right, s32 *result);
extern s32 func_L00_0052CD78(TimeRequest *request, s32 mode, const char *text, s32 length);

void func_L00_00520FA8(MenuTimeRead callback)
{
    D_004A192C = callback;
}

void func_L00_005215A0(MenuTimeFormat callback)
{
    D_004A1948.fC = callback;
}

TimeValue *func_L00_00520FB8(TimeValue *out)
{
    TimeRequest request;

    if (out != NULL && func_L00_0052D908(&request) == 0) {
        *out = request.value;
        return out;
    }
    return NULL;
}

TimeValue *func_L00_00521018(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds)
{
    TimeRequest request;

    func_0011A518(&request, 0, sizeof(request));
    if (out != NULL) {
        if (value != NULL) {
            request.value = *value;
        }
        if (func_L00_0052D658(&request, &request, nanoseconds, seconds) == 0) {
            *out = request.value;
            return out;
        }
    }
    return NULL;
}

s32 func_L00_005210C8(const TimeValue *left, const TimeValue *right)
{
    TimeRequest leftRequest;
    TimeRequest rightRequest;
    s32 result;

    func_0011A518(&leftRequest, 0, sizeof(leftRequest));
    func_0011A518(&rightRequest, 0, sizeof(rightRequest));
    if (left != NULL) {
        leftRequest.value = *left;
    }
    if (right != NULL) {
        rightRequest.value = *right;
    }
    func_L00_0052C4D8(&leftRequest, &rightRequest, &result);
    return result;
}

s32 func_L00_00521178(const char *text, s32 length, s32 mode, TimeValue *out)
{
    TimeRequest request;
    s32 result;

    if (out == NULL) {
        return 0x2721;
    }
    result = func_L00_0052CD78(&request, mode, text, length);
    *out = request.value;
    return result;
}
