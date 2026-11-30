/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

extern u64 func_L00_0051A420(void);
extern s32 func_L00_005011F0(PalMenuConnection *connection);
extern PalConnectionRequest *func_L00_00528AB8(PalMenuConnection *connection);
extern PalConnectionRequest *func_L00_00528AC0(PalMenuConnection *connection);
extern s32 func_L00_004F7750(PalConnectionRequest *request);
extern s32 func_L00_004F7760(PalConnectionRequest *request);
extern s32 func_L00_004F7770(PalConnectionRequest *request);
extern s32 func_L00_00517338(PalConnectionRequest *request);

s32 func_L00_00500C98(PalMenuConnection *connection, s32 status)
{
    u64 code;
    PalConnectionRequest *request;

    if (status > 0) {
        return 0;
    }
    code = func_L00_0051A420();
    if (code != 0) {
        return (s32)((code >> 24) & 0xFF) != 2 ? 1 : 5;
    }
    if (status < 0 && func_L00_005011F0(connection) == 3) {
        request = func_L00_00528AB8(connection);
        if (func_L00_004F7750(request)) {
            return 2;
        }
        if (func_L00_004F7760(request)) {
            return 3;
        }
        if (func_L00_004F7770(request)) {
            goto status_from_request;
        }
    }
    if (status < 0 && func_L00_005011F0(connection) == 2) {
        request = func_L00_00528AC0(connection);
        if (func_L00_004F7760(request)) {
            return 3;
        }
        if (func_L00_004F7750(request)) {
            return 2;
        }
        if (func_L00_004F7770(request)) {
        status_from_request:
            return func_L00_00517338(request) != 2 ? 5 : 7;
        }
    }
    if (status < 0 && func_L00_005011F0(connection) == 4) {
        return 4;
    }
    if (status == 0) {
        if (connection->type == 2) {
            return 6;
        }
        if ((connection->f2C & 2) && connection->state->f104 == 0) {
            return 6;
        }
    }
    return 5;
}
