/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x10]; s32 f10; } X;
typedef struct { char _p0[0x4A4]; s32 f4A4; } Obj;
extern s32 D_00167F58;
extern X *dme_runtime;
void func_01EABC10(s32 *);
/* Returns the room clock in milliseconds, refreshing it first when the clock flag is set.
   Returns 0x2F when the connection has no synchronized time. */
s32 dme_room_milliseconds(Obj *connection) {
    if (connection->f4A4 == 0) {
        return 0x2F;
    }
    if (D_00167F58 != 0) {
        func_01EABC10(&dme_runtime->f10);
    }
    return dme_runtime->f10;
}
