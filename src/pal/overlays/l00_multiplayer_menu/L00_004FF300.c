/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

struct PalMenuConnectionState {
    u8 pad00[0x8C];
    void *f8C;
    u8 pad90[0x14];
    void *fA4;
    u8 padA8[0x6C];
    s32 f114;
    u32 f118;
    u32 f11C;
    s32 f120;
    u8 pad124[0x74];
};

extern s32 *func_0011A1A0(void);
extern s32 func_L00_00505978(PalMenuConnection *connection, s32 command, void *buffer, s32 count);
extern s64 func_L00_0051A3F0(void);
extern s32 func_L00_004FF4D8(PalMenuConnection *connection);

s32 func_L00_004FF300(PalMenuConnection *connection, void *buffer, s32 count)
{
    s32 result;

    *func_0011A1A0() = 0;
    if (connection->state->f114 != 0) {
        func_L00_004FF4D8(connection);
    }
    connection->state->f120 = 1;
    result = func_L00_00505978(connection, 0x17, buffer, count);
    if (result == -1 && connection->state->f120 == 0) {
        func_L00_0051A3F0();
        connection->state->f120 = 0;
        connection->f1C++;
        result = func_L00_00505978(connection, 0x17, buffer, count);
        connection->f1C--;
    } else {
        connection->state->f120 = 0;
    }
    return result;
}

s32 func_L00_004FF4D8(PalMenuConnection *connection)
{
    PalMenuConnectionState *state = connection->state;
    s32 result = 0;
    if (state->f114 && state->f8C == NULL && state->fA4 == NULL &&
        (func_L00_005011E0(connection) & 0x3000) == 0) {
        connection->f30 = 0x3004;
        result = 1;
        connection->state->f114 = 0;
        connection->state->f11C++;
        connection->state->f118++;
    }
    return result;
}
