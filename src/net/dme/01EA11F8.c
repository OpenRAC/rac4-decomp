/* cflags: @ee296 -O2 -G8 */
#include "common.h"

typedef struct {
    s8 unk0;
    u8 pad[3];
    void *unk4;
    s32 unk8;
} S;

s32 func_01EA0EB8(s8, void *, s32, s32);
s32 func_01EA1028(s8, void *, s32, s32);

/* Send callback for a queued message: sends it through the server or peer path according to the
   connection type. Returns 0 or the error. */
s32 func_01EA11F8(s32 data, S *request) {
    void *connection;
    s32 status;

    connection = request->unk4;
    if (connection == 0 || *(s32 *)((char *)connection + 0x468) == 2) {
        status = func_01EA0EB8(request->unk0, connection, request->unk8, data);
        if (status != 0) {
            return status;
        }
    } else {
        status = func_01EA1028(request->unk0, connection, request->unk8, data);
        if (status != 0) {
            return status;
        }
    }
    return 0;
}
