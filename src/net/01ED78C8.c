/* cflags: @ee296 -O2 -G0 */
#include "net_request.h"

extern s32 D_00169D58;

s32 func_01ED78C8(s8 *a, s32 a1, RequestHeader *b) {
    a[0x10] = 0;
    b->text[0x14] = 0;
    func_01EDEB28((char *)a, D_00169D58, a1, b->text);
    if (D_00169D58 >= 999) {
        D_00169D58 = 0;
    } else {
        D_00169D58++;
    }
    return 0;
}
