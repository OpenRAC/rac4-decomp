/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

/* Replace the method table and reinitialize the connection if the type changes. */
s32 func_L00_00500C08(PalMenuConnection *connection, PalMenuConnectionMethods *methods)
{
    PalMenuConnectionMethods *current = connection->methods;
    s32 result = 1;

    if (current != methods) {
        if (current->type == methods->type) {
            connection->methods = methods;
            current = methods;
        } else {
            current->f0C(connection);
            connection->methods = methods;
            result = methods->f04(connection);
            current = connection->methods;
        }
    }
    current->f08(connection);
    return result;
}
