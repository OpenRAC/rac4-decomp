/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Request Request;
typedef s64 (*Callback)(Request *, s32, s32, s32, s32, s64);

typedef struct {
    u8 pad00[0xC];
    s32 (*write)(Request *, s32, s32);
} Methods;

struct Request {
    Methods *methods;
    Callback callback;
    u8 pad08[4];
    s32 fC;
    u8 pad10[0x20];
    s64 f30;
};

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Writes through a request, running its callback before and after and counting the bytes written. */
s32 func_L00_00516990(Request *request, s32 buffer, s32 length)
{
    Callback callback;
    s32 result;

    if (request == NULL || request->methods == NULL || request->methods->write == NULL) {
        ERR_put_error(0x20, 0x69, 0x6F, 0, 0);
        return -2;
    }
    callback = request->callback;
    if (callback != NULL) {
        result = callback(request, 2, buffer, length, 0, 1);
        if (result <= 0) {
            return result;
        }
    }
    if (request->fC == 0) {
        ERR_put_error(0x20, 0x69, 0x6E, 0, 0);
        return -2;
    }
    result = request->methods->write(request, buffer, length);
    if (result > 0) {
        request->f30 += result;
    }
    if (callback != NULL) {
        result = callback(request, 0x82, buffer, length, 0, result);
    }
    return result;
}
