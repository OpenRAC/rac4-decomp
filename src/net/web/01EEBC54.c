/* cflags: -G0 */
#include "common.h"

extern s32 func_01EEBEA4(s32, s32);

/* Sets the connection to state 3. */
s32 func_01EEBC54(s32 connection) {
    return func_01EEBEA4(connection, 3);
}
