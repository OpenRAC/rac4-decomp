/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

s32 func_L00_00516E90__pal(PalConnectionRequest *request, u8 *destination, s32 length)
{
    PalRequestCallback callback;
    s32 result;
    if (request == NULL || request->methods == NULL || request->methods->read == NULL) {
        func_L00_004F89C8(0x20, 0x69, 0x6F, NULL, 0);
        return -2;
    }
    callback = request->callback;
    if (callback != NULL) {
        result = callback(request, 2, destination, length, NULL, 1);
        if (result <= 0) {
            return result;
        }
    }
    if (request->f0C == 0) {
        func_L00_004F89C8(0x20, 0x69, 0x6E, NULL, 0);
        return -2;
    }
    result = request->methods->read(request, destination, length);
    if (result > 0) {
        request->f30 += result;
    }
    if (callback != NULL) {
        result = callback(request, 0x82, destination, length, NULL, result);
    }
    return result;
}
