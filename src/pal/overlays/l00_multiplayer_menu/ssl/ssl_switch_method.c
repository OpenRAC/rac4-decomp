/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

/* Changes the connection's method. When the protocol version differs, frees the old state and
   creates the new one. Then runs the method's clear slot and returns the creation result (1
   otherwise). */
s32 ssl_switch_method(PalMenuConnection *connection, PalMenuConnectionMethods *methods)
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
