/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE ours 324 / disc 328. The first retry call shares a result test with the later retry, changing the branches and their delay slots.
 * Compare from the PAL working checkout with tools/check_func.py --version pal.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_004FF060
 * nonmatching/pal/l00_multiplayer_menu/func_L00_004FF060.c --diff. */
#include "pal/menu_connection.h"

extern u32 func_L00_00500128(PalMenuConnection *, s32, void *, s32);
extern s32 func_L00_00506250(PalMenuConnection *, s32, s32);
extern s32 func_L00_00506300(PalMenuConnection *);
extern s32 func_L00_00505978(PalMenuConnection *, s32, void *, s32);

s32 func_L00_004FF060(PalMenuConnection *connection)
{
    u32 flags;
    s32 result;

    if ((func_L00_00500128(connection, 0x20, NULL, 0) & 0x20000) ||
        (connection->f30 == 0x4000 && (func_L00_00500128(connection, 0x20, NULL, 0) & 0x40000))) {
        connection->f2C = 3;
        return 1;
    }

    flags = connection->f2C;
    if ((flags & 1) == 0) {
        connection->f2C = flags | 1;
        result = func_L00_00506250(connection, 1, 0);
        if (result <= 0) {
            return result;
        }
        flags = connection->f2C;
    } else if (*(s32 *)((u8 *)connection->state + 0x10C) != 0) {
        result = func_L00_00506300(connection);
        if (result <= 0) {
            return result;
        }
        flags = connection->f2C;
    }
    if ((flags & 1) != 0) {
        if (func_L00_00500128(connection, 0x20, NULL, 0) & 0x40000) {
            return 1;
        }
        flags = connection->f2C;
    }
    if ((flags & 2) == 0) {
        result = func_L00_00505978(connection, 0, NULL, 0);
        if (result <= 0) {
            return result;
        }
        flags = connection->f2C;
    }
    if (flags != 3) {
        return 0;
    }
    return *(s32 *)((u8 *)connection->state + 0x10C) == 0;
}
