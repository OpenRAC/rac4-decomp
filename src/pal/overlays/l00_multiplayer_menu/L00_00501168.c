/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

extern PalMenuRequest *func_L00_005172C0(PalMenuRequest *request);
extern s32 func_L00_00516DB0(PalMenuRequest *request);
extern s32 D_00499700[];

void func_L00_00501168(PalMenuConnection *connection)
{
    PalMenuRequest *request = connection->f14;
    if (request != NULL) {
        if (request == connection->f10) {
            PalMenuRequest *next = func_L00_005172C0(request);
            if (next != NULL) {
                connection->f10 = next;
            }
        }
        func_L00_00516DB0(connection->f14);
        connection->f14 = NULL;
    }
}

s32 func_L00_005011E0(PalMenuConnection *connection)
{
    return connection->f30;
}

s32 func_L00_005011E8(PalMenuConnection *connection)
{
    return 1;
}

s32 func_L00_00501208(s64 flags)
{
    D_00499700[0] |= (s32)flags;
    return 1;
}
